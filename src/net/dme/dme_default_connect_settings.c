/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, s32);
extern s32 dme_default_voice_config(void *arg0);
extern u32 dme_random_word(void);

typedef struct {
    u8 pad0[0x84];
    s32 port;
} PeerDriver;

typedef struct {
    s32 version;
    s32 max_clients;
    s32 f8;
    u8 padC[0x98];
    s32 on_complete;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 on_notice;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
    s32 fD0;
    u8 voice_config[0x74];
    u32 port;
    s32 on_data;
    s32 f150;
    s32 f154;
    s32 f158;
    s32 f15C;
    s32 f160;
} JoinSettings;

extern PeerDriver *D_00167F40;

/* Zeroes and initializes a 0x164-byte context struct, chooses an initial id/port, and calls `dme_default_voice_config`. */
s32 dme_default_connect_settings(JoinSettings *arg0) {
    if (arg0 == NULL) {
        return 0x17;
    }
    libc_memset(arg0, 0, 0x164);
    arg0->max_clients = 0x100;
    arg0->f8 = 0;
    if (D_00167F40 != NULL) {
        arg0->port = D_00167F40->port + 1;
    } else {
        arg0->port = (dme_random_word() % 1000U) + 6000;
    }
    arg0->on_complete = 0;
    arg0->fAC = 0;
    arg0->on_notice = 0;
    arg0->fBC = 0;
    arg0->fC4 = 0;
    arg0->fC8 = 0;
    arg0->on_data = 0;
    arg0->f150 = 0;
    arg0->f158 = 1;
    arg0->f154 = 0;
    arg0->f15C = 0x2000;
    arg0->f160 = 0x2000;
    dme_default_voice_config(arg0->voice_config);
    arg0->version = 1;
    return 0;
}
