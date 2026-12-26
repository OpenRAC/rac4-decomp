/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

/* Where a camera stands and how it is turned. */
typedef struct {
    vu0_q position;
    f32 angle[4];
} View;

/* What a screen of the pause menu keeps while it is open. */
typedef struct {
    View f0;
    View f20;
    s32 mode;
    s32 f44;
    u8 pad48[0x54 - 0x48];
    s32 f54;
    s32 step;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    f32 f6C;
    f32 f70;
    u8 pad74[0x7C - 0x74];
    s16 f7C;
    s16 f7E;
    s32 f80;
    s16 answer;
    u8 pad86[0x8C - 0x86];
    s32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
} Screen;

typedef struct {
    vu0_q position;
    vu0_q angle;
    vu0_q m[3];
} Camera;

typedef struct {
    u8 pad000[0x100];
    f32 f100[0x12];
    f32 f148;
    f32 f14C;
    u8 pad150[0x1A4 - 0x150];
    s32 f1A4;
    u8 pad1A8[0x1C0 - 0x1A8];
    s32 f1C0;
    s32 f1C4;
} Pad;

typedef struct {
    u8 pad000[8];
    s32 f8;
    u8 pad00C[4];
    s32 f10;
    u8 pad014[0x1C4 - 0x14];
    s32 f1C4;
    u8 pad1C8[4];
    s32 f1CC;
} Save;

typedef struct Moby {
    u8 pad00[0xA8];
    void (*update_function)(struct Moby *);
    u8 padAC[0xBC - 0xAC];
    s16 class_id;
    u8 padBE[0x100 - 0xBE];
} Moby;

extern s32 D_00171BAC[];
extern u8 language_setting[];
extern Save memcard_state_pal;
extern u8 D_L00_0021DDB4;
extern s32 *hero_count_ptr;
extern Pad *first_player_pad;
extern s32 current_level;
extern s32 progressive_scan;
extern s32 frontend_return_screen_l00;
extern f32 D_0021EDE4[];
extern s32 D_0021EE38;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern u8 D_0021EE98;
extern u8 D_0021EE99;
extern u8 D_0021FC3D;
extern f32 overlay_camera_focus[2];
extern s32 occlusion_fallback_mode;
extern s32 occlusion_mode_full;
extern u8 D_002214E0__pal;
extern Moby *moby_array;
extern Moby *moby_list_start;
extern u8 overlay_prompt_cancelled;
extern Camera camera_position;
extern vu0_q camera_view_axes[];
extern Screen overlay_state;
extern f32 D_003D0738[];

extern void camera_update_all(void);
extern void screen_fade_to_black(s32, s32);
extern void video_mode_apply(void);
extern void overlay_camera_turn_to_focus(f32 *, s32);
extern void overlay_camera_roll(f32 *);
extern void overlay_camera_move(vu0_q *);
extern void overlay_clear_result(void);
extern void overlay_default_callback(s32);
extern void overlay_voice_done(void);
extern void message_update(void);
extern const char *text_get(s32);
extern void memcard_screen_set_state(s32);
extern s32 memcard_screen_get_state_pal(void);
extern void memcard_request_clear(s32);
extern s32 memcard_request_pending(s32);
extern void memcard_screen_set_reply(s32);
extern void savegame_load_default(void);
extern void math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern void matrix_get_euler_angles_pal(vu0_q *, f32 *);
extern void func_0047FE90(s32);
extern void game_state_request(s32, s32, s32, s32, s32);
extern s32 game_state_request_previous(s32, s32);
extern s32 func_00496F60(void);
extern void gui_sources_update(void);
extern void gui_update(s32);
extern void ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern s32 ui_message_box_is_buttonless(s32);
extern s32 sound_update(void);
extern void sound_play_by_index(s32, s32, s32);
extern void game_request_level_one(void);
extern vu0_q vector_limit_length(vu0_q, f32);
extern vu0_q quat_nlerp_shortest(vu0_q, vu0_q, f32);
extern s32 func_00506B70__pal(s32);
extern void func_0053DCA8(s32);

s32 D_0021EDB4 = 125;
f32 D_0021EDB8 = 40.0f;

/* The length of a vector in the x lane. */
static __inline__ vu0_q length_q(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved);
}

/* The same root, held in the register of the sum. */
static __inline__ vu0_q root_q(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones(), sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(v, v), ones, acc);
    return vu0_sqrt_into(sum, saved, sum);
}

