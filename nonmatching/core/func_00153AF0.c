/* Not matching yet: BYTES 96/320 (tools/try_func.py func_00153AF0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0011D5D8(const char *fmt, ...);
extern void func_00126BE0(s32);
extern s32 func_0012A718();
extern void func_00154240(void *);
extern u8 D_001A4448[];
extern u8 D_001A4468[];
extern u8 D_1BCC28[];

typedef struct {
    u8 pad[0x2C0];
    u16 f2C0;
    u16 f2C2;
    u16 f2C4;
    u16 f2C6;
    u16 f2C8;
    u16 f2CA;
    u16 f2CC;
    u16 f2CE;
    u32 f2D0;
} Cfg;

typedef struct { u32 v; } __attribute__((packed)) Unal32;

extern Cfg D_1B9540[];

void func_00153AF0(void) {
    u8 *s1 = D_1BCC28;
    Cfg *s0 = D_1B9540;
    u8 *arg;
    u64 b;
    u64 a;

    s0->f2C0 = *(u16 *)(s1 + 0x40);
    s0->f2C2 = *(u16 *)(s1 + 0x44);
    s0->f2C4 = 1;
    s0->f2C8 = 8;
    s0->f2C6 = 8;
    s0->f2CA = 0;
    s0->f2CC = 0;
    s0->f2CE = 0;
    s0->f2D0 = 0;
    arg = (u8 *)&s0->f2C0;
    if (func_0012A718(s1, 3, 1, arg, 0x20, arg, 0x20, func_00154240, arg) >= 0) {
        func_00126BE0(*(s32 *)(s1 + 0x28));
    }
    if (s0->f2D0 != 0) {
        for (;;) {
        }
    }
    s0 = D_1B9540;
    func_0011D5D8((const char *)D_001A4448, *(s16 *)&s0->f2CA, *(s16 *)&s0->f2CC, *(s16 *)&s0->f2CE);
    b = ((Unal32 *)((u8 *)s0 + 0x2CA))->v;
    a = *(u32 *)((u8 *)s0 + 0x2C4);
    if (b != a) {
        func_0011D5D8((const char *)D_001A4468);
        for (;;) {
        }
    }
}
