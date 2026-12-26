/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct { f32 x, y, z, length; } Point;
typedef struct { s32 count; s32 pad4[3]; Point points[1]; } Path;
typedef struct { vu0_q rows[3]; } Basis;
typedef struct { Basis basis; vu0_q position; } Pose;
typedef struct { Pose pose; u8 pad40[0x430]; } View;
typedef struct {
    Pose pose;
    u8 pad40[0x30];
    vu0_q angles;
} Place;
typedef struct Object {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x14];
    u16 flags;
    u8 pad36[0xCA];
} Object;
typedef struct { u8 pad0[0x1A4]; s32 pressed; } Pad;
struct Hero;
typedef struct {
    u8 pad0[0x3C];
    s32 (*setState)(struct Hero *, s32, s32, s32, s32);
} HeroClass;
typedef struct Hero {
    u8 pad0[0x14];
    HeroClass *class;
    u8 pad18[0x39C - 0x18];
    s16 f39C;
    u8 pad39E[0x3D0 - 0x39E];
    s16 edge_guard_timer;
    u8 pad3D2[0x634 - 0x3D2];
    Object *body;
    u8 pad638[0x22F0 - 0x638];
    Object *held;
    u8 pad22F4[0x25CC - 0x22F4];
    s32 state;
    u8 pad25D0[0x2F00 - 0x25D0];
    Pad *pad;
} Hero;
typedef struct Camera {
    Pose pose;
    u8 pad40[0x30];
    u8 *state;
    u8 pad74[0xA];
    s16 exit_transition;
    u8 pad80[4];
    s16 index;
    u8 pad86[0xE];
    s32 player;
} Camera;
typedef struct {
    s32 f0;
    Camera *camera;
    u8 pad8[0x18];
    s32 path;
    s32 lookPath;
    s32 target;
    s32 frames;
    vu0_q offset;
    vu0_q look;
    u8 f50;
    u8 pad51[3];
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
    s32 split;
    s32 splitStart;
    s32 splitEnd;
    s32 mode;
    u8 f90;
    u8 f91;
    u8 pad92[6];
    s32 f98;
    u8 pad9C[0x14];
    u8 fB0;
    u8 fB1;
    u8 fB2;
    u8 fB3;
    u8 fB4;
    u8 fB5;
    u8 fB6;
    u8 padB7;
    s32 startSounds[4];
    s32 endSounds[4];
    u8 endSoundKinds[4];
    s32 fDC;
    f32 fE0;
    s32 startPlace;
    s32 endPlace;
    u8 fEC;
    u8 padED[0xF];
    f32 pace;
    f32 speed;
    u8 started;
    u8 active;
    u8 f106;
    u8 f107;
    s32 f108;
    f32 keys[8];
    s32 keyPoints[8];
    s32 heroStates[10];
} Record;
typedef struct { s32 f0, f4; f32 length; f32 lookLength; s32 f10; s16 f14; s16 frames; } Motion;
typedef struct { u8 pad0[0x30]; f32 fov; } Lens;
typedef struct { u8 pad0[0x1C]; Record *record; } Slot;
typedef struct { u16 f0; u8 pad2[10]; } Bank;
typedef struct { u8 f0[3]; u8 active; u8 pad4[12]; } CameraPathFlags;
typedef struct { u8 pad0[0xB0]; f32 fB0; } Settings;

extern Slot *D_L01_00222A90;
extern View D_00230710[];
extern Settings view_render_params;
extern Path *level_splines[];
extern CameraPathFlags D_003B6FA0;
extern Hero *hero_pointers[];
extern Object *moby_array;
extern Place *level_cuboids;
extern s32 D_0024AFF0[];
extern s32 *hero_count_ptr;
extern f32 camera_blend_weights[2];
extern s32 D_00222B70;
extern s32 audio_group_fade_levels[];
extern Bank message_records[];
extern s32 D_0021EE4C;
extern s32 multiplayer_match_mode;
extern s32 D_0021EE58;

