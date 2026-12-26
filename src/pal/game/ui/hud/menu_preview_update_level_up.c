/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
} Player;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x13];
    u16 flags;
} Object;

typedef struct {
    vu0_q origin, matrix[3], direction;
} Saved;

typedef struct {
    s16 mode, duration;
    f32 step;
    s16 item, slot;
    u8 fC, fD;
    s16 fE;
    vu0_q position, rotation;
    u8 f30, active, f32, f33;
    s16 camera_frames, zoom_frames;
    f32 camera_fraction, zoom_fraction;
    u8 f40, pad41[0xF];
    Saved saved;
    u8 fA0, padA1[3];
    s32 saved_screen_offset;
    Object *objects[4];
    s32 args[4], saved_fade_level_0, saved_fade_level_1;
    f32 saved_scene_fade;
} MenuPreview;

typedef struct {
    vu0_q rows[3];
} Matrix;

typedef struct {
    vu0_q origin, direction, matrix[3];
} Camera;

typedef struct {
    u8 pad000[0x150];
    f32 f150, f154, f158;
} CameraState;

typedef struct {
    u8 pad000[0xB0];
    f32 fov_tangent;
    u8 padB4[0x25C - 0xB4];
    s32 fill_red, fill_green, fill_blue;
} ViewRenderParams;

extern MenuPreview menu_preview;
extern Camera camera_position;
extern ViewRenderParams D_L01_0023FF40;
extern s32 audio_group_fade_levels[];
extern s32 D_0021EE4C, D_0021EE50;
extern s32 D_0021F258;
extern u32 mission_voice_stream;
extern s32 D_00220A7C;
extern f32 D_002212D0;
extern s32 D_0022121C;
extern s32 D_00221320;
extern s32 D_L01_00222BA4;
extern s32 D_002215D0;
extern u8 menu_preview_static_active;
extern s32 hud_rolling_digit_frames[];
extern s32 hud_rolling_digit_steps[];
s32 level_up_voice_loading = 0;
s32 level_up_voice_wait_frames = 0;
s32 level_up_camera_move_frames = 20;
s32 D_00220904 = 25;
s32 D_00220908 = 40;
s32 D_0022090C = 160;
s32 level_up_score_phase = 0;
s32 D_00220960 = 0x4D2;
s32 D_00220964 = 0x11D7;
s32 level_up_score_frames = 0;

extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);
extern void view_setup_projection(void);
extern void texture_uploads_frame_begin(s32);
extern void dma_close_draw_section(void);
extern void callback_list_append_pal(void *, void (*)(void), void *);
extern s32 timer_tick_short(s16 *);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern void gfx_set_fill_color(s32, s32, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern s32 game_state_request(s32, s32, s32, s32, s32);
extern s32 voice_stream_get_state_pal(s32 *, s32, s32 *);
extern s32 voice_stream_start(s32 *, s32);
extern s32 voice_stream_stop(void *, u32, f32);
extern void lod_set_distances_for_zoom(s32);
extern void menu_preview_hide_mobys(Object *);
extern void menu_preview_draw_card(void);
extern void menu_preview_draw_screen_static(void);
extern void menu_preview_draw_level_up(void);
extern void menu_preview_draw_upgrade_icon(void);
extern void menu_preview_update_mobys(void);
extern void menu_preview_update_fade(void);
extern Player *local_hero_get_pal(s32);
extern f32 weapon_level_stat(s32, s32, s32, s32);
extern s32 weapon_get_display_damage(s32, s32);

/* Joins the two halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Whether a sound is in its fourth state. */
static __inline__ s32 loaded(s32 id) {
    s32 status;
    s32 done = 0;

    if (voice_stream_get_state_pal(&D_002215D0, id, &status)) {
        done = status == 4;
    }
    return done;
}

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ s32 frames_50(s32 n) {
    return (n * 5 + 2) / 6;
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Puts the camera back where it was. */
static __inline__ void restore(void) {
    set_vec(&camera_position.origin, &menu_preview.saved.origin);
    *(Matrix *)camera_position.matrix = *(Matrix *)menu_preview.saved.matrix;
    set_vec(&camera_position.direction, &menu_preview.saved.direction);
}

/* Turns the camera's angles back to zero. */
static __inline__ void face_forward(CameraState *camera) {
    D_002212D0 = camera->f150 = camera->f154 = camera->f158 = 0.0f;
}

/* Moves the camera between the player's eyes and the place it had before. */
static __inline__ vu0_q between(vu0_q to, vu0_q from, f32 angle) {
    return vector_lerp(to, from, (1.0f - math_cos(angle)) * 0.5f);
}

/* While the camera was moved, brings it one step nearer to where it belongs. */
static __inline__ void ease_camera(Player *player) {
    if (menu_preview.fA0) {
        vu0_q *place = &camera_position.origin;
        vu0_q eye = player->fF0;

        eye = vu0_add_z(eye, vu0_float_x(vec_z(eye) - vu0_lane_z(player->position)));
        *place = between(eye, menu_preview.saved.origin, menu_preview.duration * 3.14159274f / level_up_camera_move_frames);
    }
}

/* Runs the weapon level-up screen: loads it, shows the weapon, moves through its parts and puts the camera back. */
void menu_preview_update_level_up(Player *player) {
    s32 item;
    s32 slot;
    s32 next;

    texture_uploads_frame_begin(0);
    if (player == 0) {
        player = local_hero_get_pal(0);
    }
    item = menu_preview.item;
    slot = menu_preview.slot;
    next = slot + 1;
    D_00220960 = weapon_level_stat(item, slot, 0, 1) * 100.0f;
    D_00220964 = weapon_level_stat(item, next, 0, 1) * 100.0f;
    D_00220960 = weapon_get_display_damage(item, slot);
    D_00220964 = weapon_get_display_damage(item, next);
    if (menu_preview.objects[0] != 0 && menu_preview.objects[0]->state != 0xFE && menu_preview.objects[0]->state != 0xFD && menu_preview.mode > 0) {
        if (menu_preview.f32) {
            menu_preview.zoom_frames++;
        } else if (timer_tick_short(&menu_preview.zoom_frames)) {
            menu_preview.f32 = 1;
        }
        if (menu_preview.zoom_frames >= 17) {
            menu_preview.f32 = 0;
        }
        menu_preview.zoom_fraction = menu_preview.zoom_frames / 17.0f;
        if (timer_tick_short(&menu_preview.camera_frames) == 0) {
            menu_preview.camera_fraction = menu_preview.camera_frames / 110.0f;
            menu_preview_static_active = 0;
            callback_list_append_pal(&D_0022121C, menu_preview_draw_card, menu_preview.objects[0]);
        } else {
            menu_preview_static_active = 1;
            callback_list_append_pal(&D_0022121C, menu_preview_draw_screen_static, menu_preview.objects[0]);
        }
        callback_list_append_pal(&D_00221320, menu_preview_draw_level_up, 0);
        if (next < 10) {
            callback_list_append_pal(&D_0022121C, menu_preview_draw_upgrade_icon, 0);
        }
    }
    switch (menu_preview.mode) {
    case 0:
        if (timer_tick_short(&menu_preview.duration) && (level_up_voice_loading == 0 || loaded(mission_voice_stream) || level_up_voice_wait_frames++ >= 16)) {
            vu0_q x, y, z;

            if (loaded(mission_voice_stream) && level_up_voice_loading != 0) {
                voice_stream_start(&D_002215D0, mission_voice_stream);
                level_up_voice_loading = 0;
            }

            level_up_voice_wait_frames = 0;
            menu_preview.saved_screen_offset = D_00220A7C;
            menu_preview.mode = 1;
            D_00220A7C = 0;
            z = vu0_rotated_axis();
            camera_position.matrix[2] = z;
            y = vu0_rotate_lanes(z);
            camera_position.matrix[1] = y;
            x = vu0_rotate_lanes(y);
            camera_position.origin = vu0_set_xyz(camera_position.origin, join(vu0_pair_const_q(0x41C80000, 0x41C80000), vu0_pair_const_q(0x44610000, 0)));
            camera_position.matrix[0] = x;
            face_forward((CameraState *)((u8 *)&camera_position - 0x140));
            menu_preview.fE = 0;
            menu_preview.duration = frames_50(D_00220904);
            menu_preview.step = 1.0f / D_00220904;
            D_L01_0023FF40.fov_tangent = math_sin(0.55501467f) / math_cos(0.55501467f);
            view_setup_projection();
            {
                s32 i;

                for (i = 0; i < 4; i++) {
                    Object *object = menu_preview.objects[i];

                    if (object != 0 && object->state != 0xFE && object->state != 0xFD) {
                        object->flags &= ~0x41;
                    }
                }
            }
        } else {
            ease_camera(player);
            callback_list_append_pal(&D_L01_00222BA4, menu_preview_update_fade, 0);
        }
        break;
    case 1:
        menu_preview_update_mobys();
        if (timer_tick_short(&menu_preview.duration)) {
            menu_preview.mode = 2;
            menu_preview.duration = frames_50(D_00220908);
            menu_preview.step = 1.0f / D_00220908;
            menu_preview.f30 = 0;
            menu_preview.f40 = 0;
        } else {
            callback_list_append_pal(&D_L01_00222BA4, menu_preview_update_fade, 0);
        }
        break;
    case 2:
        menu_preview_update_mobys();
        if (timer_tick_short(&menu_preview.duration)) {
            menu_preview.duration = 2;
            menu_preview.step = 1.0f / 2;
            menu_preview.mode = 3;
        }
        break;
    case 3:
        menu_preview_update_mobys();
        if (timer_tick_short(&menu_preview.duration)) {
            menu_preview.duration = 10;
            menu_preview.step = 1.0f / 10;
            menu_preview.mode = 4;
        }
        break;
    case 4:
        menu_preview_update_mobys();
        if (timer_tick_short(&menu_preview.duration)) {
            menu_preview.duration = frames_50(D_0022090C);
            menu_preview.step = 1.0f / frames_50(D_0022090C);
            menu_preview.mode = 5;
        }
        break;
    case 5:
        menu_preview_update_mobys();
        if (timer_tick_short(&menu_preview.duration)) {
            menu_preview.duration = frames_50(level_up_camera_move_frames);
            menu_preview.step = 1.0f / frames_50(level_up_camera_move_frames);
            menu_preview.mode = 6;
        }
        break;
    case 6:
        menu_preview_update_mobys();
        if (timer_tick_short(&menu_preview.duration)) {
            menu_preview.duration = 0;
            menu_preview.step = 1.0f / frames_50(level_up_camera_move_frames);
            menu_preview.fE = 1;
            {
                s32 i;

                for (i = 0; i < 4; i++) {
                    if (menu_preview.objects[i] != 0 && menu_preview.objects[i]->state != 0xFE && menu_preview.objects[i]->state != 0xFD) {
                        menu_preview_hide_mobys(menu_preview.objects[i]);
                        menu_preview.objects[i] = 0;
                    }
                }
            }
            {
                s32 i;

                for (i = 3; i >= 0; i--) {
                    menu_preview.objects[i] = 0;
                }
            }
            voice_stream_stop(&D_002215D0, mission_voice_stream, 0.0f);
            restore();
            D_002212D0 = menu_preview.saved_scene_fade;
            audio_group_fade_levels[0] = menu_preview.saved_fade_level_0;
            audio_group_fade_levels[1] = menu_preview.saved_fade_level_1;
            D_00220A7C = menu_preview.saved_screen_offset;
            camera_set_fov(0, 0, 3, 1.11002934f, 0.005f, 0.2f, 0.0f);
            D_0021F258 = 0xE0;
            lod_set_distances_for_zoom(1);
            menu_preview.mode = 7;
        } else {
            callback_list_append_pal(&D_L01_00222BA4, menu_preview_update_fade, 0);
        }
        break;
    case 7:
        {
            s32 i;

            for (i = 0; i < 5; i++) {
                hud_rolling_digit_frames[i] = 0;
                hud_rolling_digit_steps[i] = 0;
            }
        }
        level_up_score_phase = 0;
        level_up_score_frames = 0;
        ease_camera(player);
        if (menu_preview.duration++ >= frames_50(level_up_camera_move_frames)) {
            restore();
            D_0021EE4C = D_0021EE50;
            game_state_request(0, 2, 0, 0, 0);
            gfx_set_fill_color(D_L01_0023FF40.fill_red, D_L01_0023FF40.fill_green, D_L01_0023FF40.fill_blue);
        } else {
            callback_list_append_pal(&D_L01_00222BA4, menu_preview_update_fade, 0);
        }
        break;
    }
    dma_close_draw_section();
}
