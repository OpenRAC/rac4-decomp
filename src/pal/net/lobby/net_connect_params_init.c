/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "net_transfer.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    s32 f0;
    s32 f4;
    char f8[0x10];
    s32 f18;
    s32 f1C;
    u8 f20;
    u8 pad21[0xF];
    s32 f30;
    s32 f34;
    u8 f38[0x40];
    char f78[0x11];
    u8 f89;
    u8 pad8A[0x12];
    u8 settings_block[0x70];
    s32 f10C;
    s32 connection_callback;
    s32 f114;
    s32 f118;
} ConnectParams;

typedef struct {
    u8 pad0[0xD4];
    u8 settings_block[0x70];
    u8 pad144[0x2C];
} DefaultConnectSettings;

extern void *libc_memset(void *, s32, s32);
extern void *libc_memcpy(void *, void *, s32);
extern s32 libc_strlen(char *);
extern char *libc_strncpy(char *, char *, s32);

/* Zeroes the 0x11C-byte connection parameters and fills them: two strings (the one at +8
   probably the server address), a word at +0x18 (probably the port), and a block taken from
   `dme_default_connect_settings`. */
void net_connect_params_init(ConnectParams *params, char *arg1, char *arg2, s32 port, s32 arg4) {
    DefaultConnectSettings config;

    libc_memset(params, 0, 0x11C);
    dme_default_connect_settings((u8 *)&config);
    libc_memcpy(params->settings_block, config.settings_block, 0x70);
    params->f34 = arg4;
    params->f0 = 1;
    if (arg1 != 0) {
        libc_strncpy(params->f78, arg1, libc_strlen(arg1) + 1);
    } else {
        params->f78[0] = 0;
    }
    params->f10C = 0x100;
    libc_memset(params->f38, 0, 0x40);
    params->f89 = 0;
    params->f4 = 1;
    libc_strncpy(params->f8, arg2, libc_strlen(arg2) + 1);
    params->f18 = port;
    params->f1C = 0;
    params->f20 = 0;
    params->f30 = 0;
    params->connection_callback = 0;
    params->f114 = 0;
    params->f118 = 0;
}