extern s32 timer_tick_short(s16 *);
extern void fill_words(void *, s32, s32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern void message_reset(void);
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern void view_setup_projection(void);
extern s32 ui_player_get_mode(s32);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void hero_hide_weapons(Hero *);
extern void hero_show_weapons(Hero *);
extern void camera_block_look(s32);
extern void camera_path_move_and_aim(Camera *, s32, f32);
extern void camera_scene_set_run_mode(Camera *, s32);
extern s32 camera_scene_take_mode_flag(Camera *);
extern void camera_scene_start(s32);
extern void camera_start_blend(s32, f32);

static __inline__ f32 at_least(f32 a, f32 b) { return a < b ? b : a; }
static __inline__ f32 at_most(f32 a, f32 b) { return a > b ? b : a; }

/* The tangent of an angle. */
static __inline__ f32 tangent(f32 angle) {
    return math_sin(angle) / math_cos(angle);
}

/* The cross product of a and b. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* Puts a hero at a place, two units beside the one before. */
static __inline__ void place_hero(Hero *hero, s32 place, s32 i) {
    if (place != -1) {
        Place *at = &level_cuboids[place];
        vu0_q side = at->pose.basis.rows[1];
        vu0_q position = vu0_add_xyz(vu0_scale_xyz(vu0_scale_lit(side, 2.0f), vu0_float_x((f32)i)), at->pose.position);

        hero_teleport(hero, &position, &at->angles, 0x71, 1, 1, 0, 1);
    }
}

/* The bank and the index of a sound number. */
#define SOUND_BANK(sound) ((u32)((sound) & 0xFFFF0000) >> 16)
#define SOUND_INDEX(sound) ((s16)(sound))

/* Stores v scaled to length 1. */
static __inline__ void set_unit(vu0_q *out, vu0_q v) {
    *out = v;
    vu0_normalize(out);
}

/* v scaled to length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r;

    set_unit(&r, v);
    return r;
}

/* The axes of a view along a direction. */
static __inline__ void look_along(Basis *basis, vu0_q direction, vu0_q up) {
    vu0_q forward = unit(direction);
    vu0_q side = unit(cross(unit(up), forward));

    basis->rows[0] = forward;
    basis->rows[1] = side;
    basis->rows[2] = cross(forward, side);
}

/* Runs the path flythrough camera: fades it in and out, puts the heroes at its places and moves it on. */
void camera_path_scene_update(Camera *camera) {
    Motion *motion = (Motion *)(camera->state + 0x40);
    Lens *lens = (Lens *)(camera->state + 0x58);
    Record *record = D_L01_00222A90[camera->index].record;
    s32 frames;

    if (camera->player != 0) {
        return;
    }
    camera_block_look(0);
    if (ui_player_get_mode(0) != 3) {
        D_0024AFF0[0] = 1;
    }
    frames = motion->frames;
    if (motion->f14 != 1) {
        timer_tick_short(&motion->frames);
    }
    {
        Hero *hero;
        s32 i;

        for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
            if (hero) {
                hero->f39C = 2;
                hero->edge_guard_timer = 2;
            }
        }
    }
    switch (motion->f14) {
    case 1:
        {
            s32 i;

            for (i = 0; i < *hero_count_ptr; i++) {
                camera_blend_weights[i] += 0.05f;
            }
        }
        if (camera_blend_weights[0] >= 1.0f) {
            camera_blend_weights[0] = at_most(camera_blend_weights[0], 1.0f);
            camera_scene_set_run_mode(camera, 2);
            break;
        }
        return;
    case 2:
        if (camera_scene_take_mode_flag(camera)) {
            {
                Hero *hero;
                s32 i;

                for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                    if (hero) {
                        place_hero(hero, record->startPlace, i);
                        if (record->fB6) {
                            hero->class->setState(hero, 0x71, 1, 0, 1);
                            hero_hide_weapons(hero);
                        } else if (record->fB0) {
                            record->heroStates[i] = hero->state;
                            hero->class->setState(hero, 0x71, 1, 0, 1);
                        }
                    }
                }
            }
        }
        fill_words(audio_group_fade_levels, 0x400, 0x18);
        if (record->startSounds[0] != -1) {
            message_reset();
        }
        {
            s32 i;
            s32 *sounds = record->startSounds;

            for (i = 0; i < 4; i++) {
                if (sounds[i] != -1) {
                    if (message_records[SOUND_BANK(sounds[i])].f0 == 0) {
                        message_request_pal(SOUND_INDEX(sounds[i]), SOUND_BANK(sounds[i]), 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    }
                }
            }
        }
        D_00222B70 = record->fB5;
        if (record->f107 == 0) {
            record->f107 = multiplayer_match_mode == 0 && D_0021EE58 == 1;
            D_0021EE4C = 0;
        }
        {
            s32 i;

            for (i = 0; i < *hero_count_ptr; i++) {
                camera_blend_weights[i] -= 0.05f;
            }
        }
        if (camera_blend_weights[0] <= 0.0f) {
            camera_blend_weights[0] = at_least(camera_blend_weights[0], 0.0f);
            motion->f14 = 3;
        }
        break;
    case 3:
        if (frames == 0) {
            break;
        }
        if (motion->frames == 0 || (record->fB3 && motion->frames < 0x11)) {
            motion->f14 = 4;
        }
        {
            Hero *hero;
            s32 i;

            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero && !record->fEC && (hero->pad->pressed & 0x800)) {
                    motion->f14 = 4;
                }
            }
        }
        break;
    case 4:
        {
            s32 i;

            for (i = 0; i < *hero_count_ptr; i++) {
                camera_blend_weights[i] += 0.05f;
            }
        }
        if (camera_blend_weights[0] >= 1.0f) {
            camera_blend_weights[0] = at_most(camera_blend_weights[0], 1.0f);
            motion->f14 = 5;
        }
        break;
    case 5:
        if (record->f106 == 0) {
            {
                s32 i;
                s32 *sounds = record->endSounds;

                for (i = 0; i < 4; i++) {
                    if (sounds[i] != -1) {
                        if (record->endSoundKinds[i] == 0
                            || (multiplayer_match_mode == 0 && ((D_0021EE58 == 0 && record->endSoundKinds[i] == 1) || (D_0021EE58 == 1 && record->endSoundKinds[i] == 2)))) {
                            u32 bank = sounds[i];

                            bank = SOUND_BANK(bank);
                            if (message_records[bank].f0 == 0) {
                                message_request_pal(SOUND_INDEX(sounds[i]), bank, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                            }
                        }
                    }
                }
            }
            view_render_params.fB0 = tangent(lens->fov * 0.5f);
            view_setup_projection();
            record->f106 = 1;
            camera->exit_transition = 4;
            {
                Hero *hero;
                s32 i;

                for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                    if (hero) {
                        place_hero(hero, record->endPlace, i);
                    }
                }
            }
            if (record->fB0 || record->fB6) {
                {
                    Hero *hero;
                    s32 i;

                    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                        if (hero) {
                            hero_show_weapons(hero);
                            hero->class->setState(hero, 0, 1, 0, 1);
                        }
                    }
                }
            }
            D_003B6FA0.active = 0;
            if (record->fDC != -1) {
                camera_scene_start(record->fDC);
            } else {
                if (record->f107) {
                    D_0021EE4C = record->f107;
                }
                if (record->fB3 && record->fB4) {
                    {
                        s32 i;

                        for (i = 0; i < *hero_count_ptr; i++) {
                            camera_start_blend(i, 12.0f);
                        }
                    }
                }
                D_00222B70 = 0;
            }
        }
        break;
    }
    if (record->fB6 && (motion->f14 >= 2 && motion->f14 <= 4)) {
        {
            Hero *hero;
            s32 i;

            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero) {
                    hero->body->flags |= 1;
                    if (hero->held) {
                        hero->held->flags |= 1;
                    }
                }
            }
        }
    }
    switch (record->mode) {
    case 0: {
        vu0_q direction;
        vu0_q from = *(vu0_q *)&level_splines[record->path]->points[0];

        camera->pose.position = from;
        if (record->target != -1) {
            Object *target = &moby_array[record->target];

            direction = vu0_sub_xyz(vu0_add_xyz(target->position, vu0_turn(record->offset, D_00230710[camera->player].pose.basis.rows)), from);
        } else if (record->lookPath != -1) {
            direction = vu0_sub_xyz(*(vu0_q *)&level_splines[record->lookPath]->points[0], from);
        } else {
            direction = vu0_sub_xyz(record->look, from);
        }
        look_along(&camera->pose.basis, direction, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0)));
        record->mode = record->split ? 1 : 2;
        break;
    }
    case 1:
        if (record->frames - motion->frames > record->splitStart) {
            record->mode = 2;
        }
        break;
    case 2:
        if (!record->fB1) {
            record->pace = record->speed;
        } else {
            record->pace = at_most(record->pace + record->fE0 * 0.00040000002f, record->speed);
        }
        camera_path_move_and_aim(camera, frames, record->pace);
        if (record->split && record->frames - motion->frames > record->splitEnd) {
            record->mode = 3;
        }
        break;
    case 3:
        if (!record->fB1) {
            record->pace = 0.0f;
        } else {
            record->pace = at_least(record->pace - record->fE0 * 0.00040000002f, 0.0f);
        }
        camera_path_move_and_aim(camera, frames, record->pace);
        break;
    }
    switch (record->f5F) {
    case 0:
        record->f5F = record->f50 ? 1 : 3;
        break;
    case 1:
        if (record->frames - motion->frames > record->f54) {
            record->f5F = 2;
        }
        break;
    case 2:
        if (record->frames - motion->frames > record->f58) {
            record->f5F = 3;
        }
        break;
    }
    switch (record->f63) {
    case 0:
        record->f63 = record->f60 ? 1 : 5;
        break;
    case 1:
        if (record->frames - motion->frames > record->f64) {
            record->f63 = 2;
        }
        break;
    case 2:
        if (record->frames - motion->frames > record->f64 + record->f61) {
            record->f63 = 3;
        }
        break;
    case 3:
        if (record->frames - motion->frames > record->f68 - record->f62) {
            record->f63 = 4;
        }
        break;
    case 4:
        break;
    }
    switch (record->f91) {
    case 0:
        record->f91 = record->f90 ? 1 : 3;
        break;
    case 1:
        if (record->frames - motion->frames > record->f98) {
            record->f91 = 2;
        }
        break;
    case 2:
        break;
    }
}
