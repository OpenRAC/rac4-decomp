/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x50];
    f32 x50;
    u8 pad54[0x1E4 - 0x54];
    s32 x1E4;
    s32 x1E8;
    u8 pad1EC[0x204 - 0x1EC];
    s32 x204;
    u8 pad208[0x260 - 0x208];
    f32 x260;
    u8 pad264[0x302 - 0x264];
    s16 x302;
    u8 pad304[0x32C - 0x304];
    f32 x32C;
} Vars;

typedef struct {
    u8 pad0[0x54];
    u8 x54;
    u8 pad55[0x6A - 0x55];
    u16 x6A;
    u8 pad6C[0xAC - 0x6C];
    Vars *xAC;
    u8 padB0[0xBE - 0xB0];
    u8 xBE;
} Moby;

s16 D_002221C6 = 0;
extern u8 *D_00362C38[];

extern void func_L15_004DF1B8(Moby *, s32, f32);
extern void func_00474148(void *, s32, s32, f32);
extern void control_boss_switch_group(Moby *m, s32 a, s32 b);
extern void func_L15_004D8828(Moby *m, s32 a);
extern f32 func_00476080(f32 *, f32, f32);
extern s32 func_00472DF8(void *, s32, s32);
extern void func_00474368(void *, s32, s32);

void func_L15_004DDF70(Moby *o)
{
    Vars *v = o->xAC;
    s32 t;
    s32 ok;
    s32 i;
    u8 *p;

    if (!(o->xBE & 2)) {
        o->xBE |= 2;
        t = 1;
    } else {
        t = 0;
    }
    if (t) {
        func_L15_004DF1B8(o, 3, 3.0f);
        if (o->x54 != 11) {
            func_00474148(o, 11, 8, 0.0f);
        }
        control_boss_switch_group(o, 0, 0);
        func_L15_004D8828(o, 0);
    }
    if (v->x302 == 1) {
        func_00476080(&v->x260, 1.0f, 0.0198675506f);
        ok = 1;
        i = 0;
        p = D_00362C38[0];
        do {
            if (p != NULL) {
                if (!func_00472DF8(p + 0xA0, v->x204, 0)) {
                    ok = 0;
                }
            }
            i++;
            p = D_00362C38[i];
        } while (i < 10);
        if (ok) {
            if (v->x1E4 == 0) {
                control_boss_switch_group(o, 1, 0);
            }
        } else if (v->x1E4 != 0) {
            control_boss_switch_group(o, 0, 0);
        }
        if (ok && v->x1E8 == 0 && v->x32C != 0.0f) {
            func_00474368(o, 0, 3);
            v->x50 = v->x50 > 100.0f ? v->x50 : 100.0f;
            D_002221C6 = 0;
            func_L15_004D8828(o, 1);
        }
    }
    o->x6A++;
}
