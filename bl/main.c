#include <stdbool.h>
#include "device.h"
#include "serial.h"
#include "board.h"
#include "device_types.h"
#include "pilink/pilink_boot.h"
#include <string.h>

void delay_ms(unsigned int x)
{
  while(x > 0){
    for(volatile int i = 0; i < 500; i++);
    x--;
  }
}

int board_jump_to_app(void);

int litos_serial1_init(struct pilink_channel_s *ch)
{
  ch->device = lt_dev_open("ttyS1", O_RDWR | LT_DEVICE_FLAG_INT_TX | LT_DEVICE_FLAG_INT_RX);

  if(ch->device > -1){
    struct lt_serial_cfg_s cfg = serial_default_cfg;
    cfg.buad_rate = 115200;
    lt_dev_ioctl(ch->device, LT_DEVICE_CTRL_CONFIG, &cfg);
  }
  return 0;
}

int litos_serial1_deinit(struct pilink_channel_s *ch)
{
  lt_dev_close(ch->device);
}

int litos_serial1_recv(struct pilink_channel_s *ch, unsigned char *buf, int len)
{
  return lt_dev_read(ch->device, buf, len, 0);
}
int litos_serial1_send(struct pilink_channel_s *ch, unsigned char *buf, int len)
{
  return lt_dev_write(ch->device, buf, len, 0);
}

struct pilink_channel_s     litos_serial1_channel = {.init = litos_serial1_init, 
                                                    .recv = litos_serial1_recv, 
                                                    .send = litos_serial1_send,
                                                    .deinit = litos_serial1_deinit};

struct pilink_transceiver_s litos_serial1_transceiver;



int litos_serial6_init(struct pilink_channel_s *ch)
{
  ch->device = lt_dev_open("ttyS6", O_RDWR | LT_DEVICE_FLAG_INT_TX | LT_DEVICE_FLAG_INT_RX);

  if(ch->device > -1){
    struct lt_serial_cfg_s cfg = serial_default_cfg;
    cfg.buad_rate = 115200;
    lt_dev_ioctl(ch->device, LT_DEVICE_CTRL_CONFIG, &cfg);
  }
  return 0;
}

int litos_serial6_deinit(struct pilink_channel_s *ch)
{
  lt_dev_close(ch->device);
}

int litos_serial6_recv(struct pilink_channel_s *ch, unsigned char *buf, int len)
{
  return lt_dev_read(ch->device, buf, len, 0);
}
int litos_serial6_send(struct pilink_channel_s *ch, unsigned char *buf, int len)
{
  return lt_dev_write(ch->device, buf, len, 0);
}

struct pilink_channel_s     litos_serial6_channel = {.init = litos_serial6_init, 
                                                    .recv = litos_serial6_recv, 
                                                    .send = litos_serial6_send,
                                                    .deinit = litos_serial6_deinit};

struct pilink_transceiver_s litos_serial6_transceiver;


void pilink_terminal_puts(char *str)
{
  struct pilink_terminal_data_s terminal_data;

  terminal_data.msg_len = 0;
  for(int i = 0; i < 128; i++){
    if(str[i] != '\0'){
      terminal_data.msg[i] = str[i];
      terminal_data.msg_len++;
    }else{
      break;
    }
  }

  if(terminal_data.msg_len > 0){
    pilink_transceiver_send(&litos_serial1_transceiver, PILINK_TYPE_TERMINAL, (unsigned char *)&terminal_data, sizeof(terminal_data));
    pilink_transceiver_send(&litos_serial6_transceiver, PILINK_TYPE_TERMINAL, (unsigned char *)&terminal_data, sizeof(terminal_data));
  }
}

static bool new_cmd_received  = false;  
static bool new_data_received = false;  
static bool new_term_received = false;  

static struct pilink_boot_cmd_s         new_cmd;
static struct pilink_boot_data_s        new_data;
static struct pilink_terminal_data_s    new_term;

