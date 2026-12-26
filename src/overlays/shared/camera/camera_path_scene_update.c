/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

struct Hero;

typedef struct {
    u8 pad00[0x3C];
    void (*set_state)(struct Hero *, s32, s32, s32, s32);
} HeroClass;

typedef struct {
    u8 pad00[0x34];
    u16 flags;
} HeroMoby;

typedef struct {
    u8 pad000[0x1A4];
    s32 held;
} HeroPad;

typedef struct Hero {
    u8 pad0000[0x14];
    HeroClass *class;
    u8 pad0018[0x39C - 0x18];
    s16 f39C;
    u8 pad039E[0x3D0 - 0x39E];
    s16 edge_guard_timer;
    u8 pad03D2[0x634 - 0x3D2];
    HeroMoby *moby;
    u8 pad0638[0x22F0 - 0x638];
    HeroMoby *weapon;
    u8 pad22F4[0x25CC - 0x22F4];
    s32 state;
    u8 pad25D0[0x2F00 - 0x25D0];
    HeroPad *pad;
} Hero;

typedef struct {
    f32 f0;
    u8 pad04[0x10];
    s16 mode;
    s16 timer;
} CameraPathRun;

typedef struct {
    u8 pad00[0x30];
    f32 angle;
} Lens;

typedef struct {
    u8 pad00[0x40];
    CameraPathRun run;
    Lens lens;
} CameraData;

typedef struct {
    vu0_q axes[3];
    vu0_q position;
    u8 pad40[0x30];
    CameraData *data;
    u8 pad74[0xA];
    s16 exit_transition;
    u8 pad80[4];
    s16 type;
    u8 pad86[0xE];
    s32 player;
} Camera;

typedef struct {
    u8 pad00[0x20];
    s32 path;
    s32 look_path;
    s32 look_moby;
    s32 frames;
    vu0_q look_offset;
    vu0_q look_point;
    u8 f50;
    s32 f54;
    s32 f58;
    u8 pad5C[3];
    u8 f5F;
    u8 f60;
    u8 f61;
    u8 f62;
    u8 f63;
    s32 f64;
    s32 f68;
    u8 pad6C[0x14];
    s32 f80;
    s32 move_start_frames;
    s32 stop_start_frames;
    s32 move_state;
    u8 f90;
    u8 f91;
    u8 pad92[2];
    s32 f94;
    s32 f98;
    u8 pad9C[0x14];
    u8 fB0;
    u8 fB1;
    u8 fB2;
    u8 fB3;
    u8 fB4;
    u8 fB5;
    u8 fB6;
    u8 fB7;
    s32 start_message_ids[4];
    s32 end_message_ids[4];
    u8 end_message_kinds[4];
    s32 next_scene;
    f32 acceleration;
    s32 fE4;
    s32 fE8;
    u8 fEC;
    u8 padED[0xF];
    f32 current_speed;
    f32 path_speed;
    u8 f104;
    u8 f105;
    u8 f106;
    u8 f107;
    s32 f108;
    u8 pad10C[0x40];
    s32 f14C[10];
} CameraPathScene;

typedef struct {
    u8 pad00[0x1C];
    CameraPathScene *shared;
} CameraType;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xE0];
} Moby;

typedef struct {
    vu0_q axes[4];
    u8 pad40[0x430];
} View;

typedef struct {
    u8 pad00[0xB0];
    f32 fB0;
} ViewSettings;

typedef struct {
    vu0_q pad00;
    vu0_q side;
    vu0_q pad20;
    vu0_q center;
    vu0_q pad40[3];
    vu0_q turn;
} Cuboid;

typedef struct {
    s32 count;
    s32 pad04[3];
    vu0_q points[1];
} Path;

typedef struct {
    u16 f0;
    u8 pad02[10];
} Bank;

typedef struct {
    u8 f0[3];
    u8 active;
    u8 pad04[12];
} CameraPathFlags;