/* Says whether a vector is shorter than a limit. */
static __inline__ u8 is_shorter(vu0_q v, f32 limit) {
    if (!(vu0_read_x(length_q(v)) < limit - 0.01f)) {
        return 0;
    }
    return 1;
}

/* Says whether y and z of a vector are zero. */
static __inline__ s32 is_flat(vu0_q v) {
    return vec_y(v) == 0.0f && vec_z(v) == 0.0f;
}

/* A vector with another length. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

/* The place in the same direction from the centre, at a distance from it. */
static __inline__ vu0_q at_distance(vu0_q place, f32 distance) {
    const vu0_q *centre = (vu0_q *)overlay_camera_focus;

    return vu0_add_xyz(resize(vu0_sub_xyz(place, *centre), distance), *centre);
}

/* Copies a vector. */
static __inline__ void copy(vu0_q *out, const vu0_q *in) {
    *out = *in;
}

/* Gives a vector another length. */
static __inline__ void set_length(vu0_q *v, f32 length) {
    *v = vector_limit_length(*v, length);
}

#define call_c60(angle, vf15, acc) \
    __extension__({ \
        vu0_q lanes_; \
        __asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15"); \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(lanes_), "+l"(acc) : "h"(vf15) : "vf15"); \
        lanes_; \
    })

/* The quaternion of a turn about the three axes. */
#define QUAT_OF(angle, sc, vf15, acc) \
    __extension__({ \
        f32 sx, cx, sy, cy, sz, cz; \
        f32 cxsz, sxcz, cxcz, sxsz, x, y, z, w; \
        f32 x_angle = (angle)[0], y_angle = (angle)[1], z_angle = (angle)[2]; \
        vu0_q a_ = call_c60(x_angle * 0.5f, vf15, acc); \
        vu0_q b_ = call_c60(y_angle * 0.5f, vf15, acc); \
        vu0_q c_ = call_c60(z_angle * 0.5f, vf15, acc); \
        vu0_lanes_xy(a_, sc); \
        sx = sc[0]; \
        cx = sc[1]; \
        vu0_lanes_xy(b_, sc); \
        sy = sc[0]; \
        cy = sc[1]; \
        vu0_lanes_xy(c_, sc); \
        sz = sc[0]; \
        cz = sc[1]; \
        sxcz = sx * cz; \
        cxcz = cx * cz; \
        cxsz = cx * sz; \
        sxsz = sx * sz; \
        x = cy * sxcz - sy * cxsz; \
        y = cy * sxsz + sy * cxcz; \
        z = cy * cxsz - sy * sxcz; \
        w = -(cy * cxcz + sy * sxsz); \
        vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w)); \
    })

/* Sets the camera part of the way between two views. */
static __inline__ vu0_q turn_between(const f32 *first, const f32 *second, f32 rate, const vu0_q *from, const vu0_q *to, vu0_q *place) {
    f32 sc[2];
    s32 vf15, acc;
    vu0_q a, b;

    *place = vu0_lerp_acc(*from, *to, vu0_float_x(rate), acc);
    a = QUAT_OF(first, sc, vf15, acc);
    b = QUAT_OF(second, sc, vf15, acc);
    return quat_nlerp_shortest(a, b, rate);
}

/* Stores the axes of a turn. */
static __inline__ void store_turn(vu0_q *m, vu0_q turn) {
    s32 acc;

    vu0_quat_rows_held(m, turn, acc);
}

