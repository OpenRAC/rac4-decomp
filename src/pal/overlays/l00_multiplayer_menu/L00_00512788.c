/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D6488 (src/levels/39_multiplayer_menu/L39_004D6488.c, GPL-3.0), with the European server names. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_004F9650(s32, s32, s32, u32);

typedef struct S {
    /* 0x00000 */ u8 pad0[0x10688];
    /* 0x10688 */ u64 f10688;
    /* 0x10690 */ u8 pad10690[0xA8];
    /* 0x10738 */ s32 f10738;
} S;

extern S D_004885B0;
extern char D_004AD090[];
extern s32 func_L00_00511C50(s32);
extern s32 func_L00_0050CF78(void);
extern char *func_0011A9EC(char *, char *);
extern s32 func_0011AB04(char *);
extern s32 func_001294A8__pal(char *, s32, char *, s32);

/* Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)func_L00_0050CF78() / 2147483520.0f * 256.0f);
    }
}

/* Select the gateway path for mode or a configured test response. Write it to
 * buf and return the character count. */
s32 func_L00_00512788(s32 mode, char *buf) {
    char *path;
    s32 err = 0;

    DNAS_BEGIN(func_L00_00512788, 0, func_L00_004F9650);
    /* The test error selects a debug path. The flags at 0x10688 identify the request family. */
    switch (D_004885B0.f10738) {
    case -101:
        path = DNAS_STRING("debug_fermat/ng/busy");
        break;
    case -102:
        path = DNAS_STRING("debug_fermat/ng/before_dnas_service");
        break;
    case -103:
        path = DNAS_STRING("debug_fermat/ng/after_dnas_service");
        break;
    case -104:
        path = DNAS_STRING("debug_fermat/ng/dnas_service_finished");
        break;
    case -105:
        path = DNAS_STRING("debug_fermat/ng/timeout");
        break;
    case -108:
        path = DNAS_STRING("debug_fermat/ng/external_error");
        break;
    case -109:
        path = DNAS_STRING("debug_fermat/ng/different_hdd");
        break;
    case -110:
        path = DNAS_STRING("debug_fermat/ng/all_ok");
        break;
    case -106:
    case -107:
        path = DNAS_STRING("debug_fermat/ng/busy");
        break;
    case -201:
    case -202:
    case -203:
    case -204:
        if ((D_004885B0.f10688 & 0x3F00) != 0x2200) {
            goto connect;
        }
        switch (D_004885B0.f10738) {
        case -201:
            path = DNAS_STRING("debug_fermat/down_result/not_exist");
            goto print;
        case -202:
            path = DNAS_STRING("debug_fermat/down_result/before_service");
            goto print;
        case -203:
            path = DNAS_STRING("debug_fermat/down_result/service_finished");
            goto print;
        case -204:
            path = DNAS_STRING("debug_fermat/down_result/not_modified");
            goto print;
        }
    case -701:
    case -702:
    case -703:
        if ((D_004885B0.f10688 & 0x3800) != 0x800) {
            goto connect;
        }
        switch (D_004885B0.f10738) {
        case -701:
            path = DNAS_STRING("debug_fermat/id_result/not_registered");
            goto print;
        case -702:
            path = DNAS_STRING("debug_fermat/id_result/invalid_category");
            goto print;
        case -703:
            path = DNAS_STRING("debug_fermat/id_result/not_join_in_this_category");
            goto print;
        }
    default:
        if (D_004885B0.f10738 < -805 && D_004885B0.f10738 != -896) {
            path = DNAS_STRING("debug_fermat/ng/unknown_ng/");
            err = 1;
            break;
        }
        D_004885B0.f10738 = 0;
    case 0:
    connect:
        if (mode == 0) {
            if (func_L00_00511C50(4) == 0) {
                path = DNAS_STRING("eu-gw/v2.5_i-connect");
            } else {
                path = DNAS_STRING("eu-gw/v2.5_d-connect");
            }
        } else {
            path = DNAS_STRING("eu-gw/v2.5_others");
        }
        break;
    }
print:
    func_0011A9EC(buf, path);
    if (err > 0) {
        s32 len = func_0011AB04(buf);
        s32 code = -800 - D_004885B0.f10738;
        func_001294A8__pal(buf + len, 3, D_004AD090, code);
    }
    DNAS_END(func_L00_00512788, 0, func_L00_004F9650);
    wipe(&path, 4);
    wipe(&err, 4);
    return func_0011AB04(buf);
}
