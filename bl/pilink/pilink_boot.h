#ifndef _PILINK_BOOT_H_
#define _PILINK_BOOT_H_

#include "pilink_core.h"

#define PILINK_TYPE_BOOT_CMD              (PILINK_CLASS_BOOT + 0x01)
#define PILINK_TYPE_BOOT_DATA             (PILINK_CLASS_BOOT + 0x02)

#define PILINK_BOOT_DATA_LEN           32

#pragma pack(1)

#define PILINK_TYPE_BOOT_CMD_ABORT_BOOT   0x0001
#define PILINK_TYPE_BOOT_CMD_RESTART      0x0002
#define PILINK_TYPE_BOOT_CMD_BOOT         0x0003
#define PILINK_TYPE_BOOT_CMD_ERASE        0x0004
#define PILINK_TYPE_BOOT_CMD_UPGRADE      0x0005
#define PILINK_TYPE_BOOT_CMD_FINFO        0x0006   /*  param 0 is the start address, param 1 is the end address  */
#define PILINK_TYPE_BOOT_CMD_REQ_DATA     0x0007   /*  param 0 is the requested address, param 1 is the size  */

struct pilink_struct_boot_cmd_s
{
    unsigned int  cmd;
    unsigned int  param[3];
};

struct pilink_struct_boot_data_s
{
    unsigned int   addr;
    unsigned int   data[PILINK_BOOT_DATA_LEN];
    unsigned int   checksum;
    char size;
};

#pragma pack()


#endif
