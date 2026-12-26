/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct VT {
    u8 p0[0x4C];
    s32 (*f4C)(void *);
} VT;

typedef struct {
    u8 p0[0x14];
    VT *vt;
    u8 p18[0x25CC - 0x18];
    s32 state;
    u8 p25D0[0x266D - 0x25D0];
    u8 is_local;
    u8 p266E[0x2E20 - 0x266E];
    f32 health;
    u8 p2E24[0x2EFC - 0x2E24];
    vu0_q *view_camera;
} Player;

typedef struct {
    u8 p0[0x14];
    f32 f14;
} Body;

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 p20[0xAC - 0x20];
    s32 *vars;
    u8 pB0[0xBC - 0xB0];
    s16 class_id;
    u8 pBE[0xE0 - 0xBE];
    vu0_q up_direction;
} Moby;

extern Player *player_get(s32);
extern Body *moby_get_damage_vars(Moby *);
extern s32 ui_player_widgets_create_level(s32);
extern void target_marker_add(s32, Moby *, u32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* How far point is from the player's first position, as a share of 150. */
static __inline__ f32 range_share(Player *player, const vu0_q *point) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(vu0_sub_xyz(*player->view_camera, *point)), vu0_ones()), saved)) / 150.0f;
}

/* When the moby's player is near a target moby of two classes and holds the aiming weapon,
   sends the homing shot towards the target's next position. */
void func_L01_0044BD58(Moby *moby, Moby *target) {
    Player *player;
    vu0_q point;
    vu0_q step;
    Body *body;
    f32 share;
    s32 k;

    if (*moby->vars != -1) {
        player = player_get(*moby->vars);
    } else {
        player = 0;
    }
    if (player == 0) {
        return;
    }
    if (target == 0 || (target->class_id != 0x2077 && target->class_id != 0x253A)) {
        return;
    }
    share = range_share(player, &target->pos);
    point = target->pos;
    body = moby_get_damage_vars(target);
    if (body != 0) {
        step = vu0_scale_xyz(target->up_direction, vu0_load_x(body->f14));
        point = vu0_add_xyz(point, step);
    }
    if (player->is_local != 0 && player->health > 0.0f) {
        k = player->state;
        if (k != 0x17) {
            if (k != 0x18) {
                if (k != 0x19) {
                    if (k != 0x1A) {
                        if (ui_player_widgets_create_level(player->vt->f4C(player)) == 0) {
                            vu0_q *aim = &point;

                            share = fabs_asm(0.9f - share * 0.65f);
                            if (player->is_local != 0) {
                                target_marker_add(player->vt->f4C(player), moby, 0xFF00FFFF, share, aim, 0x26, -1, 4,
                                                  0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                            }
                        }
                    }
                }
            }
        }
    }
}
