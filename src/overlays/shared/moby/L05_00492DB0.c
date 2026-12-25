/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad000[0x218];
    u8 f218;
    u8 pad219[0x57];
    vu0_q f270;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
} Moby;

typedef struct {
    vu0_q f00;
    vu0_q f10;
    Moby *f20;
} Hit;

typedef struct {
    vu0_q f00;
    Moby *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    s16 f1A;
    f32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
} Damage;

extern Hit D_00240740[];

extern s32 func_00442EC0(vu0_q *, vu0_q *, s32, Moby *, s32, Hit *);
extern void moby_damage_queue(Moby *, Damage *);
extern void sound_play_class_on_moby(s32, s32, s32, s32);

/* Damages every moby of another team that the line between two points hits. */
void func_L05_00492DB0(s32 id, Moby *moby, vu0_q from, vu0_q to) {
    Vars *vars = moby->fAC;
    Hit *hit = D_00240740;
    s32 found = 0;
    s32 count = func_00442EC0(&from, &to, 9, moby, 0, hit);
    Damage damage;
    s32 i;

    damage.f10 = moby;
    damage.f14 = 0x20001;
    damage.f1C = vars->f218;
    damage.f20 = 0x20001;
    damage.f18 = 5;
    damage.f19 = 1;
    damage.f1A = moby->fBC;
    damage.f28 = 0;
    damage.f00 = moby->fAC->f270;
    vu0_normalize(&damage.f00);
    for (i = 0; i < count; i++) {
        Moby *target = hit[i].f20;

        if (target->fBC != moby->fBC) {
            found = 1;
            if (damage.f1C > 0.0f) {
                moby_damage_queue(target, &damage);
            }
        }
    }
    if (found) {
        sound_play_class_on_moby(5, 0, id, moby->fBC);
    }
}
