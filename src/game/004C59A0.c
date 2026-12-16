/* cflags: @divpad -ffast-math */
#include "common.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
typedef struct {
    s32 state;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 flags;
    u8 pad[0xB30 - 0x14];
} Slot;
extern s32 func_0044B080(f32);
extern s32 func_004534D0(s32 *);
extern s32 func_004A1730(void *);
extern void func_004C5FC8(void);
extern void func_004C61B8(void);
extern void func_004C6DD0(void);
extern void func_004C7240(void);
extern void func_005014B0(s32 *a0);
extern s32 func_00505410(u32 id, f32 amount);
extern s32 func_00505B20(void);
extern s32 D_002218C8;
extern Slot D_0030B9D8[];

/* Per-slot update: advances the state at +0, then runs the handlers selected by the flag bits at +0x10. */
void func_004C59A0(s32 *arg0) {
    s32 slot = func_00505B20();
    Slot *s = &D_0030B9D8[slot];

    switch (s->state) {
    case 1:
        func_004C7240();
        break;
    case 0:
        s->state = 1;
        break;
    case 2:
        if (func_004534D0(&s->f8) != 0) {
            func_005014B0(arg0);
        } else {
            f32 t;
            f32 ten;
            func_0044B080(0.05f);
            ten = 20.0f;
            t = (f32)s->f8 - 10.0f;
            t = t / ten;
            func_00505410(D_002218C8, MAX(MIN(t, 1.0f), 0.0f));
        }
        break;
    }
    if (D_0030B9D8[slot].flags & 4) {
        func_004C61B8();
    }
    func_004A1730((u8 *)s + 0xAB4);
    if (D_0030B9D8[slot].flags & 2) {
        func_004C6DD0();
    }
    if (D_0030B9D8[slot].flags & 1) {
        func_004C5FC8();
    }
}
