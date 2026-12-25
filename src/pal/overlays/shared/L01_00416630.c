/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x26E4];
    u8 *f26E4;
    u8 pad26E8[0x2CD0 - 0x26E8];
    vu0_q f2CD0;
    u8 pad2CE0[0x2EF0 - 0x2CE0];
    void *f2EF0;
} Hero;

typedef struct {
    vu0_q f0;
    u8 pad10[0x31];
    u8 f41;
    u8 pad42[0x6];
    u8 f48;
    u8 pad49[0x1B];
    Hero *f64;
    s32 f68;
} Data;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Data *fAC;
    u8 padB0[0xC];
    u16 fBC;
} Moby;

typedef struct {
    vu0_q f0;
    void *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 f1C;
    s32 f20;
} Damage;

extern s32 D_L00_00222390[2];
extern s32 D_0021EE54;
extern s32 coll_hit_moby[];
extern s32 func_0047C6F8(vu0_q, f32, f32 *);
extern s32 explosion_spawn(vu0_q, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern f32 func_00472EB8(f32, f32);
extern vu0_q func_004784B8(f32);
extern s32 func_00472E70(s32, s32);
extern void func_L01_005D2EA0(vu0_q *, vu0_q *, s32, f32);
extern s32 func_0054A340(u8 *, s32);
extern f32 func_005499E0(u8 *, s32, s32, s32);
extern s16 func_0054BD48(u8 *, s32);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);

/* The vector at an address. */
static __inline__ vu0_q get(const vu0_q *v) {
    return *v;
}

/* Adds v to the vector at d. */
static __inline__ void add(vu0_q *d, vu0_q v) {
    *d = vu0_add_xyz(*d, v);
}

/* Draws the hit flash and sparks of a shot when the spot is in view, then hands the damage record with the weapon's effect flags to the target. */
void func_L01_00416630(Moby *moby, vu0_q *hit) {
    vu0_q push;
    vu0_q at;
    Data *data;
    s32 seen = 0;
    s32 i;
    s32 acc;
    f32 size;

    data = moby->fAC;
    at = *hit;
    if (func_0047C6F8(vu0_set_w(moby->f10, vu0_w_const(0x3FC0)), 96.0f, 0) >= 0 || data->f48 == 1) {
        seen = 1;
    }
    if ((u8)seen) {
        explosion_spawn(get(&at), 0.13f, 0.0f, 0, 0xC, 4, 5, 5, 0, 0, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0x800, 0,
                      0xF78E38, 0xF76300, 0xFF7F40, 0xFF20FF, 0xFF8F00, 0xFF6430, 0x7FFFA0FF, 0x28FF00FF,
                      0xFF6430, 0, 0, 0, *(vu0_q *)D_L00_00222390);
        push = vu0_sub_xyz(data->f64->f2CD0, moby->f10);
        size = func_00472EB8(0.1f, 0.2f);
        push = vu0_resize_at_acc(&push, size, &acc);
        for (i = 0; i < 2; i++) {
            vu0_q jitter = func_004784B8(0.05f);

            add(&push, jitter);
            func_L01_005D2EA0(&at, &push, (func_00472E70(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
        }
    }
    if (D_0021EE54 == 1) {
        return;
    }
    if ((data->f68 == 0 || data->f68 == coll_hit_moby[0]) && !func_0054A340(data->f64->f26E4, 5)) {
        return;
    }
    {
        Damage damage;

        damage.f10 = moby;
        damage.f14 = 0x80801;
        if (data->f41) {
            damage.f14 = 0x2080801;
        }
        damage.f1C = func_005499E0(data->f64->f26E4, 5, 0, 1);
        damage.f20 = 1;
        damage.f0 = data->f0;
        vu0_normalize(&damage.f0);
        damage.f0 = vu0_set_w(damage.f0, vu0_w_bits(0x45AFDF66));
        damage.f18 = 3;
        damage.f19 = 2;
        damage.f1A = moby->fBC;
        if (func_0054BD48(data->f64->f26E4, 5) == 3)
            damage.f14 |= 0x800000;
        if (func_0054BD48(data->f64->f26E4, 5) == 7)
            damage.f14 |= 0x80;
        if (func_0054BD48(data->f64->f26E4, 5) == 8)
            damage.f14 |= 0x40;
        if (func_0054BD48(data->f64->f26E4, 5) == 6)
            damage.f14 |= 0x100;
        if (func_0054BD48(data->f64->f26E4, 5) == 5)
            damage.f14 |= 0x400;
        coll_test_sphere(&at, 1, data->f64->f2EF0, &damage, 2.0f);
    }
}
