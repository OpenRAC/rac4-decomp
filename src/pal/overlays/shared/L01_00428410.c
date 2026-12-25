/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    s32 glow[4];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x10];
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x34];
    u16 timer;
    u8 pad6C[0x40];
    Vars *vars;
    u8 padB0[0xE];
    u8 entered;
    u8 padBF;
    vu0_q basis[3];
    f32 rotation[4];
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
} Player;

extern s32 *hero_count_ptr;
extern s32 draw_callbacks[2];
f32 D_L01_00221274 = 4.0f;

extern void func_L01_006B9310(Moby *, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern f32 func_00454328(f32, f32);
extern void func_00477680__pal(vu0_q *, f32 *);
extern void func_L01_00428998(Moby *);
extern void func_L01_00428B58(Moby *);
extern void func_L01_00428BD0(void *);
extern Player *func_00511CC0(s32);
extern s32 func_L01_00427C80(Player *, Moby *, s32);
extern s32 func_L01_00427B10(Player *, Moby *);
extern void func_00449A28(void *, void (*)(void *), void *);

/* Whether this is the first update in the state. */
static __inline__ s32 first_frame(Moby *moby)
{
    if ((moby->entered ^ 1) & 1) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* Turns the first two rows of the basis around the third; half is half the angle. */
static __inline__ void turn_basis(const vu0_q *m, Moby *moby, f32 half)
{
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(half, vf15);
    vu0_q quat = vu0_sub_y_w(vu0_scale_xyz(m[2], lanes), vu0_clear(), lanes);

    moby->basis[0] = vu0_spin(moby->basis[0], vu0_scale(quat, vu0_root2_x()));
    moby->basis[1] = vu0_spin(m[1], vu0_scale(quat, vu0_root2_x()));
}

/* Turns the pickup a little further around its own axis. */
static __inline__ void turn_pickup(Moby *moby)
{
    if (moby->rotation[0] == 0.0f && moby->rotation[1] == 0.0f) {
        moby->rotation[2] = func_00454328(moby->rotation[2], 0.09424779f);
    } else {
        turn_basis(moby->basis, moby, -0.047123894f);
        func_00477680__pal(moby->basis, moby->rotation);
    }
}

/* Whether a player is within the pickup's reach. */
static __inline__ s32 in_reach(Player *player, Moby *moby)
{
    vu0_q saved[1];
    vu0_q offset = vu0_sub_xyz(player->position, moby->position);

    offset = vu0_mul(offset, offset);
    saved[0] = vu0_sum_lo_xyz(offset, vu0_ones());
    return vu0_read_x(saved[0]) < D_L01_00221274;
}

/* Update function of a respawning pickup: it rises off its base, turns in
 * place while it waits, and is gone for a while after a player took it. */
void func_L01_00428410(Moby *moby)
{
    Vars *vars = moby->vars;
    s32 i;
    s32 k;
    vu0_q rise;

    switch (moby->state) {
    case 0:
        rise = vu0_resize_at(&moby->basis[2], 0.75f);
        moby->position = vu0_add_xyz(moby->position, rise);
        func_L01_006B9310(moby, -1, 1);
        for (k = 3; k >= 0; k--) {
            vars->glow[k] = 0;
        }
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (first_frame(moby)) {
            moby->flags &= ~0x41;
        }
        turn_pickup(moby);
        if (moby->visible != 0) {
            func_L01_00428998(moby);
        }
        for (i = 0; i < *hero_count_ptr; i++) {
            Player *player = func_00511CC0(i);

            if (player != 0 && (u8)in_reach(player, moby)) {
                if (func_L01_00427C80(player, moby, 1)) {
                    moby->flags |= 0x41;
                    func_00474368(moby, 2, -1);
                    break;
                }
                if (func_L01_00427B10(player, moby)) {
                    func_00474368(moby, 2, -1);
                    break;
                }
            }
        }
        break;
    case 2:
        moby->timer++;
        if (moby->visible != 0) {
            func_L01_00428998(moby);
            turn_pickup(moby);
        }
        if (moby->timer > 75) {
            moby->flags &= ~0x41;
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        func_00449A28(draw_callbacks, func_L01_00428BD0, moby);
        moby->flags |= 0x41;
        break;
    }
    if (moby->visible == 0) {
        func_L01_00428B58(moby);
    }
}
