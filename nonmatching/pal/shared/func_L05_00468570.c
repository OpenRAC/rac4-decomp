/* cflags: @divpad -mvu0-use-vf0-vf5 */
/* PAL near miss. SIZE ours 620 / disc 628.
 * Check: python3 tools/check_func.py --version pal func_L05_00468570 nonmatching/pal/shared/func_L05_00468570.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0000[0x266D];
    u8 x266D;
    u8 pad266E[0x2F10 - 0x266E];
    s32 x2F10;
} Hero;

typedef struct {
    u8 pad000[0x2B8];
    Hero *x2B8;
    Hero *x2BC;
    u8 pad2C0[0x318 - 0x2C0];
    f32 x318;
} Turret;

typedef struct {
    u8 pad000[0x170];
    Turret *x170;
    u8 pad174[0x1F0 - 0x174];
    u8 x1F0;
} TurretVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    TurretVars *vars;
} Moby;

typedef struct {
    u8 pad00[0x90];
    s32 x90;
} Shot;

typedef struct {
    vu0_q row[4];
} Bone;

extern vu0_q D_003B0000;
vu0_q *D_L05_00221840 = &D_003B0000;
extern s32 D_0021E8A4;
extern void func_L00_005F4188(u8 *, vu0_q *, s32);
extern void func_0046D160(Moby *, s32, Bone *);
extern s32 func_L01_006BA920(Hero *, s32, u8, u8 *, vu0_q *, s32);
extern Shot *func_L05_003EAF38(vu0_q *, vu0_q *, Moby *, s32, u32, f32, f32);
extern void func_L05_003EB1B8(Shot *, s32);
extern void func_004E2EF0(s32, s32, Moby *);

/* A point given in the frame of a bone. */
static __inline__ vu0_q bone_point(vu0_q point, const vu0_q *bone) {
    vu0_q saved[1];

    saved[0] = vu0_turn4(point, bone);
    return saved[0];
}

/* Two copies of the way from one point to another. */
static __inline__ void two_ways(vu0_q to, vu0_q from, vu0_q *first, vu0_q *second) {
    vu0_q way = vu0_sub_xyz(to, from);
    vu0_q other = vu0_copy(way);

    *first = way;
    *second = other;
}

/* Fires at a target: hits it at once, or sends a shot that flies there. */
void func_L05_00468570(Moby *moby, vu0_q *target, u8 *victim, u32 kind)
{
    TurretVars *vars = moby->vars;
    Hero *owner;
    s32 id;
    Bone bone;
    vu0_q point, step, gap, aim;
    Shot *shot;

    if (!vars->x170->x2B8 && !vars->x170->x2BC)
        return;
    owner = vars->x170->x2BC;
    if (vars->x170->x2B8)
        owner = vars->x170->x2B8;
    id = -1;
    if (owner)
        id = owner->x2F10;
    if (victim)
        func_L00_005F4188(victim, target, 0);
    two_ways(*target, moby->position, &gap, &aim);
    func_0046D160(moby, 8, &bone);
    point = bone_point(*D_L05_00221840, bone.row);
    if (D_0021E8A4 == 1)
        step = vu0_resize_at(&aim, 1.2f);
    else {
        aim = gap;
        step = vu0_resize_at(&aim, 1.8000001f);
    }
    if (kind == 0xFFFFFFFF) {
        func_L01_006BA920(owner, 9, 0, victim, target, 0);
        vars->x1F0 = 0xC;
    } else {
        shot = func_L05_003EAF38(&point, &step, moby, id, kind, 8.0f, vars->x170->x318);
        if (shot) {
            func_L05_003EB1B8(shot, 0x32);
            shot->x90 = *(s32 *)owner;
            if (owner && !owner->x266D)
                vars->x1F0 = 0xC;
            func_004E2EF0(7, 0, moby);
        }
    }
}
