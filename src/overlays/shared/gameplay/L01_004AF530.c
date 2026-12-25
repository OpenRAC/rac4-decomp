/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"

typedef struct Type4 {
    u8 pad0[0xC0];
    vu0_q fC0;
} Type4;

typedef struct Type3 {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x2400];
    s32 f24B0;
    u8 pad24B4[0x230];
    u8 *f26E4;
    u8 pad26E8[0x808];
    Type4 *f2EF0;
} Type3;

typedef struct Type2 {
    u8 pad0[0x88];
    s32 f88[1];
} Type2;

typedef struct Type1 {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type1;

extern void *local_hero_get(s32 arg0);
extern s32 weapon_has_ammo(u8 *arg0, s32 arg1);
extern s16 weapon_get_ammo(u8 *a0, s32 a1);
extern void weapon_set_ammo(u8 *a0, s32 a1, s32 a2);
extern s32 func_00522868(u8 *p, s32 a);
extern void func_004A7C50(int arg0);
extern void func_L01_004AFBE0(vu0_q pos, vu0_q dir, s32 item, s32 count);

/* Releases the item held in slot idx: reports it through func_L01_004AFBE0 when the inventory has it, then clears it. */
void func_L01_004AF530(Type1 *obj, s32 idx) {
    Type2 *d = obj->fAC;
    Type3 *p;
    s32 item;

    if (d->f88[idx] != -1) {
        p = local_hero_get(idx);
        item = d->f88[idx];
        if (weapon_has_ammo(p->f26E4, item)) {
            vu0_q dir = p->f2EF0->fC0;
            /* Negate x, y and z (vf0 is the zero vector). */
            __asm__("vsub.xyz %0, $vf0, %0" : "+j"(dir));
            func_L01_004AFBE0(p->fA0, dir, item, weapon_get_ammo(p->f26E4, item));
        }
        weapon_set_ammo(p->f26E4, item, 0);
        func_00522868((u8 *)p, 1);
        p->f24B0 = 0;
        d->f88[idx] = -1;
        func_004A7C50(idx);
    }
}