// PiLink 协议处理函数
void bl_pilink_handler(struct pilink_transceiver_s *transceiver, unsigned short type, void *data, int len)
{
    switch (type) {
        case PILINK_BOOT_CMD:
            if (len == sizeof(struct pilink_boot_cmd_s)) {
                struct pilink_boot_cmd_s *cmd = (struct pilink_boot_cmd_s *)data;

                new_cmd_received = true;
                new_cmd = *cmd;
            }
            break;
            
        case PILINK_BOOT_DATA:
            if (len == sizeof(struct pilink_boot_data_s)) {
                struct pilink_boot_data_s *boot_data = (struct pilink_boot_data_s *)data;
                new_data_received = true;
                new_data = *boot_data;
            }
            break;
            
        case PILINK_TYPE_TERMINAL:
            if (len == sizeof(struct pilink_terminal_data_s)) {
                struct pilink_terminal_data_s *terminal_data = (struct pilink_terminal_data_s *)data;
                new_term = *terminal_data;
                new_term_received = true;
            }
            break;
            
        default:
            break;
    }
}


// 处理固件数据包
static void handle_boot_data(int fd, struct pilink_boot_data_s *data)
{
    // 检查地址对齐
    if (data->addr & 0x3) {
        pilink_terminal_puts("Error: Address must be 4-byte aligned\r\n");
        delay_ms(200);
        return;
    }

    // 写入 Flash
    struct flash_program_s prog = {
        .addr = data->addr,
        .data = data->data
    };
    
    if (lt_dev_ioctl(fd, FLASH_CTRL_PROGRAM_WORD, &prog) < 0) {
        pilink_terminal_puts("Error: Failed to program flash\r\n");
        delay_ms(200);
        return;
    }

    // 读取数据
    unsigned int read_data;
    if (lt_dev_read(fd, &read_data, sizeof(read_data), data->addr) < 0) {
        pilink_terminal_puts("Error: Failed to read data\r\n");
        delay_ms(200);
        return;
    }

    // 发送确认消息
    struct pilink_boot_ack_s ack = {
        .addr = data->addr,
        .data = read_data,
    };

    pilink_transceiver_send(&litos_serial1_transceiver, PILINK_BOOT_ACK, (unsigned char *)&ack, sizeof(ack));
    pilink_transceiver_send(&litos_serial6_transceiver, PILINK_BOOT_ACK, (unsigned char *)&ack, sizeof(ack));
}

void board_initialize(void);

