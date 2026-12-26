/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 timer_tick_halfword(u16 *);
extern f32 lerp_float_pal(f32, f32, f32);
extern void moby_set_width_height(void *, f32, f32);
extern void func_00474368(void *, s32, s32);
extern void moby_delete_pal(void *);

typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[2];
    u8 x23;
    u8 pad24[0x6A - 0x24];
    u16 x6A;
    u8 pad6C[0xBE - 0x6C];
    u8 xBE;
} Obj;

void moby_2609_update(Obj *o)
{
    s32 t;
    f32 k;
    f32 r;
    f32 a;

    switch (o->x20) {
    case 0:
        if ((o->xBE ^ 1) & 1) {
            o->xBE |= 1;
            t = 1;
        } else {
            t = 0;
        }
        if (t) {
            o->x6A = 5;
        }
        timer_tick_halfword(&o->x6A);
        moby_set_width_height(o, 4.0f, lerp_float_pal(10.0f, 0.0f, (f32)o->x6A / 6.0f));
        if (o->x6A == 0) {
            func_00474368(o, 1, -1);
        }
        break;
    case 1:
        if ((o->xBE ^ 1) & 1) {
            o->xBE |= 1;
            t = 1;
        } else {
            t = 0;
        }
        if (t) {
            o->x6A = 0x21;
        }
        k = 10.0f;
        timer_tick_halfword(&o->x6A);
        r = (f32)o->x6A / 40.0f;
        a = lerp_float_pal(k, 4.0f, r);
        moby_set_width_height(o, a, lerp_float_pal(1.0f, k, r));
        o->x23 = r * 128.0f;
        if (o->x6A == 0) {
            moby_delete_pal(o);
        }
        break;
    }
}
