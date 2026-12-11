/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type2;

extern s32 func_0011AB04(u8 *);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_00126F40();
extern s32 func_00126F60(Type2 *, s32);
extern s32 func_0012C2B0(s32 a0, s32 a1, s32 a2);
extern s32 func_0012C330(s32 arg0);
extern s32 func_0012CBE0(s32 a0, s32 a1, char *a2, u32 *a3);
extern u8 D_00169580[];
extern u8 D_00169B35[];

/* Formats null-separated arguments, DMAs embedded module to IOP, and executes it. */
s32 func_01EC3028(char *arg0, char *arg1, u32 *arg2) {
    Type2 dma;
    char buf[0x100];
    u32 status;
    char *p;
    s32 len;
    s32 size;
    s32 iop;

    status = 0;
    *arg2 = 0;
    p = buf;
    if (arg1 != NULL) {
        len = func_0011AB04((u8 *)arg0) + func_0011AB04((u8 *)arg1) + 2;
        if (len >= 0xFB) {
            return 0;
        }
        func_0011AFC8(p, arg0, 0xFB);
        p += func_0011AB04((u8 *)arg0);
        *p++ = '\0';
        func_0011AFC8(p, arg1, 0xFB);
        p += func_0011AB04((u8 *)arg1);
        *p = '\0';
    } else {
        len = func_0011AB04((u8 *)arg0) + 1;
        if (len >= 0xFB) {
            return 0;
        }
        func_0011AFC8(p, arg0, 0xFB);
        p += func_0011AB04((u8 *)arg0);
        *p = '\0';
    }
    size = ((s32)(D_00169B35 - D_00169580) + 0xF) & -0x10;
    iop = func_0012C2B0(0, size, 0);
    if (iop != 0) {
        s32 id;
        dma.f0 = (s32)D_00169580;
        dma.f4 = iop;
        dma.f8 = size;
        dma.fC = 0;
        id = func_00126F60(&dma, 1);
        if (id != 0) {
            while (func_00126F40(id) >= 0) {
            }
            func_0012CBE0(iop, len, buf, &status);
            *arg2 = status >> 8;
        }
        func_0012C330(iop);
    }
    return 0;
}
