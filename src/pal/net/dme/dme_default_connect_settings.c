/* cflags: @ee296 -O2 -G0 */
#include "net_transfer.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct { char _p0[0x84]; u32 f84; } Iface;
extern Iface *D_00167F40;
extern void *libc_memset(void *a0, s32 a1, s32 a2);
extern s32 dme_default_voice_config(void *a0);
extern u32 dme_random_word(void);

/* Initializes the network parameter block and assigns its sequence value. */
s32 dme_default_connect_settings(u8 *a0) {
    if (a0 == 0) {
        return 0x17;
    }
    libc_memset(a0, 0, 0x164);
    *(s32 *)(a0 + 0x4) = 0x100;
    *(s32 *)(a0 + 0x8) = 0;
    if (D_00167F40 != 0) {
        *(u32 *)(a0 + 0x148) = D_00167F40->f84 + 1;
    } else {
        *(u32 *)(a0 + 0x148) = dme_random_word() % 1000 + 0x1770;
    }
    *(s32 *)(a0 + 0xA4) = 0;
    *(s32 *)(a0 + 0xAC) = 0;
    *(s32 *)(a0 + 0xB4) = 0;
    *(s32 *)(a0 + 0xBC) = 0;
    *(s32 *)(a0 + 0xC4) = 0;
    *(s32 *)(a0 + 0xC8) = 0;
    *(s32 *)(a0 + 0x14C) = 0;
    *(s32 *)(a0 + 0x150) = 0;
    *(s32 *)(a0 + 0x158) = 1;
    *(s32 *)(a0 + 0x154) = 0;
    *(s32 *)(a0 + 0x15C) = 0x2000;
    *(s32 *)(a0 + 0x160) = 0x2000;
    dme_default_voice_config(a0 + 0xD4);
    *(s32 *)a0 = 1;
    return 0;
}
