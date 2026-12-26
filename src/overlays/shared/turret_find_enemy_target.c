/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x98];
    s32 collision;
} Linked;

typedef struct {
    u8 pad0[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x31C - 0x2F4];
    s32 team;
    s32 f320;
    u8 pad324[0x348 - 0x324];
    Linked *f348;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *pvars;
} Moby;

typedef struct {
    u8 pad0[0x27B];
    u8 f27B;
} Other;

typedef struct {
    s32 id;
    u8 pad4[0x25CC - 4];
    s32 state;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 health;
    u8 pad2E24[0x2EFC - 0x2E24];
    Other *view_camera;
    u8 pad2F00[0x2F14 - 0x2F00];
    s32 team;
} Player;

typedef struct {
    u8 pad0[0x67];
    u8 f67;
} Info;

typedef struct {
    u8 pad0[0x2F14];
    s32 team;
} Owner;

typedef struct {
    s32 uid;
    u8 pad4[0x2B0 - 4];
    Info *f2B0;
    u8 pad2B4[4];
    Owner *driver;
    Owner *gunner;
} Turret;

extern const s32 guber_uid_none;
extern u32 guber_uid_type_mask;
extern u32 guber_uid_type_shift;
extern u32 moby_guber_uid(s32);
extern void *moby_get_guber(s32);
extern s32 hero_vehicle_is_wrecked(void *);
extern s32 node_turret_find_target(Moby *, Vars *, vu0_q *);
extern void *vehicle_find_by_moby(s32);

/* Copies a point and raises it by half a unit. */
static __inline__ void raise_point(vu0_q *out, const vu0_q *in) {
    *out = *in;
    *out = vu0_add_z(*out, vu0_const_x(0x3F000000));
}

/* Returns the handle of an enemy player or manned turret that this moby's search finds, or the
   local team handle when there is none or the moby's team takes no part. The do/while(0) around
   the handle's word lookup is only there to give the registers of the disc. */
s32 turret_find_enemy_target(Moby *moby, s32 force) {
    Vars *vars = moby->pvars;
    vu0_q pos;
    s32 targets[12];
    s32 count;
    s32 team;
    s32 handle;
    s32 saved;
    s32 owner;
    s32 i;

    team = vars->team;
    owner = vars->f2F0;
    raise_point(&pos, &moby->position);
    if (owner == guber_uid_none || force) {
        if (team != -2) {
            count = 0;
            saved = 0;
            if (vars->f348 != 0) {
                saved = vars->f348->collision;
                vars->f348->collision = 0;
            }
            handle = node_turret_find_target(moby, vars, &pos);
            if (handle != 0) {
                targets[0] = handle;
                count = 1;
            }
            if (vars->f348 != 0) {
                vars->f348->collision = saved;
            }
            if (handle != 0) {
                for (i = 0; i < count; i++) {
                    u32 id;
                    Player *obj;

                    handle = targets[i];
                    if (handle == 0) return guber_uid_none;
                    do { id = moby_guber_uid(handle); } while (0);
                    obj = (Player *)moby_get_guber(handle);
                    if (obj != 0) {
                        switch ((obj->id & guber_uid_type_mask) >> guber_uid_type_shift) {
                        case 0: {
                            s32 state;
                            u8 flag;

                            if (vars->f320 == 0 && obj->team != team && !(obj->health <= 0.0f) &&
                                (state = obj->state) != 0x39 && state != 0x68 && state != 0x6A && state != 0x76 &&
                                state != 0x7A && state != 0x7B && state != 0x7E && state != 0x7F && state != 0x94 &&
                                state != 0x99 && hero_vehicle_is_wrecked(obj) == 0) {
                                if (!(flag = (obj->view_camera != 0 && obj->view_camera->f27B != 0 && obj->state == 0x31))) {
                                    if (obj->state != 0x31) {
                                        if (id != guber_uid_none) return obj->id;
                                    }
                                }
                            }
                            break;
                        }
                        case 2: {
                            Turret *turret = (Turret *)vehicle_find_by_moby(handle);

                            if (turret->f2B0->f67 != 7 && turret->f2B0->f67 != 0xA) {
                                if (turret->driver == 0) {
                                    if (turret->gunner == 0) break;
                                } else if (turret->driver->team == team) {
                                    break;
                                }
                                if (turret->gunner == 0 || turret->gunner->team != team) return turret->uid;
                            }
                            break;
                        }
                        case 1:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                            break;
                        }
                    }
                }
            }
        }
    }
    return guber_uid_none;
}
