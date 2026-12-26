/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_10.h"
#include "names/pal/levels.h"

/* What the sequence keeps for itself: lists and numbers of the objects it handles. */
typedef struct {
    s32 group; /* the group to wait for */
    s32 wait_camera_scene;
    s32 f8;
    s32 fC;
    s32 ship; /* the number of the ship */
    s32 f14;
    s32 exit_camera_scene;
    s32 departure_camera_scene;
} LevelEndSequenceVars;

/* An object. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 mode_flags;
    u8 pad36[0x6A - 0x36];
    u16 timer;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    LevelEndSequenceVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 fBE;
    u8 padBF;
    vu0_q basis[4];
} Moby;

/* A player. */
typedef struct {
    u8 pad00[0xB0];
    vu0_q rotation;
} Player;

/* The state of a level that holds the squad. */
typedef struct {
    u8 pad00[0x1D0];
    Moby *members[4];
} Squad;

/* Is the finale running. */
extern s32 D_0021EADC;

/* All objects, and the lists of objects by group. */
extern Moby *moby_array[1];
extern s32 moby_group_max;
extern s16 *moby_group_lists[];

/* The enemies that are alive. */
extern s32 D_0021E784;
extern Moby *D_00244980[];

/* The players. */
extern Player *hero_list[];

extern void moby_delete_pal(void *);
extern void moby_update_bounds(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern Squad *squad_get_pal(void);
extern s32 sound_play_class_at(s32, s32, void *, void *, s32);
extern void hero_teleport(Player *, void *, void *, s32, s32, s32, s32, s32);
extern s32 camera_scene_is_running(s32);
extern void message_request_if_not_shown_pal(s32, s32, s32);
extern void hover_smoke_dust_spawn_l10(Moby *, f32);

/* Says once for each state that it is new. */
static __inline__ s32 first(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Two pairs of words as a quadword. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The place everybody is put at. */
static __inline__ vu0_q stage(void) {
    return join(vu0_xy_const(0x4383E148, 0x43C08666), vu0_z_const(0x42C94CCD));
}

/* The sequence that ends the level: waits for a group, puts players and squad in their places, clears the enemies and flies
 * the ship away. */
void level_end_sequence_update_l10(Moby *moby) {
    LevelEndSequenceVars *vars = moby->vars;
    s32 i;

    if (vars == NULL) {
        return;
    }
    if (moby->state == 0) {
        moby->f30 = 0xFF;
        moby_array[0][vars->ship].f32 = 0xFF;
        moby_array[0][vars->ship].f30 = 0xFF;
        moby_array[0][vars->ship].collision = 0;
        func_00474368(moby, 1, -1);
        return;
    }
    if (D_0021EADC == 1 && moby->state < 3) {
        func_00474368(moby, 3, -1);
    }
    switch (moby->state) {
    case 1: {
        s32 ready = 1;
        s16 *p;

        for (p = moby_group_lists[vars->group];
             (vars->group & 0xFF) != 0xFF && vars->group <= moby_group_max && p != 0 && (p[-1] >= 0 || p == moby_group_lists[vars->group]);
             p++) {
            Moby *member = &moby_array[0][*p & 0x7FFF];

            if (member == NULL) {
                break;
            }
            if (!(member->fBE & 4)) {
                ready = 0;
                break;
            }
        }
        if (ready) {
            func_00474368(moby, 2, -1);
        }
        break;
    }
    case 2:
        if (first(moby)) {
            moby_array[0][vars->f8].fBE |= 4;
        }
        break;
    case 3:
        if (camera_scene_is_running(vars->wait_camera_scene)) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        message_request_if_not_shown_pal(0x27F0, 0x177, 2);
        if (first(moby)) {
            Player *player;

            for (i = 0; i < D_0021E784; i++) {
                if (D_00244980[i]->class_id != 0x23F7) {
                    moby_delete_pal(D_00244980[i]);
                }
            }
            for (i = 0, player = hero_list[0]; i < 10; i++, player = hero_list[i]) {
                if (player != NULL) {
                    vu0_q place = stage();

                    hero_teleport(player, &place, &player->rotation, -1, 1, 1, 0, 1);
                }
            }
            for (i = 0; i < 4; i++) {
                Moby *member = squad_get_pal()->members[i];

                if (member != NULL) {
                    member->position = stage();
                }
            }
        }
        if (moby->timer == 0xC8) {
            s16 *p;

            for (p = moby_group_lists[vars->group];
                 (vars->group & 0xFF) != 0xFF && vars->group <= moby_group_max && p != 0 && (p[-1] >= 0 || p == moby_group_lists[vars->group]);
                 p++) {
                Moby *member = &moby_array[0][*p & 0x7FFF];

                if (member == NULL) {
                    break;
                }
                if (member->state != 0xFE) {
                    if (member->state != 0xFD) {
                        moby_delete_pal(member);
                    }
                }
            }
            moby_array[0][vars->fC].fBE |= 4;
        }
        if (camera_scene_is_running(vars->exit_camera_scene)) {
            func_00474368(moby, 5, -1);
        }
        break;
    case 5:
        if (first(moby)) {
            moby_array[0][vars->fC].mode_flags |= 1;
            moby_array[0][vars->fC].f31 = 0;
            moby_array[0][vars->fC].collision = 0;
        }
        if (camera_scene_is_running(vars->departure_camera_scene)) {
            func_00474368(moby, 6, -1);
        }
        break;
    case 6: {
        Moby *ship = &moby_array[0][vars->ship];
        vu0_q way, up;
        f32 speed;

        if (first(moby)) {
            ship->position = vu0_set_w(ship->position, vu0_w_bits(0));
            sound_play_class_at(0, 0x130, ship, &ship->position, ship->class_id);
        }
        up = ship->basis[2];
        speed = vu0_lane_w(ship->position) + 0.0016000001f;
        way = vu0_resize_copy(up, speed);
        ship->position = vu0_add_xyz(ship->position, way);
        ship->position = vu0_set_w(ship->position, vu0_w_float(speed));
        hover_smoke_dust_spawn_l10(ship, collision_ground_height(ship->position, 0, 0, 0.5f, 32.0f));
        moby_update_bounds(ship);
        break;
    }
    }
    moby->timer++;
}