/* Runs the open screen of the pause menu for a frame. */
void overlay_update(void) {
    s32 i;

    sound_update();
    occlusion_fallback_mode = overlay_state.f94;
    if (overlay_state.f44 != 0) {
        overlay_state.f44--;
    }
    if (overlay_state.f7C != 0) {
        overlay_state.f7C--;
    }
    switch (overlay_state.mode) {
    case 2:
        if (memcard_state_pal.f1C4 != 15 && memcard_state_pal.f1C4 != 16 && memcard_state_pal.f1CC != 15 && ui_message_box_is_buttonless(4)) {
            f32 time = D_003D0738[language_setting[0]];

            ui_message_box_open(4, text_get(0x3464), overlay_default_callback, 2, 0, 0, 1, time);
        }
        func_00506B70__pal(4);
        gui_sources_update();
        gui_update(4);
        break;
    case 4:
        if (++overlay_state.f5C > 25 && overlay_state.f60 != 0) {
            overlay_state.f60--;
        }
        if (overlay_state.f60 == 0) {
            if (first_player_pad->f1A4 & 0x40) {
                D_00171BAC[0] = 0;
                game_request_level_one();
            }
        }
        break;
    case 3:
        switch (overlay_state.step) {
        case 0:
            if (overlay_state.f44 == 0) {
                overlay_state.step = 1;
            }
            break;
        case 1:
            if (first_player_pad->f1A4 & 0x10) {
                game_state_request_previous(0, 0);
            } else if (first_player_pad->f1A4 & 0x40) {
                screen_fade_to_black(4, 0);
                overlay_state.step = 2;
                overlay_state.f5C = 500;
                overlay_prompt_cancelled = 0;
            }
            break;
        case 2:
            if (overlay_state.f5C == 0 || --overlay_state.f5C == 0) {
                overlay_prompt_cancelled = 1;
                overlay_state.step = 3;
            } else if (first_player_pad->f1A4 & 0x10) {
                screen_fade_to_black(4, 0);
                overlay_prompt_cancelled = 1;
                game_state_request_previous(0, 0);
            } else if (first_player_pad->f1A4 & 0x40) {
                overlay_prompt_cancelled = 0;
                game_state_request_previous(0, 0);
            }
            break;
        case 3:
            if (first_player_pad->f1A4 & 0x40) {
                game_state_request_previous(0, 0);
            }
            break;
        default:
            game_state_request_previous(0, 0);
            break;
        }
        break;
    case 1:
        if (++overlay_state.f5C > 25 && overlay_state.f60 != 0) {
            overlay_state.f60--;
        }
        switch (memcard_screen_get_state_pal()) {
        case 3:
            if (overlay_state.f60 == 0 && (first_player_pad->f1A4 & 0x40)) {
                overlay_state.answer = 2;
                game_state_request_previous(0, 0);
            }
            break;
        case 8:
            if (overlay_state.f60 == 0 && (first_player_pad->f1A4 & 0x20)) {
                memcard_screen_set_reply(1);
                overlay_state.answer = 2;
            } else if (overlay_state.f44 == 0 && (first_player_pad->f1A4 & 0x10)) {
                if (D_0021EE99) {
                    overlay_state.answer = 2;
                    game_request_level_one();
                } else {
                    memcard_screen_set_reply(2);
                    if (!func_00496F60()) {
                        memcard_request_clear(1);
                    }
                    memcard_request_clear(3);
                    overlay_state.answer = 1;
                    if (D_0021EE98 == 0) {
                        if (is_online_game == 1) {
                            game_state_request_previous(6, 0);
                        } else {
                            game_state_request_previous(0, 0);
                        }
                    }
                }
            }
            break;
        case 15:
            if (overlay_state.f60 == 0 && (first_player_pad->f1A4 & 0x20)) {
                memcard_screen_set_reply(1);
                overlay_state.answer = 2;
            } else if (overlay_state.f44 == 0 && (first_player_pad->f1A4 & 0x10)) {
                if (D_0021EE99) {
                    overlay_state.answer = 2;
                    game_request_level_one();
                } else {
                    memcard_screen_set_reply(2);
                    memcard_request_clear(0);
                    overlay_state.answer = 1;
                    if (D_0021EE98 == 0) {
                        game_state_request_previous(0, 0);
                    }
                }
            }
            break;
        case 31:
            if (first_player_pad->f1A4 & 0x20) {
                memcard_screen_set_reply(1);
            } else if (first_player_pad->f1A4 & 0x10) {
                memcard_screen_set_reply(2);
                memcard_request_clear(0);
            }
            break;
        case 22:
            if (overlay_state.f60 == 0 && (first_player_pad->f1A4 & 0x40)) {
                memcard_request_clear(0);
                memcard_screen_set_reply(3);
                overlay_state.answer = 2;
                if (D_0021EE98) {
                    game_state_request_previous(0, 0);
                } else {
                    game_state_request_previous(0, 0);
                }
            }
            break;
        case 19:
        case 20:
        case 24:
            if (overlay_state.f68 > 0) {
                if (--overlay_state.f68 <= 0) {
                    if (memcard_state_pal.f8 == 2) {
                        if (memcard_state_pal.f10 == 0 || (memcard_state_pal.f10 == -1 && (memcard_state_pal.f10 = 0) == 0)) {
                            memcard_screen_set_state(11);
                            game_state_request_previous(0, 0);
                        } else if (memcard_state_pal.f10 == -2) {
                            memcard_screen_set_state(7);
                            game_state_request_previous(0, 0);
                        } else {
                            memcard_screen_set_state(14);
                            game_state_request_previous(0, 0);
                        }
                    } else {
                        overlay_state.answer = 2;
                        game_request_level_one();
                    }
                }
            } else if (overlay_state.f60 == 0 && (first_player_pad->f1A4 & 0x40)) {
                if (D_0021EE99) {
                    overlay_state.f68 = 12;
                } else {
                    memcard_request_clear(0);
                    memcard_screen_set_reply(3);
                    overlay_state.answer = 2;
                    game_state_request_previous(0, 0);
                }
            }
            break;
        case 1:
        case 18:
            if (!memcard_request_pending(1) && !memcard_request_pending(3)) {
                game_state_request_previous(0, 0);
            }
            break;
        case 14:
            if (is_online_game == 1) {
                if (!D_0021FC3D) {
                    game_state_request_previous(0, 0);
                }
            } else if (!D_002214E0__pal) {
                break;
            }
        case 4:
        case 5:
        case 7:
            if (overlay_state.f60 == 0) {
                s32 buttons = first_player_pad->f1A4;

                if (is_online_game == 0 ? buttons & 0x10 : buttons & 0x40) {
                    memcard_request_clear(0);
                    overlay_state.answer = 1;
                    game_state_request_previous(0, 0);
                }
            }
            break;
        case 21:
            if (D_0021EE98 && !D_002214E0__pal) {
                if (overlay_state.f60 == 0) {
                    if (first_player_pad->f1A4 & 0x40) {
                        savegame_load_default();
                        memcard_request_clear(0);
                        overlay_state.answer = 2;
                        game_request_level_one();
                    } else if (is_online_game == 0 && (first_player_pad->f1A4 & 0x10)) {
                        memcard_request_clear(0);
                        overlay_state.answer = 1;
                        game_state_request_previous(0, 0);
                    }
                }
            } else if (D_0021EE99) {
                if (overlay_state.f60 == 0 && (first_player_pad->f1A4 & 0x40)) {
                    overlay_state.answer = 2;
                    game_request_level_one();
                }
            } else if (overlay_state.f60 == 0) {
                s32 buttons = first_player_pad->f1A4;

                if (is_online_game == 0 ? buttons & 0x10 : buttons & 0x40) {
                    if (is_online_game == 1) {
                        memcard_request_clear(0);
                        overlay_state.answer = 2;
                        game_state_request_previous(0, 0);
                    } else {
                        memcard_request_clear(0);
                        overlay_state.answer = 1;
                        game_state_request_previous(0, 0);
                    }
                }
            }
            break;
        case 26:
        case 27:
            if (overlay_state.f60 == 0) {
                if (first_player_pad->f1A4 & 0x40) {
                    savegame_load_default();
                    memcard_request_clear(0);
                    memcard_screen_set_reply(3);
                    overlay_state.answer = 2;
                    game_request_level_one();
                } else if (first_player_pad->f1A4 & 0x10) {
                    memcard_screen_set_reply(3);
                    overlay_state.answer = 1;
                    game_state_request_previous(0, 0);
                }
            }
            break;
        case 6:
            if (D_0021EE98) {
                if (!D_002214E0__pal) {
                    if (overlay_state.f60 == 0 && (first_player_pad->f1A4 & 0x40)) {
                        savegame_load_default();
                        overlay_state.answer = 2;
                        memcard_request_clear(0);
                        game_request_level_one();
                    }
                    if (overlay_state.f60 == 0 && (first_player_pad->f1A4 & 0x10)) {
                        memcard_request_clear(0);
                        overlay_state.answer = 1;
                        game_state_request_previous(0, 0);
                    }
                } else if (overlay_state.f60 == 0) {
                    s32 buttons = first_player_pad->f1A4;

                    if (is_online_game == 1 ? buttons & 0x10 : buttons & 0x40) {
                        memcard_request_clear(0);
                        overlay_state.answer = 1;
                        game_state_request_previous(0, 0);
                    }
                }
            } else if (D_0021EE99) {
                if (overlay_state.f60 == 0 && (first_player_pad->f1A4 & 0x20)) {
                    overlay_state.answer = 2;
                    game_request_level_one();
                }
            } else {
                if (overlay_state.f60 == 0) {
                    s32 buttons = first_player_pad->f1A4;

                    if (is_online_game == 0 ? buttons & 0x10 : buttons & 0x20) {
                        memcard_request_clear(0);
                        overlay_state.answer = 1;
                        game_state_request_previous(0, 0);
                        break;
                    }
                }
                if (is_online_game == 1 && overlay_state.f60 == 0 && (first_player_pad->f1A4 & 0x10)) {
                    memcard_request_clear(0);
                    overlay_state.answer = 1;
                    game_state_request_previous(0, 0);
                    frontend_return_screen_l00 = 7;
                }
            }
            break;
        case 11:
            if (!memcard_request_pending(1) && !memcard_request_pending(3)) {
                game_state_request_previous(0, 0);
            }
            break;
        }
        break;
    case 6:
        switch (overlay_state.step) {
        case 0:
            overlay_state.f0 = *(View *)&camera_position;
            overlay_state.step = 1;
            if (current_level == 11) {
                if (vu0_lane_x(*(vu0_q *)overlay_camera_focus) == 200.0f) {
                    D_0021EDB4 = 175;
                } else {
                    D_0021EDB4 = 125;
                }
            }
            break;
        case 1: {
            const vu0_q *middle;
            vu0_q away, centre;
            f32 distance;

            if (current_level != 11) {
                occlusion_fallback_mode = 3;
            }
            middle = (vu0_q *)overlay_camera_focus;
            centre = *middle;
            away = vu0_sub_xyz(camera_position.position, centre);
            vu0_store_x(&distance, root_q(away));
            math_approach_accel(&distance, &overlay_state.f6C, D_0021EDB4, 0.060000002f, 0.060000002f, 6.0000005f);
            middle = (vu0_q *)overlay_camera_focus;
            camera_position.position = vu0_add_xyz(vu0_resize_own(away, distance), *middle);
            overlay_camera_turn_to_focus(&overlay_state.f70, 0);
            if (D_0021EDB4 <= distance) {
                overlay_state.step = 2;
            }
            break;
        }
        case 2:
            if (current_level != 11) {
                occlusion_fallback_mode = 3;
            }
            if (first_player_pad->f148 != 0.0f || first_player_pad->f14C != 0.0f) {
                f32 side = first_player_pad->f148;
                vu0_q move;

                move = vu0_join(vu0_pair_mixed(0, side), vu0_load_pair(first_player_pad->f14C, D_0021EDE4[0]));
                move = vu0_turn(move, camera_view_axes);
                set_length(&move, 1.0f);
                move = vu0_scale_xyz(move, vu0_float_x(-D_0021EDB4 * (D_0021EDB8 * 0.017453292f * 0.020000001f)));
                overlay_camera_move(&move);
            }
            overlay_camera_turn_to_focus(&overlay_state.f70, 1);
            overlay_camera_roll(first_player_pad->f100);
            break;
        case 3: {
            vu0_q m[4];
            u8 flat;
            const vu0_q *axes;
            vu0_q move;
            f32 step;

            if (current_level != 11) {
                occlusion_fallback_mode = 3;
            }
            step = D_0021EDB4 * (D_0021EDB8 * 0.017453292f * 0.020000001f);
            move = vu0_sub_xyz(at_distance(overlay_state.f0.position, D_0021EDB4), camera_position.position);
            axes = camera_position.m;
            m[0] = axes[0];
            m[1] = axes[1];
            m[2] = axes[2];
            m[3] = vu0_axis_w();
            vu0_transpose(m, m);
            move = vu0_turn(move, m);
            move = vu0_set_x(move, vu0_const_x(0));
            flat = is_flat(move);
            if (flat) {
                move = vu0_set_y(move, vu0_const_x(0x3F800000));
            }
            {
                vu0_q unit = vector_limit_length(move, step);

                move = unit;
                move = vu0_turn(move, camera_view_axes);
            }
            overlay_camera_move(&move);
            overlay_camera_turn_to_focus(&overlay_state.f70, 1);
            if (is_shorter(move, step)) {
                occlusion_mode_full = 2;
                copy(&overlay_state.f20.position, &camera_position.position);
                matrix_get_euler_angles_pal(camera_position.m, overlay_state.f20.angle);
                overlay_state.step = 4;
            }
            break;
        }
        case 4:
            if (current_level != 11) {
                occlusion_fallback_mode = 3;
            }
            math_approach_accel(&overlay_state.f6C, &overlay_state.f70, 1.0f, 0.00080000004f, 0.00080000004f, 0.030000001f);
            {
                vu0_q turn;

                turn = turn_between(overlay_state.f20.angle, overlay_state.f0.angle, overlay_state.f6C, &overlay_state.f20.position, &overlay_state.f0.position, &camera_position.position);
                store_turn(camera_position.m, turn);
            }
            if (overlay_state.f6C >= 1.0f) {
                game_state_request_previous(0, 0);
            }
            break;
        }
        overlay_state.f7E = 1;
        if ((first_player_pad->f1A4 & 0x500) && overlay_state.step == 2) {
            overlay_state.step = 3;
            overlay_state.f6C = 0.0f;
            overlay_state.f70 = 0.0f;
        }
        if (current_level == 22 || current_level == 23) {
            Moby *moby;

            for (moby = moby_array; moby < moby_list_start; moby++) {
                if (moby->class_id == 0xD3D && moby->update_function != NULL) {
                    moby->update_function(moby);
                }
            }
        }
        break;
    case 7:
        switch (overlay_state.step) {
        case 0:
        case 1:
            overlay_state.step++;
            break;
        case 2:
            game_state_request(3, 2, overlay_state.f54, 0, 0);
            func_0047FE90(3);
            overlay_state.step++;
            break;
        case 3:
            break;
        }
        break;
    case 8:
        switch (overlay_state.step) {
        case 0:
            overlay_clear_result();
            overlay_state.step++;
            break;
        case 1:
            if (first_player_pad->f1C4 & overlay_state.f8C) {
                overlay_state.answer = 2;
                game_state_request_previous(0, 0);
            } else if (first_player_pad->f1C4 & overlay_state.f90) {
                overlay_state.answer = 1;
                game_state_request_previous(0, 0);
            }
            break;
        }
        break;
    case 9:
        switch (overlay_state.step) {
        case 0:
            overlay_clear_result();
            overlay_state.step++;
            break;
        case 1:
            if (first_player_pad->f1C4 & overlay_state.f8C) {
                overlay_state.answer = 2;
                sound_play_by_index(0x12, 0, 0);
                game_state_request_previous(0, 0);
            }
            break;
        }
        break;
    case 10:
        switch (overlay_state.step) {
        case 0:
            overlay_clear_result();
            overlay_state.step++;
            if (progressive_scan != 0) {
                progressive_scan = progressive_scan == 0;
                video_mode_apply();
                game_state_request_previous(overlay_state.f54, 0);
            }
            break;
        case 1:
            if (first_player_pad->f1C4 & 0x40) {
                overlay_state.answer = 2;
                overlay_state.step++;
            } else if (first_player_pad->f1C0 & 0x10) {
                overlay_state.answer = 1;
                game_state_request_previous(overlay_state.f54, 0);
            }
            break;
        case 2:
            overlay_state.f5C = 750;
            overlay_state.f60 = 0;
            overlay_state.step++;
            overlay_state.answer = 0;
            progressive_scan = progressive_scan == 0;
            video_mode_apply();
            break;
        case 3:
            if (first_player_pad->f1C4 & 0x20) {
                overlay_state.answer = 2;
            } else if (first_player_pad->f1C4 & 0x10) {
                overlay_state.answer = 1;
            }
            if (--overlay_state.f5C <= 0 || overlay_state.answer != 0) {
                overlay_state.step++;
            }
            break;
        case 4:
            switch (overlay_state.answer) {
            case 0:
            case 1:
                progressive_scan = progressive_scan == 0;
                video_mode_apply();
                break;
            case 2:
                break;
            }
            overlay_state.step++;
            break;
        case 5:
            game_state_request_previous(overlay_state.f54, 0);
            break;
        }
        break;
    case 13:
        overlay_state.f7E = 1;
        message_update();
        for (i = 0; i < *hero_count_ptr; i++) {
            gui_update(i);
        }
        gui_update(4);
        break;
    case 15:
        if (is_online_game == 0 && D_0021EE58 == 0) {
            func_0053DCA8(D_0021EE38);
            camera_update_all();
        }
        break;
    case 11:
        camera_update_all();
        break;
    case 16:
        for (i = 0; i < *hero_count_ptr; i++) {
            gui_update(i);
        }
        gui_update(4);
        if (overlay_state.f98 == 0x582 && D_L00_0021DDB4) {
            overlay_voice_done();
        }
        break;
    }
}
