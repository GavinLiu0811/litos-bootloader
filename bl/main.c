#include <stdbool.h>
#include "main.h"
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

int litos_serial_init(struct pilink_channel_s *ch)
{
  ch->device = lt_dev_open("ttyS1", O_RDWR | LT_DEVICE_FLAG_INT_TX | LT_DEVICE_FLAG_INT_RX);

  if(ch->device > -1){
    struct lt_serial_cfg_s cfg = serial_default_cfg;
    cfg.buad_rate = 115200;
    lt_dev_ioctl(ch->device, LT_DEVICE_CTRL_CONFIG, &cfg);
  }
  return 0;
}

int litos_serial_deinit(struct pilink_channel_s *ch)
{
  lt_dev_close(ch->device);
}

int litos_serial_recv(struct pilink_channel_s *ch, unsigned char *buf, int len)
{
  return lt_dev_read(ch->device, buf, len, 0);
}
int litos_serial_send(struct pilink_channel_s *ch, unsigned char *buf, int len)
{
  return lt_dev_write(ch->device, buf, len, 0);
}

struct pilink_channel_s     litos_serial_channel = {.init = litos_serial_init, 
                                                    .recv = litos_serial_recv, 
                                                    .send = litos_serial_send,
                                                    .deinit = litos_serial_deinit};

struct pilink_transceiver_s litos_serial_transceiver;

void pilink_channel_puts(struct pilink_channel_s ch, char *str)
{
  int len = strlen(str);

  lt_dev_write(ch.device, str, len, 0);
}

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
    pilink_transceiver_send(&litos_serial_transceiver, PILINK_TYPE_TERMINAL, &terminal_data, sizeof(terminal_data));
  }
}

int new_msg = 0; /* 0 - no msg, 1 - new cmd, 2 - new data */
struct pilink_struct_boot_cmd_s  new_cmd;
struct pilink_struct_boot_data_s new_data;

void bl_pilink_handler(struct pilink_transceiver_s *xcev, unsigned short type, unsigned char *buf, int length)
{
  struct pilink_string_s *ptr;

  pilink_terminal_puts("pilink package received\r\n");

  if(type == PILINK_TYPE_BOOT_CMD){
    struct pilink_struct_boot_cmd_s *cmd = (struct pilink_struct_boot_cmd_s *)buf;
    new_msg = 1;
    new_cmd = *cmd;

  }else if(type == PILINK_TYPE_BOOT_DATA){
    struct pilink_struct_boot_data_s *dat = (struct pilink_struct_boot_data_s *)buf;

    new_msg = 2;
    new_data = *dat;
  }
}

void bl_put_logo(void)
{
  char *gloader_logo[5]={
      {"\r\n\r\n   _______   ____  ___   ___  _______\r\n"},
      {" / ___/ /  / __ \\/ _ | / _ \\/ __/ _ \\ \r\n"},
      {"/ (_ / /__/ /_/ / __ |/ // / _// , _/\r\n"},
      {"\\___/____/\\____/_/ |_/____/___/_/|_|\r\n"},
      {"                                     \r\n\r\n"},
    }; 

  for(int i = 0; i < 5;i++){
    pilink_channel_puts(litos_serial_channel, gloader_logo[i]);
    delay_ms(50);
  }
}

enum bl_main_status{
  BLS_NORMAL_BOOT = 0,
  BLS_STAY_IN_BL,
  BLS_ERASE_FLASH,
  BLS_RESTART,
  BLS_WAIT_FINFO,
  BLS_PROGRAM,
  BLS_JUMP_TO_APP,
};

int main(void)
{
  board_initialize();

  int gpio_fd = lt_dev_open("gpio", O_RDWR);

  pilink_transceiver_init(&litos_serial_transceiver, 0x01, &litos_serial_channel, bl_pilink_handler);  

  struct gpio_info_s led1 = {.pin = 11, .mode = GPIO_MODE_OUTPUT, .status = 0};

  lt_dev_ioctl(gpio_fd, LT_DEVICE_CTRL_CONFIG ,&led1);
  lt_dev_write(gpio_fd, &led1, sizeof(led1), 0);
  bl_put_logo();

  enum bl_main_status main_status = BLS_NORMAL_BOOT;

  int jump_result = 0;
  int main_counter = 0;
  int waiting_time = 8000; // 1 = 1ms

  while(1){
    main_counter++;
    pilink_transceiver_run(&litos_serial_transceiver);

    switch(main_status){
      case BLS_NORMAL_BOOT:
        waiting_time--;
        if(main_counter % 500 == 0){
          char time[5] = "[0]\r\n";
          pilink_channel_puts(litos_serial_channel, "[GLBootloader]Waiting for command.... ");
          time[1] = '0' + waiting_time/1000;
          pilink_channel_puts(litos_serial_channel, time);
        }

        if(main_counter % 100 == 0){
          if(led1.status  > 200){
            led1.status = 0;
          }else if(led1.status < 20){
            led1.status = 250;
          }
          lt_dev_write(gpio_fd, &led1, sizeof(led1), 0);
        }

        if(waiting_time < 1){
          main_status = BLS_JUMP_TO_APP;
        }

        if(new_msg == 1){
          if(new_cmd.cmd == PILINK_TYPE_BOOT_CMD_ABORT_BOOT){
            main_status = BLS_STAY_IN_BL;
          }
        }
        break;

      case BLS_STAY_IN_BL:
        if(main_counter % 200 == 0){
          if(led1.status  > 200){
            led1.status = 0;
          }else if(led1.status < 20){
            led1.status = 250;
          }
          lt_dev_write(gpio_fd, &led1, sizeof(led1), 0);
        }

        break;

      case BLS_ERASE_FLASH:

        break;

      case BLS_RESTART:

        break;

      case BLS_PROGRAM:
        break;

      case BLS_JUMP_TO_APP:
        litos_serial_deinit(&litos_serial_channel);
        jump_result = board_jump_to_app();

        if(jump_result < 0){
          litos_serial_init(&litos_serial_channel);
          pilink_channel_puts(litos_serial_channel, "Failed to startup the application!\r\n");
          pilink_channel_puts(litos_serial_channel, "Please download the application to board first!\r\n");
          main_status = BLS_STAY_IN_BL;
        }
        break;

      default:
        break;
    }

    delay_ms(1);
  }
}
