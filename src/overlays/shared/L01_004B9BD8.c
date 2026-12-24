/* cflags: -mvu0-use-vf0-vf3 @divpad -G16 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    f32 f10;
    f32 damage;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    struct Moby *owner;
    s16 fBC;
} Moby;

typedef struct {
    u8 pad00[0x18];
    Moby *f18;
} Hit;

typedef struct {
    vu0_q rows[3];
} Damage;

typedef struct {
    u8 pad00[2];
    u8 sprite;
    u8 blend;
} Particle;

typedef struct {
    u8 pad00[0x5C];
    u8 *f5C;
    u8 pad60[0x88 - 0x60];
    u8 *f88;
    u8 pad8C[0x1A4 - 0x8C];
    u8 *f1A4;
} Sprites;

extern Hit D_00242340;
extern vu0_q D_00242360[];
extern vu0_q D_00242380[];
extern Sprites D_00298958;
extern s32 D_002239D0[2];
extern s32 D_00222A98;
s32 D_00221ED0[3] = { 4, 20, 2 };
s32 D_00221EE0[3] = { 14, 40, 8 };

extern void func_L01_00592CD0(void *, Moby *, s32, f32);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, void *);
extern void func_00473A88(Moby *, s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern void func_00472798(vu0_q *, f32, f32);
extern Particle *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_0046BDD0(Moby *);
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern void func_L01_004BA8C0(Moby *);

/* Whether m is a live object of one of two classes. */
static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->f20 != 0xFE && m->f20 != 0xFD && (m->fBC == 0x186D || m->fBC == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether m is in the given state. */
static __inline__ s32 in_state(Moby *m, s32 state) {
    return m->f20 == state;
}

/* Tests the line between two points for a team and wakes a pod that it hits. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mode, Moby *ignore, void *record, s32 team) {
    s32 hit;

    func_004EE000(team);
    hit = func_00441088(from, to, mode, ignore, record);
    if (hit != 0) {
        if (is_pod(D_00242340.f18) && in_state(D_00242340.f18, 3)) {
            func_00473A88(D_00242340.f18, 4, -1);
        }
    }
    func_004EE150();
    return hit;
}

/* Moves a shot for one frame. Where it hits something it bursts into 48 rounds of three sparks and is removed; until then
 * it leaves three pairs of sparks behind it. Some results of the burst are not used. */
void func_L01_004B9BD8(Moby *moby) {
    Damage record;
    vu0_q previous;
    vu0_q reach;
    Particle *spark;
    s32 i, j, k, n;

    previous = moby->position;
    moby->position = vu0_add_xyz(moby->position, moby->vars->velocity);
    func_L01_00592CD0(&record, moby->owner, 1, moby->vars->damage);
    if (trace(&previous, &moby->position, 0, moby->owner, &record, -1)) {
        vu0_q drift, start;

        vu0_resize_at(D_00242380, 0.083333336f);
        reach = vu0_const_x(0x41200000);
        for (n = 0; n < 48; n++) {
            f32 turn, x;

            func_004725D8(0.0f, 0.5f);
            turn = func_004725D8(2.0f, 8.0f) * 0.016666668f;
            x = func_00472690();
            func_004FE850(D_002239D0, turn, x, func_00472690());
            func_004725D8(-0.2f, 0.2f);
            func_004725D8(0.1f, 0.2f);
            func_00472590(D_00221ED0[0], D_00221EE0[0]);
            func_00472590(D_00221ED0[1], D_00221EE0[1]);
            func_00472590(D_00221ED0[2], D_00221EE0[2]);
            func_00472798(&drift, 0.035f, 0.05f);
            start = vu0_add_xyz(vu0_scale_xyz(drift, reach), D_00242360[0]);
            spark = func_L00_00617B48(&start, &drift, func_00472590(10, 30), 0x308020, func_00472590(-1, -3), 0x80, 0, 0, 94500.0f, 199500.0f, 0.006666667f);
            if (spark != 0) {
                spark->blend = func_00472560(2) ? 0x48 : 0x44;
                spark->sprite = *D_00298958.f5C;
            }
            func_00472798(&drift, 0.01f, 0.04f);
            start = vu0_add_xyz(vu0_scale_xyz(drift, reach), D_00242360[0]);
            spark = func_L00_00617B48(&start, &drift, func_00472590(10, 30), 0x308020, func_00472590(-1, -3), 0x40, 0, 0, 73500.0f, 52500.0f, 0.006666667f);
            if (spark != 0) {
                spark->blend = func_00472560(2) ? 0x48 : 0x44;
                spark->sprite = *D_00298958.f1A4;
            }
            func_00472798(&drift, 0.01f, 0.03f);
            start = vu0_add_xyz(vu0_scale_xyz(drift, reach), D_00242360[0]);
            spark = func_L00_00617B48(&start, &drift, func_00472590(10, 30), 0x308020, func_00472590(-1, -3), 0x40, 0, 0, 73500.0f, 31500.002f, 0.006666667f);
            if (spark != 0) {
                spark->blend = func_00472560(2) ? 0x48 : 0x44;
                spark->sprite = *D_00298958.f88;
            }
        }
        func_0046BDD0(moby);
    } else {
        vu0_q drift, start;

        reach = vu0_const_x(0x41200000);
        for (i = 0; i < 2; i++) {
            func_00472798(&drift, 0.035f, 0.05f);
            start = vu0_add_xyz(vu0_scale_xyz(drift, reach), moby->position);
            spark = func_L00_00617B48(&start, &drift, func_00472590(10, 30), 0x308020, func_00472590(-1, -3), 0x80, 0, 0, 94500.0f, 199500.0f, 0.006666667f);
            if (spark != 0) {
                spark->blend = func_00472560(2) ? 0x48 : 0x44;
                spark->sprite = *D_00298958.f5C;
            }
        }
        for (j = 0; j < 2; j++) {
            func_00472798(&drift, 0.01f, 0.04f);
            start = vu0_add_xyz(vu0_scale_xyz(drift, reach), moby->position);
            spark = func_L00_00617B48(&start, &drift, func_00472590(10, 30), 0x308020, func_00472590(-1, -3), 0x40, 0, 0, 73500.0f, 52500.0f, 0.006666667f);
            if (spark != 0) {
                spark->blend = func_00472560(2) ? 0x48 : 0x44;
                spark->sprite = *D_00298958.f1A4;
            }
        }
        for (k = 0; k < 2; k++) {
            func_00472798(&drift, 0.01f, 0.03f);
            start = vu0_add_xyz(vu0_scale_xyz(drift, reach), moby->position);
            spark = func_L00_00617B48(&start, &drift, func_00472590(10, 30), 0x308020, func_00472590(-1, -3), 0x40, 0, 0, 73500.0f, 31500.002f, 0.006666667f);
            if (spark != 0) {
                spark->blend = func_00472560(2) ? 0x48 : 0x44;
                spark->sprite = *D_00298958.f88;
            }
        }
        func_004493E8(&D_00222A98, func_L01_004BA8C0, moby);
    }
}