extern CameraType *level_camera_records;
extern s32 D_0024AEF0[];
extern Hero *hero_pointers[];
extern s32 *hero_count_ptr;
extern f32 camera_blend_weights[2];
extern s32 D_00222A70;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 D_0021E81C;
extern Cuboid *level_cuboids;
extern Moby *moby_array;
extern View D_00230610[];
extern Path *level_splines[];
extern ViewSettings view_fog;
extern Bank message_records[];
extern u8 audio_group_fade_levels[];
extern CameraPathFlags D_003B6F60;

extern void camera_block_look(s32);
extern s32 ui_player_get_mode(s32);
extern s32 timer_tick_short(s16 *);
extern void camera_scene_set_run_mode(Camera *, s32);
extern s32 camera_scene_take_mode_flag(Camera *);
extern void camera_scene_start(s32);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void hero_hide_weapons(Hero *);
extern void hero_show_weapons(Hero *);
extern void fill_words(void *, s32, s32);
extern void message_reset(void);
extern s32 message_request(s16, s16, s16, s32, f32, f32, f32, f32);
extern f32 math_sin(f32);
extern f32 math_cos(f32);
extern void view_setup_projection(void);
extern void camera_start_blend(s32, f32);
extern void camera_path_move_and_aim(Camera *, s32, f32);

/* Keeps every hero out of the scene for another two frames. */
static __inline__ void hold_heroes(void) {
    s32 i;
    Hero *hero;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            hero->f39C = 2;
            hero->edge_guard_timer = 2;
        }
    }
}

/* Ends a scene when a hero that may skip it holds the button. */
static __inline__ void check_skip(CameraPathRun *run, const CameraPathScene *shared) {
    s32 i;
    Hero *hero;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0 && shared->fEC == 0 && (hero->pad->held & 0x800)) {
            run->mode = 4;
        }
    }
}

/* Darkens the picture of every player by one step. */
static __inline__ void fade_out(void) {
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        camera_blend_weights[i] += 0.05f;
    }
}

/* Brightens the picture of every player by one step. */
static __inline__ void fade_in(void) {
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        camera_blend_weights[i] -= 0.05f;
    }
}

/* The place of a player in a row beside a cuboid. */
static __inline__ vu0_q place_of(const Cuboid *cuboid, s32 i) {
    return vu0_add_xyz(vu0_scale_xyz(vu0_scale_xyz(cuboid->side, vu0_lit_x(2.0f)), vu0_float_x(i)), cuboid->center);
}

/* Puts the heroes in a row at the scene and stops them or takes them out of play. */
static __inline__ void seat_heroes(CameraPathScene *shared) {
    s32 i;
    Hero *hero;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            if (shared->fE4 != -1) {
                Cuboid *cuboid = &level_cuboids[shared->fE4];
                vu0_q place = place_of(cuboid, i);

                hero_teleport(hero, &place, &cuboid->turn, 0x71, 1, 1, 0, 1);
            }
            if (shared->fB6) {
                hero->class->set_state(hero, 0x71, 1, 0, 1);
                hero_hide_weapons(hero);
            } else {
                s32 keeps_state = shared->fB0;

                if (keeps_state) {
                    HeroClass *class;

                    shared->f14C[i] = hero->state;
                    class = hero->class;
                    /* FAKEMATCH: the class is stored where it was just read; the reload pass deletes this store. Until then it stands
                     * between the loads of the class and of its function, so that the class lives longer than the function and
                     * local-alloc gives the function $v0 and the class $v1, as on the disc. */
                    hero->class = class;
                    class->set_state(hero, 0x71, 1, 0, 1);
                }
            }
        }
    }
}

/* Puts the heroes in a row at their place behind the scene. */
static __inline__ void put_heroes(const CameraPathScene *shared) {
    s32 i;
    Hero *hero;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0 && shared->fE8 != -1) {
            Cuboid *cuboid = &level_cuboids[shared->fE8];
            vu0_q place = place_of(cuboid, i);

            hero_teleport(hero, &place, &cuboid->turn, 0x71, 1, 1, 0, 1);
        }
    }
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ vu0_q first_unit(vu0_q v) {
    vu0_q r;
    vu0_q *unit = &r;

    r = v;
    vu0_normalize(unit);
    return r;
}