int main(void)
{
    // 初始化板级硬件
    board_initialize();
    
    // 初始化串口
    pilink_transceiver_init(&litos_serial1_transceiver, 0x01, &litos_serial1_channel, (pilink_transceiver_callback_t)bl_pilink_handler);
    pilink_transceiver_init(&litos_serial6_transceiver, 0x01, &litos_serial6_channel, (pilink_transceiver_callback_t)bl_pilink_handler);

    // 打印启动信息
    //bl_put_logo();
    pilink_terminal_puts("System initialized\r\n");

    struct gpio_info_s led1 = {.pin = 5, .mode = GPIO_MODE_OUTPUT, .status = 0};
    struct gpio_info_s led2 = {.pin = 6, .mode = GPIO_MODE_OUTPUT, .status = 1};

            // 初始化 LED
    int gpio_fd = lt_dev_open("gpio", O_RDWR);
    lt_dev_ioctl(gpio_fd, LT_DEVICE_CTRL_CONFIG, &led1);
    lt_dev_ioctl(gpio_fd, LT_DEVICE_CTRL_CONFIG, &led2);
    lt_dev_write(gpio_fd, &led1, sizeof(led1), 0);
    lt_dev_write(gpio_fd, &led2, sizeof(led2), 0);
    
    // 初始化变量
    struct pilink_boot_status_s main_status = {.status = PILINK_BOOT_STA_BOOTING};

    int  main_counter = 0;
    int  waiting_time = 10000;  // 10秒等待时间
    bool jump_failed = false;
    int  flash_fd = -1;

    pilink_terminal_puts("Waiting for command");

    // 主循环
    while(1) {
        main_counter++;

        switch (main_status.status)
        {
        case PILINK_BOOT_STA_BOOTING:
            led1.status = (main_counter % 200) < 100 ? 1 : 0;

            waiting_time--;
                
            if (waiting_time <= 0) {
                // 跳转到应用程序
                pilink_terminal_puts("\r\nNo command received, jumping to application...\r\n");
                delay_ms(200);
                if (board_jump_to_app() < 0) {
                    pilink_terminal_puts("Failed to jump to application!\r\n");
                    pilink_terminal_puts("Please download the application first!\r\n");
                    delay_ms(200);
                    main_status.status = PILINK_BOOT_STA_IDLE;
                    jump_failed = true;
                }
            }

            if (main_counter % 1000 == 0) {  // 每秒更新一次
                pilink_terminal_puts(".");
            }

            if(new_cmd_received){
                if(new_cmd.cmd == PILINK_BOOT_CMD_ABORT_BOOT){
                    main_status.status = PILINK_BOOT_STA_IDLE;
                }
                new_cmd_received = false;
            }
            break;
        
        case PILINK_BOOT_STA_IDLE:
            if(jump_failed){
                led1.status = (main_counter % 800) < 400 ? 1 : 0;
            }else{
                led1.status = (main_counter % 200) < 100 ? 1 : 0;
            }

            if(new_cmd_received){
                if(new_cmd.cmd == PILINK_BOOT_CMD_ERASE){
                    pilink_terminal_puts("Erasing flash...\r\n");
                    main_status.status = PILINK_BOOT_STA_ERASE;
                }

                if(new_cmd.cmd == PILINK_BOOT_CMD_RESTART){
                    if(flash_fd > -1){
                        lt_dev_close(flash_fd);
                        flash_fd = -1;
                        pilink_terminal_puts("Flash device is closed\r\n");
                    }

                    for(int i = 0; i < 10; i++){
                        main_status.status == PILINK_BOOT_STA_RESTARTING;
                        pilink_transceiver_send(&litos_serial1_transceiver, PILINK_BOOT_STATUS, (unsigned char *)&main_status, sizeof(main_status));
                        pilink_transceiver_send(&litos_serial6_transceiver, PILINK_BOOT_STATUS, (unsigned char *)&main_status, sizeof(main_status));
                        delay_ms(20);
                    }
                    pilink_terminal_puts("Restarting system...\r\n");
                    delay_ms(200);
                    NVIC_SystemReset();
                    waiting_time = 2000;
                    jump_failed = false;
                    main_status.status = PILINK_BOOT_STA_BOOTING;
                }

                if(new_cmd.cmd == PILINK_BOOT_CMD_BOOT){
                    lt_dev_close(flash_fd);
                    flash_fd = -1;
                    pilink_terminal_puts("Booting application...\r\n");
                    jump_failed = false;
                    main_status.status = PILINK_BOOT_STA_BOOTING;
                    waiting_time = 2000;
                }

                if(new_cmd.cmd == PILINK_BOOT_CMD_ENABLE_PROGRAM){
                    if(flash_fd > -1){
                        lt_dev_close(flash_fd); 
                        flash_fd = -1;
                    }

                    flash_fd = lt_dev_open("flash", O_RDWR);
                    if (flash_fd < 0) {
                        pilink_terminal_puts("Error: Failed to open flash device\r\n");
                        main_status.status = PILINK_BOOT_STA_IDLE;
                        break;
                    }else{
                        pilink_terminal_puts("Flash device opened when programming\r\n");
                        main_status.status = PILINK_BOOT_STA_PROGRAMING;
                    }
                }

                new_cmd_received = false;
            }
            break;

        case PILINK_BOOT_STA_ERASE:
            if(flash_fd > -1){
                lt_dev_close(flash_fd); 
                flash_fd = -1;
            }

            flash_fd = lt_dev_open("flash", O_RDWR);
            if (flash_fd < 0) {
                pilink_terminal_puts("Error: Failed to open flash device\r\n");
                main_status.status = PILINK_BOOT_STA_IDLE;
                break;
            }else{
                pilink_terminal_puts("Flash device opened when erasing\r\n");

                struct flash_describer_s desc;
                int ret = lt_dev_ioctl(flash_fd, FLASH_CTRL_GET_DESC, &desc);
                if (ret < 0 || desc.sectors == NULL) {
                    pilink_terminal_puts("Error: Failed to get flash layout\r\n");
                    lt_dev_close(flash_fd);
                    flash_fd = -1;
                    main_status.status = PILINK_BOOT_STA_IDLE;
                    break;
                }

                bool erased = true;
                int sector_idx = 0;
                for(int i = 0; i < desc.sector_num; i++){
                    if (desc.sectors[i].addr < APP_LOAD_ADDRESS) {
                        continue;  // 跳过 bootloader 所在的扇区
                    }

                    led2.status = led2.status == 0 ? 1 : 0;
                    char msg[64] = {"Erasing flash sector [0]...\r\n"};
                    msg[22] = '0' + sector_idx;
                    pilink_terminal_puts(msg);
                    sector_idx++;
                    delay_ms(100);
                    pilink_transceiver_send(&litos_serial1_transceiver, PILINK_BOOT_STATUS, (unsigned char *)&main_status, sizeof(main_status));
                    pilink_transceiver_send(&litos_serial6_transceiver, PILINK_BOOT_STATUS, (unsigned char *)&main_status, sizeof(main_status));
                    if (lt_dev_ioctl(flash_fd, FLASH_CTRL_ERASE_SECTOR, &(desc.sectors[i])) < 0) {
                        pilink_terminal_puts("Error: Failed to erase flash\r\n");
                        erased = false;
                        break;
                    }
                }
                
                if(erased){
                    pilink_terminal_puts("Flash is erased\r\n");
                }else{
                    lt_dev_close(flash_fd);
                    flash_fd = -1;
                    pilink_terminal_puts("Failed to erase flash, returning to idle state\r\n");
                }

                for(int i = 0; i < 10; i++){
                    main_status.status = PILINK_BOOT_STA_IDLE;
                    pilink_transceiver_send(&litos_serial1_transceiver, PILINK_BOOT_STATUS, (unsigned char *)&main_status, sizeof(main_status));
                    pilink_transceiver_send(&litos_serial6_transceiver, PILINK_BOOT_STATUS, (unsigned char *)&main_status, sizeof(main_status));
                    delay_ms(20);
                }
            }
            
            break;
        
        case PILINK_BOOT_STA_PROGRAMING:
            if (flash_fd > -1) {
                if(new_data_received){
                    handle_boot_data(flash_fd, &new_data);
                    new_data_received = false;
                }
            }else{
                pilink_terminal_puts("Flash device is not opened, returning to idle state\r\n");
                main_status.status = PILINK_BOOT_STA_IDLE;
            }

            if(new_cmd_received){
                if(new_cmd.cmd == PILINK_BOOT_CMD_DISABLE_PROGRAM){
                    lt_dev_close(flash_fd);
                    flash_fd = -1;
                    pilink_terminal_puts("Upgrade finished, jumping to idle status...\r\n");
                    main_status.status = PILINK_BOOT_STA_IDLE;
                }
                new_cmd_received = false;
            }
            break;

        default:
            break;
        }

        lt_dev_write(gpio_fd, &led1, sizeof(led1), 0);
        lt_dev_write(gpio_fd, &led2, sizeof(led2), 0);

        if(main_counter % 100 == 0){
            pilink_transceiver_send(&litos_serial1_transceiver, PILINK_BOOT_STATUS, (unsigned char *)&main_status, sizeof(main_status));
            pilink_transceiver_send(&litos_serial6_transceiver, PILINK_BOOT_STATUS, (unsigned char *)&main_status, sizeof(main_status));
        }

        // 运行通信协议
        pilink_transceiver_run(&litos_serial1_transceiver);
        pilink_transceiver_run(&litos_serial6_transceiver);

        delay_ms(1);
    }
}
