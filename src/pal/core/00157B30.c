/* cflags: -mvu0-use-vf0-vf2 */
/* C adapted from OpenRAC/rac3-decomp func_00193178. */
#include "common.h"
#include "names/pal/resident_data.h"

typedef union {
    u8 b[8];
    unsigned long q;
    struct { u32 a : 1; } f;
    u16 h[4];
} Cfg;

typedef struct {
    u8 pad0[8];
    s32 x8;
    s32 xC;
    s32 x10;
    u8 pad14[0xB3 - 0x14];
    u8 xB3;
    u8 padB4[0xBD - 0xB4];
    u8 xBD;
} S_143950;

extern S_143950 D_00171DB8;
extern s32 progressive_scan;
extern s32 D_0021DB28;
extern s32 D_0021DB2C;

void func_00157B30__pal(char *str) {
    Cfg cfg;
    u8 *s = (u8 *)str;
    u8 *d = cfg.b;
    s32 hi, lo;
    s32 f1, f25, f2, f3, f14;
    while (*s != 0) {
        hi = -1;
        lo = -1;
        if (*s >= '0' && *s <= '9') {
            hi = *s - '0';
        } else if (*s >= 'A' && *s <= 'F') {
            hi = *s - 'A' + 10;
        }
        if (s[1] >= '0' && s[1] <= '9') {
            lo = s[1] - '0';
        } else if (s[1] >= 'A' && s[1] <= 'F') {
            lo = s[1] - 'A' + 10;
        }
        s += 2;
        *d++ = (hi << 4) + lo;
    }
    f1 = (s32)(cfg.q >> 1);
    f2 = (s32)(cfg.q >> 2);
    f3 = (s32)(cfg.q >> 3);
    f14 = (s32)(cfg.q >> 14);
    f25 = (s32)(cfg.q >> 25);
    progressive_scan = f1 & 1;
    D_00171DB8.xB3 = cfg.f.a;
    D_00171DB8.x8 = f2 & 1;
    D_00171DB8.xC = f3 & 0x7FF;
    D_00171DB8.x10 = f14 & 0x7FF;
    D_00171DB8.xBD = f25 & 7;
    D_0021DB28 = cfg.h[2];
    D_0021DB2C = cfg.h[3];
}