static __inline__ void look(vu0_q *axes, vu0_q way, vu0_q up) {
    vu0_q front, top, side;

    front = first_unit(way);
    top = first_unit(up);
    side = unit_of(cross(top, front));
    axes[0] = front;
    axes[1] = side;
    axes[2] = cross(front, side);
}

/* Gives the heroes back to their players. */
static __inline__ void release_heroes(void) {
    s32 i;
    Hero *hero;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            hero_show_weapons(hero);
            hero->class->set_state(hero, 0, 1, 0, 1);
        }
    }
}

/* Hides the heroes and what they hold. */
static __inline__ void hide_heroes(void) {
    s32 i;
    Hero *hero;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            hero->moby->flags |= 1;
            if (hero->weapon != 0) {
                hero->weapon->flags |= 1;
            }
        }
    }
}

/* Ends the fade of every player. */
static __inline__ void clear_fades(void) {
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        camera_start_blend(i, 15.0f);
    }
}

/* Moves the camera of a scene on: its fades, its path or place, what it looks at and the states of the scene. */
void camera_path_scene_update(Camera *camera) {
    CameraData *data = camera->data;
    CameraPathRun *run = &data->run;
    CameraPathScene *shared = level_camera_records[camera->type].shared;
    Lens *lens = &data->lens;
    s32 timer;
    s32 i;

    if (camera->player != 0) {
        return;
    }
    camera_block_look(0);
    if (ui_player_get_mode(0) != 3) {
        D_0024AEF0[0] = 1;
    }
    timer = run->timer;
    if (run->mode != 1) {
        timer_tick_short(&run->timer);
    }
    hold_heroes();
    switch (run->mode) {
    case 1:
        fade_out();
        if (camera_blend_weights[0] >= 1.0f) {
            camera_blend_weights[0] = camera_blend_weights[0] > 1.0f ? 1.0f : camera_blend_weights[0];
            camera_scene_set_run_mode(camera, 2);
            break;
        }
        return;
    case 2:
        if (camera_scene_take_mode_flag(camera)) {
            seat_heroes(shared);
        }
        fill_words(audio_group_fade_levels, 0x400, 0x18);
        if (shared->start_message_ids[0] != -1) {
            message_reset();
        }
        for (i = 0; i < 4; i++) {
            if (shared->start_message_ids[i] != -1) {
                u32 bank = (shared->start_message_ids[i] & 0xFFFF0000) >> 16;

                if (message_records[bank].f0 == 0) {
                    message_request(shared->start_message_ids[i], bank, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                }
            }
        }
        D_00222A70 = shared->fB5;
        if (shared->f107 == 0) {
            shared->f107 = multiplayer_match_mode == 0 && coop_campaign_active == 1;
            D_0021E81C = 0;
        }
        fade_in();
        if (camera_blend_weights[0] <= 0.0f) {
            camera_blend_weights[0] = camera_blend_weights[0] < 0.0f ? 0.0f : camera_blend_weights[0];
            run->mode = 3;
        }
        break;
    case 3:
        if (timer != 0) {
            if (run->timer == 0 || (shared->fB3 && run->timer < 0x14)) {
                run->mode = 4;
            }
            check_skip(run, shared);
        }
        break;
    case 4:
        fade_out();
        if (camera_blend_weights[0] >= 1.0f) {
            camera_blend_weights[0] = camera_blend_weights[0] > 1.0f ? 1.0f : camera_blend_weights[0];
            run->mode = 5;
        }
        break;
    case 5:
        if (shared->f106 == 0) {
            f32 half;

            for (i = 0; i < 4; i++) {
                if (shared->end_message_ids[i] != -1) {
                    s32 kind = shared->end_message_kinds[i];

                    if (kind == 0 || (multiplayer_match_mode == 0 && ((coop_campaign_active == 0 && kind == 1) || (coop_campaign_active == 1 && kind == 2)))) {
                        u32 bank = shared->end_message_ids[i];

                        bank = (bank & 0xFFFF0000) >> 16;
                        if (message_records[bank].f0 == 0) {
                            message_request(shared->end_message_ids[i], bank, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                        }
                    }
                }
            }
            half = lens->angle * 0.5f;
            view_fog.fB0 = math_sin(half) / math_cos(half);
            view_setup_projection();
            shared->f106 = 1;
            camera->exit_transition = 4;
            put_heroes(shared);
            if (shared->fB6 || shared->fB0) {
                release_heroes();
            }
            D_003B6F60.active = 0;
            if (shared->next_scene != -1) {
                camera_scene_start(shared->next_scene);
            } else {
                if (shared->f107) {
                    D_0021E81C = shared->f107;
                }
                if (shared->fB3) {
                    if (shared->fB4) {
                        clear_fades();
                    }
                    D_00222A70 = 0;
                } else {
                    D_00222A70 = 0;
                }
            }
        }
        break;
    }
    if (shared->fB6 && (run->mode == 2 || run->mode == 3 || run->mode == 4)) {
        hide_heroes();
    }
    switch (shared->move_state) {
    case 0: {
        vu0_q target;
        vu0_q place = level_splines[shared->path]->points[0];

        camera->position = place;
        if (shared->look_moby != -1) {
            target = vu0_add_xyz(((Moby *)((s32)moby_array + (shared->look_moby << 8)))->position,
                                 vu0_turn(shared->look_offset, D_00230610[camera->player].axes));
            target = vu0_sub_xyz(target, place);
        } else if (shared->look_path != -1) {
            target = level_splines[shared->look_path]->points[0];
            target = vu0_sub_xyz(target, place);
        } else {
            target = shared->look_point;
            target = vu0_sub_xyz(target, place);
        }
        look(camera->axes, target, join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0)));
        shared->move_state = shared->f80 ? 1 : 2;
        break;
    }
    case 1:
        if (shared->frames - run->timer > shared->move_start_frames) {
            shared->move_state = 2;
        }
        break;
    case 2:
        if (shared->fB1 == 0) {
            shared->current_speed = shared->path_speed;
        } else {
            f32 speed = shared->current_speed + shared->acceleration / 3600.0f;

            shared->current_speed = speed > shared->path_speed ? shared->path_speed : speed;
        }
        camera_path_move_and_aim(camera, timer, shared->current_speed);
        if (shared->f80 && shared->frames - run->timer > shared->stop_start_frames) {
            shared->move_state = 3;
        }
        break;
    case 3:
        if (shared->fB1 == 0) {
            shared->current_speed = 0.0f;
        } else {
            f32 speed = shared->current_speed - shared->acceleration / 3600.0f;

            shared->current_speed = speed < 0.0f ? 0.0f : speed;
        }
        camera_path_move_and_aim(camera, timer, shared->current_speed);
        break;
    }
    switch (shared->f5F) {
    case 0:
        shared->f5F = shared->f50 ? 1 : 3;
        break;
    case 1:
        if (shared->frames - run->timer > shared->f54) {
            shared->f5F = 2;
        }
        break;
    case 2:
        if (shared->frames - run->timer > shared->f58) {
            shared->f5F = 3;
        }
        break;
    }
    switch (shared->f63) {
    case 0:
        shared->f63 = shared->f60 ? 1 : 5;
        break;
    case 1:
        if (shared->frames - run->timer > shared->f64) {
            shared->f63 = 2;
        }
        break;
    case 2:
        if (shared->frames - run->timer > shared->f64 + shared->f61) {
            shared->f63 = 3;
        }
        break;
    case 3:
        if (shared->frames - run->timer > shared->f68 - shared->f62) {
            shared->f63 = 4;
        }
        break;
    case 4:
        break;
    }
    switch (shared->f91) {
    case 0:
        shared->f91 = shared->f90 ? 1 : 3;
        break;
    case 1:
        if (shared->frames - run->timer > shared->f98) {
            shared->f91 = 2;
        }
        break;
    case 2:
        break;
    }
}
