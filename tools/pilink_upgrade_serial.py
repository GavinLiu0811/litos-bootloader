#!/usr/bin/env python3
import time
import struct
import argparse
import serial
import pilink_parser

PILINK_TYPE_TERMINAL = 0x0004  # from pilink.py



WORD_SIZE = 4
MAX_RETRY = 5

class BootloaderFlasher:
    def __init__(self, port, baudrate):
        self.parser = pilink_parser.pilink_serial_parser()
        self.parser.set_msg_callback(self.on_msg)
        self.parser.set_port(port, 0.1)
        self.bootloader_ready = False
        self.new_ack = None
        self.new_cmd = None
        self.new_data = None
        self.new_ter = None
        self.board_status = pilink_parser.pilink.PilinkBootStatus()
        self.board_status.status = pilink_parser.pilink.PILINK_BOOT_STA_DISCONNECTED

    def on_msg(self, port, buf, length):
        # Handle ACK messages
        if port == pilink_parser.pilink.PILINK_TYPE_BOOT_ACK:
            rack = pilink_parser.pilink.pilink_boot_ack_decode(buf)
            self.new_ack = rack
        # Handle terminal prompt messages
        elif port ==  pilink_parser.pilink.PILINK_TYPE_BOOT_CMD:
            rcmd = pilink_parser.pilink.pilink_boot_cmd_decode(buf)
            self.new_cmd = rcmd
        elif port == pilink_parser.pilink.PILINK_TYPE_BOOT_DATA:
            rdat = pilink_parser.pilink.pilink_boot_data_decode(buf)
            self.new_data = rdat
        elif port == pilink_parser.pilink.PILINK_TYPE_TERMINAL:
            rterm = pilink_parser.pilink.pilink_terminal_data_decode(buf)
            self.new_ter = rterm
            msg = rterm.msg[:rterm.msg_len].decode('utf-8', errors='ignore')
            print(f"---[Board] {msg}")
        elif port == pilink_parser.pilink.PILINK_TYPE_BOOT_STATUS:
            rstatus = pilink_parser.pilink.pilink_boot_status_decode(buf)
            self.board_status = rstatus

    def restart_board(self, timeout=10):
        deadline = time.time() + timeout
        while time.time() < deadline:
            self.parser.send_boot_cmd(pilink_parser.pilink.PILINK_BOOT_CMD_RESTART, 0, 0, 0)
            for i in range(10):
                time.sleep(0.1)
                self.parser.update()
                if self.board_status.status == pilink_parser.pilink.PILINK_BOOT_STA_BOOTING:
                    return True
        return False

    def trigger_bootloader(self, timeout=15):
        deadline = time.time() + timeout
        while time.time() < deadline:
            self.parser.send_boot_cmd(pilink_parser.pilink.PILINK_BOOT_CMD_ABORT, 0, 0, 0)
            for i in range(10):
                time.sleep(0.1)
                self.parser.update()
                if self.board_status.status == pilink_parser.pilink.PILINK_BOOT_STA_IDLE:
                    return True
        return False
    
    def erase_flash(self, timeout=10):
        deadline = time.time() + timeout
        while time.time() < deadline:
            self.parser.send_boot_cmd(pilink_parser.pilink.PILINK_BOOT_CMD_ERASE, 0, 0, 0)
            Erased = False
            for i in range(10):
                time.sleep(0.1)
                self.parser.update()
                if self.board_status.status == pilink_parser.pilink.PILINK_BOOT_STA_ERASE:
                    Erased = True
                    break
            if Erased:
                break

        if not Erased:
            print("[ERROR] Failed to erase flash memory.")
            return False
        
        deadline = time.time() + 30 
        while time.time() < deadline:
            for i in range(10):
                time.sleep(0.1)
                self.parser.update()
                if self.board_status.status == pilink_parser.pilink.PILINK_BOOT_STA_IDLE:
                    return True
        return False

    def enable_program(self, timeout=10):
        deadline = time.time() + timeout
        while time.time() < deadline:
            self.parser.send_boot_cmd(pilink_parser.pilink.PILINK_BOOT_CMD_ENABLE_PROGRAM, 0, 0, 0)
            for i in range(40):
                time.sleep(0.1)
                self.parser.update()
                if self.board_status.status == pilink_parser.pilink.PILINK_BOOT_STA_PROGRAMING:
                    return True
        return False
    
    def disable_program(self, timeout=10):
        deadline = time.time() + timeout
        while time.time() < deadline:
            self.parser.send_boot_cmd(pilink_parser.pilink.PILINK_BOOT_CMD_DISABLE_PROGRAM, 0, 0, 0)
            for i in range(10):
                time.sleep(0.1)
                self.parser.update()
                if self.board_status.status == pilink_parser.pilink.PILINK_BOOT_STA_IDLE:
                    return True
        return False

    def wait_for_ack(self, addr, expected):
        timeout = 1
        deadline = time.time() + timeout
        while time.time() < deadline:
            time.sleep(0.001)
            self.new_ack = None
            self.parser.update()
            if self.new_ack != None:
                if self.new_ack.addr == addr and self.new_ack.data == expected:
                    return True
                else:
                    print(f"[WARN] Unexpected ACK received: addr=0x{self.new_ack.addr:08X}, data=0x{self.new_ack.data:08X} vs  addr=0x{addr:08X}, data=0x{expected:08X}")
        print(f"[ERROR] Timeout waiting for ACK at address 0x{addr:08X}")
        self.new_ack = None          
        return False

    def flash_firmware(self, firmware_path, base_addr):
        with open(firmware_path, 'rb') as f:
            data = f.read()
        if len(data) % WORD_SIZE:
            data += b'\xFF' * (WORD_SIZE - len(data) % WORD_SIZE)

        print("Trying to restart board.")
        # Step 1: restart board
        if not self.restart_board():
            print("[ERROR] Can not restart board.")
            return False

        print("Board restarted, Try to trigger bootloader.")
        # Step 2: wait for bootloader
        if not self.trigger_bootloader():
            print("[ERROR] Bootloader not detected. Please reset into bootloader mode.")
            return False
        print("Bootloader detected.")

        # Step 3: erase
        print("[STEP] Erasing flash memory")
        if not self.erase_flash():
            print("[ERROR] Failed to erase flash.")
            return False
        print("Erasing completed.")

        print("Trying to enable programming session.")
        if not self.enable_program():
            print("[ERROR] Failed to start programming.")
            return False
        print("Programming enabled.")

        # Step 4: send data words
        print("[STEP] Programming flash memory")
        data_len = len(data)
        last_pct = -1
        for offset in range(0, data_len, WORD_SIZE):
            word = struct.unpack('<I', data[offset:offset+4])[0]
            addr = base_addr + offset
            
            pct = int(offset * 100 / data_len)
            if pct != last_pct:
                print(f"\rProgramming: {pct:3d}% ", end='', flush=True)
                last_pct = pct

            for attempt in range(1, MAX_RETRY+1):
                self.parser.send_boot_data(addr, word)
                if self.wait_for_ack(addr, word):
                    break
                print(f"[WARN] Retry {attempt} for address 0x{addr:08X}")
            else:
                print(f"\n[ERROR] Failed to program at address 0x{addr:08X}")
                return False
        print("\rProgramming: 100% ")

        # Step 5: finalize and restart
        print("[STEP] Finalizing programming")
        if not self.disable_program():
            print("[ERROR] Failed to stop programming.")
            return False
        print("Programming finished.")

        print("[STEP] Restarting target system")
        if not self.restart_board():
            print("[ERROR] Failed to restart system")
            return False

        print("Programming successfully.")

        return True

def main():
    parser = argparse.ArgumentParser(description="PiLink Bootloader Firmware Flasher")
    parser.add_argument('--port', required=True, help='Serial port, e.g., COM5 or /dev/ttyUSB0')
    parser.add_argument('--baudrate', type=int, default=115200, help='Serial baudrate')
    parser.add_argument('--file', required=True, help='Path to firmware .bin file')
    parser.add_argument('--base', type=lambda x: int(x, 0), default=0x08008000,
                        help='Base flash start address (hex or dec)')
    args = parser.parse_args()

    flasher = BootloaderFlasher(args.port, args.baudrate)
    success = flasher.flash_firmware(args.file, args.base)
    if success:
        print("[DONE] Firmware upgrade completed successfully.")
    else:
        print("[FAIL] Firmware upgrade failed.")

if __name__ == '__main__':
    main()
