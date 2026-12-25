/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    u8 pad4[0x2669];
    u8 f266D;
    u8 pad266E[0x892];
    s32 f2F00;
    u8 pad2F04[0xC];
    s32 id;
} Player;

typedef struct {
    u8 pad0[0x2B8];
    Player *second;
    Player *first;
    u8 pad2C0[0x4C];
    s32 team;
    u8 pad310[0xC];
    f32 damage;
} Rig;

typedef struct {
    u8 pad0[0x170];
    Rig *rig;
} Vars;

typedef struct {
    u8 pad0[0x90];
    s32 f90;
    u8 pad94[0x18];
    Vars *vars;
} Moby;

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u32 color;
    u8 pad4[0xC];
} Team;

extern s32 D_0021E694;
extern s32 D_0021E698;
extern vu0_q D_003A2CA0[];
vu0_q *D_002217C4 = D_003A2CA0;
extern Team D_003B7D60[];
extern Moby *lobbed_shell_spawn(Moby *, s32, s32, vu0_q *, vu0_q *, s32, s32, f32, f32, f32, f32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern u32 color_mix(u32, u32, f32);
extern void func_L01_00441588(Moby *, vu0_q, vu0_q *, s32, u32, u32, f32, f32, f32);
extern void func_00438C90(s32, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Fires one barrel of a vehicle's gun, with a flash in the team's colour. */
Moby *func_L05_004675C0(Moby *moby, vu0_q position, s32 barrel, s32 kind, s32 flags) {
    Vars *vars = moby->vars;
    Rig *rig = vars->rig;
    Player *player = 0;
    s32 id = -1;
    Vector offset;
    Moby *shot;

    if (rig->first != 0) {
        player = rig->first;
        id = player->id;
    } else if (D_0021E694 == 0 && D_0021E698 == 0 && rig->second != 0) {
        player = rig->second;
        id = player->id;
    }
    offset.q = D_002217C4[barrel];
    shot = lobbed_shell_spawn(moby, kind, barrel + 9, &offset.q, &position, id, flags, 0.027777778f, 0.6666667f, 30.0f, vars->rig->damage);
    if (shot != 0) {
        u32 inner, outer;
        vu0_q front, tint, xy;

        if (player != 0) {
            shot->f90 = player->f0;
        }
        sound_play_moby(8, 0, moby);
        inner = color_mix(D_003B7D60[rig->team].color | 0x80000000, 0x80808080, 0.25f);
        outer = color_mix(D_003B7D60[rig->team].color | 0xA0000000, 0xA0808080, 0.25f);
        xy = vu0_pair_const_q(0x3EB33333, 0);
        tint = vu0_join(xy, vu0_pair_const_q(0, 0x3F800000));
        front = unit_of(D_002217C4[barrel]);
        func_L01_00441588(moby, tint, &front, barrel + 9, inner, outer, 0.2f, 0.5f, 3.0f);
        if (rig->first != 0 && rig->first->f266D != 0) {
            func_00438C90(0x1B, rig->first->f2F00);
        } else if (D_0021E694 == 0 && D_0021E698 == 0 && rig->second != 0) {
            func_00438C90(0x1B, rig->second->f2F00);
        }
    }
    return shot;
}
