/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xE0];
    s32 fE0;
    s32 fE4;
    u8 padE8[0xC];
    s32 fF4;
} Vars;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    u8 f20;
    u8 pad21[0xB];
    u8 f2C;
    u8 pad2D[0x7F];
    Vars *fAC;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *f3C;
} HitSlot;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    s32 f24;
    u8 pad28[4];
    f32 f2C;
} Hit;

typedef struct {
    s32 f0;
    u8 pad4[0x9C];
    vu0_q fA0;
    u8 padB0[0x25BD];
    u8 f266D;
    u8 pad266E[0x7B2];
    f32 f2E20;
} Player;

extern HitSlot D_0023F980[];
extern s32 level_game_time[];
extern Player *D_00344C38[];

extern Hit *moby_damage_get(Moby *, s32, s32);
extern void func_L41_00413148(Moby *, s32, Hit *);
extern void moby_set_state(Moby *, s32, s32);
extern Player *func_00510FB8(s32);
extern s32 pickup_event_pending_open(Moby *);
extern void func_L41_004117A0(Moby *, Player *);
extern s32 func_L41_00411C20(Player *, Moby *);
extern void pickup_event_send_player(Moby *, s32);
extern s32 func_L01_004CA708(Moby *);
extern void func_L01_00426E70(Moby *);

/* The hit the item took, if any. */
static __inline__ Hit *get_hit(Moby *moby) {
    if (moby->f2C == 0xFF || (D_0023F980 + moby->f2C)->f3C != moby) {
        return 0;
    }
    return moby_damage_get(moby, 0x581801, 0);
}

/* The square of the distance. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum;

    sum = vu0_reduce_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Looks for a living player near the item who may take it, and tells the others. */
static __inline__ void look_for_player(Moby *moby) {
    s32 i;

    for (i = 0; i < 10; i++) {
        Player *player = D_00344C38[i];

        if (player != 0 && distance2(player->fA0, moby->f10) < 4.5f && func_L41_00411C20(player, moby) &&
            player->f2E20 > 0.0f) {
            pickup_event_send_player(moby, player->f0);
            break;
        }
    }
}

/* Update of an item in the tower. State 1 waits for a hit; 2, 4 and 5 look for a player near; 6 brings the item
 * back after its delay. */
s32 func_L41_00411F60(Moby *moby) {
    Vars *vars = moby->fAC;
    Hit *hit = get_hit(moby);
    Player *player;
    s32 use;

    if (hit != 0 && hit->f24 == 0x100000) {
        hit = 0;
    }
    moby->f2C = 0xFF;
    switch (moby->f20) {
    case 2:
        look_for_player(moby);
        break;
    case 1:
        if (hit != 0 && hit->f2C > 0.0f && pickup_event_pending_open(moby) == 0) {
            func_L41_00413148(moby, 0, hit);
            use = 1;
            moby_set_state(moby, 2, -1);
            player = 0;
            if (hit->f20 != 0) {
                player = func_00510FB8(hit->f20);
                if (player != 0 && player->f266D == 0) {
                    use = 0;
                }
            }
            if (use != 0) {
                func_L41_004117A0(moby, player);
            }
        }
        break;
    case 4:
    case 5:
        look_for_player(moby);
        break;
    case 6:
        if (vars->fF4 != 0 && vars->fE0 > 0 && vars->fE0 < level_game_time[0] - vars->fE4) {
            if (func_L01_004CA708(moby) == 0) {
                func_L01_00426E70(moby);
            }
        }
        break;
    }
    return 0;
}
