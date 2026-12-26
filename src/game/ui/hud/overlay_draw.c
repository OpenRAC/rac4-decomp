/* cflags: @divpad -mvu0-use-vf0-vf5 -G16 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct { vu0_q a, b; } CamPair;
typedef struct { vu0_q a, b, m[3]; } Cam;
typedef struct { vu0_q r[4]; } Mat;

typedef struct {
    vu0_q home_position;
    vu0_q home_angles;
    vu0_q blend_position;
    vu0_q blend_angles;
    s32 state;        /* 0x40 */
    s32 input_delay;
    u8 pad48[0x54 - 0x48];
    s32 f54;
    s32 step;         /* 0x58 */
    s32 frames;       /* 0x5C */
    s32 delay;        /* 0x60 */
    u8 pad64[0x68 - 0x64];
    s32 exit_delay;
    f32 camera_blend;
    s32 f70;
    u8 pad74[0x7C - 0x74];
    s16 hide;         /* 0x7C */
    s16 f7E;
    s32 f80;
    s16 result;       /* 0x84 */
    u8 pad86[0x8C - 0x86];
    s32 result2_buttons;
    s32 result1_buttons;
    s32 saved_occlusion_mode;
    s32 f98;
} OverlayState;

typedef struct { u8 pad0[8]; s32 f8; u8 pad0C[4]; s32 f10; u8 pad14[0x1C4 - 0x14]; s32 f1C4; u8 pad1C8[4]; s32 f1CC; } Type2;
typedef struct { u8 pad0[0x100]; u8 f100[0x40]; u8 pad140[8]; f32 f148; f32 f14C; u8 pad150[0x1A4 - 0x150]; s32 pressed_buttons; u8 pad1A8[0x1C0 - 0x1A8]; s32 f1C0; s32 f1C4; } Pad;
typedef struct Moby Moby;
struct Moby { u8 pad0[0xA8]; void (*update)(Moby *); u8 padAC[0x10]; s16 class_id; u8 padBE[0x100 - 0xBE]; };

extern OverlayState overlay_state;
extern Type2 memcard_state;
extern Pad *first_player_pad;
extern u8 language_setting[];
extern s32 D_00171B2C[];
extern void overlay_default_callback(void);
extern s32 occlusion_fallback_mode;
extern u8 overlay_prompt_cancelled;
extern s32 occlusion_mode_full;
extern u8 D_0021EE18;
extern u8 D_0021EE19;
extern u8 D_0021FB95;
extern u8 D_002213E0;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 D_0021EDB8;
extern s32 current_level;
extern s32 progressive_scan;
extern s32 frontend_return_screen;
extern s32 *hero_count_ptr;
extern u8 D_0021DD2C;
extern f32 overlay_camera_focus[2];
extern Cam camera_position;
extern vu0_q camera_view_axes[3];
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern void overlay_camera_turn_to_focus(f32 *, s32);
extern void overlay_camera_roll(f32 *);
extern void overlay_camera_move(vu0_q *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern vu0_q quat_nlerp_shortest(vu0_q, vu0_q, f32);
extern void matrix_get_euler_angles(vu0_q *, vu0_q *);
extern Moby *moby_array;
extern Moby *moby_list_start;

extern s32 sound_update(void);
extern s32 ui_message_box_is_buttonless(s32);
extern char *text_get(s32);
extern void ui_message_box_open(s32, char *, void (*)(void), s32, f32, s32, s32, s32);
extern void gui_context_select(s32);
extern void gui_sources_update(void);
extern void gui_update(s32);
extern void game_request_level_one(void);
extern void screen_fade_to_black(s32, s32);
extern s32 game_state_request_previous(s32, s32);
extern s32 memcard_screen_get_state(void);
extern void memcard_screen_set_reply(s32);
extern s32 func_00496308(void);
extern void memcard_request_clear(s32);
extern s32 memcard_request_pending(s32);
extern void memcard_screen_set_state(s32);
extern void savegame_load_default(void);
extern void overlay_clear_result(void);
extern void video_mode_apply(void);
extern void sound_play_by_index(s32, s32, s32);
extern void game_state_request(s32, s32, s32, s32, s32);
extern void game_state_set_delay_frames(s32);
extern void message_update(void);
extern void func_0053C8F8(s32);
extern void camera_update_all(void);
extern void overlay_voice_done(s32);

/* The numbers of a text box. */
typedef struct TextWindow {
    s16 top;
    s16 bottom;
    s16 left;
    s16 right;
    s16 x;
    s16 y;
    s16 fC;
    s16 fE;
    s16 line_height;
    s16 flags;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
} TextWindow;

extern void screen_fill_color(s32, s32, s32, s32);
extern void texture_uploads_frame_begin(s32);
extern void gs_add_register_write(s32, u64, s32);
extern char *message_text_get(s32);
extern char *libc_strncpy(char *, char *, s32);
extern void *libc_memset(void *, s32, s32);
extern void font_select(s32);
extern void func_00438C88(void);
extern s32 libc_sprintf(char *, const char *, ...);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern s32 color_mix(s32, s32, f32);
extern void font_draw_centered(s32, s32, u64, char *, s32);
extern void text_window_init(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void text_draw_three_lines(TextWindow *, s32, void *, s32, s32, s32, s32, char *, char *, s32);
extern void dma_close_draw_section(void);

extern s32 split_screen_mode;
extern s32 screen_info[];
extern u8 D_0021FB94;
extern f32 overlay_progress_fraction;
extern s32 D_00221E9C;

/* The words and the flag of the overlay and its state; two numbers and two colours that no function reads; how far the
 * camera stays from the focus, how fast it circles, and the turn rate of its roll. In the order of the disc: the strings
 * of `overlay_draw` and the zero of `overlay_update` follow behind them. */
char *overlay_first_prompt = 0;
char *overlay_second_prompt = 0;
char *overlay_message_text = 0;
u8 D_0021ED1C = 0;
s32 overlay_current_mode = 0;
s32 D_0021ED24 = 0x73;
s32 D_0021ED28 = 0x82;
s32 D_0021ED2C = 0xFFA888;
s32 D_0021ED30 = 0x80FFA888;
s32 overlay_camera_distance = 0x7D;
f32 overlay_camera_orbit_rate = 40.0f;
f32 overlay_camera_roll_rate = 40.0f;

/* Draws the overlay of the current mode: message boxes with their button prompts, the yes or no prompt and the
   progress messages. Draws nothing while the blank-frame counter runs. The widescreen test adds nothing to the box
   height either way; the disc still loads the flag for it. */
void overlay_draw(void)
{
    char text_buffer[0x200];
    TextWindow box;
    TextWindow message_box;
    TextWindow choice_box;
    char progress_text[0x100];
    TextWindow *box_ptr;

    if (overlay_state.f7E == 0 && split_screen_mode == 0) {
        screen_fill_color(0, 0, 0, 0x30);
    }
    if (overlay_state.hide != 0) {
        return;
    }
    texture_uploads_frame_begin(0);
    gs_add_register_write(0x42, 0x8000000044UL, 0);
    gs_add_register_write(0x47, 0x5360B, 0);
    switch (overlay_state.state) {
    case 4: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 id;
        char *prompt;
        if (overlay_state.frames <= 0) break;
        libc_strncpy((char *)s, message_text_get(0x194), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        id = overlay_state.input_delay ? 0 : 0x2F12;
        libc_memset(&message_box, 0, 0x1C);
        message_box.bottom = screen_info[1];
        message_box.left = 0x4C;
        message_box.right = 0x1B4;
        message_box.x = 0x100;
        message_box.y = 0x68;
        message_box.line_height = 0x10;
        message_box.flags = 1;
        box = message_box;
        prompt = id ? message_text_get(id) : 0;
        font_select(0);
        text_draw_three_lines(&box, 0x80D6CBBE, p, 1, 1, -1, 0, prompt, 0, 0);
        break;
    }
    case 5: {
        char *t;
        s32 id;
        char *prompt;
        if (overlay_state.frames <= 0) break;
        t = message_text_get(overlay_state.f80 ? 0x1B3 : 0x1B2);
        id = overlay_state.input_delay ? 0 : 0x2F12;
        libc_memset(&choice_box, 0, 0x1C);
        choice_box.bottom = screen_info[1];
        choice_box.left = 0x4C;
        choice_box.right = 0x1B4;
        choice_box.x = 0x100;
        choice_box.y = 0x68;
        choice_box.line_height = 0x10;
        choice_box.flags = 1;
        box = choice_box;
        prompt = id ? message_text_get(id) : 0;
        font_select(0);
        text_draw_three_lines(&box, 0x80D6CBBE, t, 1, 1, -1, 0, prompt, 0, 0);
        break;
    }
    case 1: {
        s32 ok, prompt_id, second_prompt_id;
        char *text;
        char *first_prompt;
        char *second_prompt;
        ok = 1;
        if (overlay_state.frames <= 0) break;
        prompt_id = 0;
        second_prompt_id = 0;
        text = "";
        func_00438C88();
        switch (memcard_screen_get_state()) {
        case 8:
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = message_text_get(0x1A3);
            break;
        case 14:
            if (D_002213E0) {
                if (is_online_game == 0) {
                    text = message_text_get(0x195);
                }
                prompt_id = is_online_game == 1 ? 0x11E8 : 0x197;
                break;
            }
        case 15:
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = message_text_get(0x19F);
            break;
        case 31:
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            if (is_online_game == 1) {
                text = message_text_get(0x11E9);
            } else {
                text = message_text_get(0x1A8);
            }
            break;
        case 12:
            text = message_text_get(0x1AF);
            break;
        case 9: case 10:
            text = message_text_get(0x1AD);
            break;
        case 16: case 17:
            text = message_text_get(0x1AE);
            break;
        case 25: case 29:
            if (is_online_game == 0) {
                text = message_text_get(0x1AB);
            }
            if (D_0021FB94) {
                text = text_get(0x1EBB);
            } else {
                text = message_text_get(0x1AB);
            }
            break;
        case 23: case 30:
            text = message_text_get(0x1AC);
            break;
        case 19:
            prompt_id = 0x2F12;
            text = message_text_get(0x1B0);
            break;
        case 20:
            prompt_id = 0x2F12;
            text = message_text_get(0x1B2);
            break;
        case 3:
            text = message_text_get(0x194);
            prompt_id = overlay_state.input_delay ? 0 : 0x2F12;
            break;
        case 21:
            if (D_002213E0) {
                text = message_text_get(0x195);
                prompt_id = 0x11E8;
                if (is_online_game == 0) prompt_id = 0x197;
                break;
            }
            if (D_0021EE18) {
                char *fmt = "%s%c%c%s";
                text = message_text_get(0x198);
                prompt_id = 0x8E2;
                second_prompt_id = 0x8DF;
                libc_sprintf(text_buffer, fmt, text, 1, 1, message_text_get(0x19A));
                text = text_buffer;
                break;
            } else if (is_online_game == 0) {
                char *fmt = "%s%c%c%s";
                text = message_text_get(0x198);
                prompt_id = 0x8E2;
                libc_sprintf(text_buffer, fmt, text, 1, 1, message_text_get(0x19A));
                text = text_buffer;
                break;
            } else {
                text = message_text_get(0x198);
                prompt_id = 0x11E8;
                break;
            }
        case 24:
            if (is_online_game == 0) {
                text = message_text_get(0x1B3);
            } else if (D_0021FB94) {
                text = message_text_get(0x2EE4);
            } else {
                text = message_text_get(0x1B2);
            }
            prompt_id = 0x2F12;
            break;
        case 22:
            prompt_id = 0x2F12;
            text = message_text_get(0x1B1);
            break;
        case 27: {
            char *fmt = "%s%c%c%s";
            text = message_text_get(0x1A1);
            prompt_id = 0x8E2;
            second_prompt_id = 0x8DF;
            libc_sprintf(text_buffer, fmt, text, 1, 1, message_text_get(0x11E8));
            text = text_buffer;
            break;
        }
        case 26:
            prompt_id = 0x8E2;
            second_prompt_id = 0x8DF;
            text = message_text_get(0x1A5);
            break;
        case 4: case 5: case 6:
            if (D_0021EE18 && !D_002213E0) {
                prompt_id = 0x8E2;
                second_prompt_id = 0x8DF;
                text = message_text_get(0x19B);
                break;
            }
            if (D_0021EE19) {
                prompt_id = 0x8E2;
                text = message_text_get(0x19B);
                break;
            }
            if (D_002213E0) {
                text = message_text_get(0x195);
                prompt_id = 0x11E8;
                if (is_online_game == 0) prompt_id = 0x197;
                break;
            }
            prompt_id = 0x197;
            text = message_text_get(0x19D);
            if (is_online_game) {
                prompt_id = 0x254;
                second_prompt_id = 0x194A;
            }
            break;
        case 7:
            text = message_text_get(0x195);
            prompt_id = 0x11E8;
            if (is_online_game == 0) prompt_id = 0x197;
            break;
        default:
            ok = 0;
            break;
        }
        if (!ok) break;
        libc_memset(&message_box, 0, 0x1C);
        message_box.bottom = screen_info[1];
        message_box.left = 0x4C;
        message_box.right = 0x1B4;
        message_box.x = 0x100;
        message_box.y = 0x68;
        message_box.line_height = 0x10;
        message_box.flags = 1;
        box = message_box;
        first_prompt = prompt_id ? message_text_get(prompt_id) : 0;
        second_prompt = second_prompt_id ? message_text_get(second_prompt_id) : 0;
        font_select(0);
        text_draw_three_lines(&box, 0x80D6CBBE, text, 1, 1, -1, 0, first_prompt, second_prompt, 0);
        break;
    }
    case 3: {
        f32 t;
        s32 col;
        s32 color;
        t = 1.0f - (f32)overlay_state.input_delay / 30.0f;
        draw_rounded_box(0x64, 0x12C, 0x60, 0x1A0, (s32)(t * 80.0f), 0x40404);
        color = color_mix(0x20FFFF, 0x8020FFFF, t);
        switch (overlay_state.step) {
        case 0:
        case 1:
            col = color;
            font_draw_centered(0xCA, 0x118, col, message_text_get(0x8E2), -1);
            font_draw_centered(0x135, 0x118, col, message_text_get(0x8DF), -1);
            break;
        case 2:
            col = color;
            font_draw_centered(0xCA, 0x118, col, message_text_get(0x8E2), -1);
            font_draw_centered(0x135, 0x118, col, message_text_get(0x8DF), -1);
            break;
        case 3:
            col = color;
            font_draw_centered(0x100, 0x118, col, message_text_get(0x2F12), -1);
            break;
        }
        break;
    }
    case 8: {
        s32 v;
        TextWindow *screen_box;
        char *a, *b, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(overlay_progress_fraction * 100.0f + 0.5f + (D_00221E9C == 1 ? z0 : z1)); }
        screen_box = &box;
        text_window_init(screen_box, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = overlay_first_prompt) == 0) a = message_text_get(0x8E2);
        if ((b = overlay_second_prompt) == 0) b = message_text_get(0x8DF);
        if ((c = overlay_message_text) == 0) c = message_text_get(0x17C);
        font_select(0);
        text_draw_three_lines(screen_box, 0x80F0F0F0, c, 1, 1, -1, 0, a, b, D_0021ED1C);
        break;
    }
    case 9: {
        s32 v;
        char *a, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(overlay_progress_fraction * 100.0f + 0.5f + (D_00221E9C == 1 ? z0 : z1)); }
        box_ptr = &box;
        text_window_init(box_ptr, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = overlay_first_prompt) == 0) a = message_text_get(0x8E2);
        if ((c = overlay_message_text) == 0) c = message_text_get(0x17C);
        font_select(0);
        text_draw_three_lines(box_ptr, 0x80F0F0F0, c, 1, 1, -1, 0, a, 0, D_0021ED1C);
        break;
    }
    case 10: {
        s32 v;
        char *left, *right;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(overlay_progress_fraction * 100.0f + 0.5f + (D_00221E9C == 1 ? z0 : z1)); }
        text_window_init(&box, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        switch (overlay_state.step) {
        case 0:
            break;
        case 1: {
            left = message_text_get(0x2F12);
            right = message_text_get(0x8C1);
            libc_sprintf(progress_text, message_text_get(0x50A), 0xF);
            font_select(0);
            text_draw_three_lines(&box, 0x80D6CBBE, progress_text, 1, 1, -1, 0, left, right, 0);
            break;
        }
        case 2:
            break;
        case 3: {
            char *t1, *first_prompt, *second_prompt;
            char *fmt = "%s %s %d %s";
            char *text = progress_text;
            overlay_state.delay = overlay_state.frames / 60 + 1;
            t1 = message_text_get(0x511);
            first_prompt = message_text_get(0x512);
            second_prompt = message_text_get(0x513);
            libc_sprintf(text, fmt, t1, first_prompt, overlay_state.delay, second_prompt);
            left = message_text_get(0x8E3);
            right = message_text_get(0x8DF);
            font_select(0);
            text_draw_three_lines(&box, 0x80D6CBBE, text, 1, 1, -1, 0, left, right, 0);
            break;
        }
        }
        break;
    }
    case 2: case 6: case 7:
        break;
    }
    dma_close_draw_section();
}

/* The matrix that turns the other way: the three rows of m as columns. */
static __inline__ void transpose(Mat *d, const vu0_q *m) {
    d->r[0] = m[0];
    d->r[1] = m[1];
    d->r[2] = m[2];
    d->r[3] = vu0_axis_w();
    vu0_transpose(d->r, d->r);
}

/* The length of a vector in the x lane. */
static __inline__ vu0_q length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved);
}

/* Whether a vector has neither y nor z. */
static __inline__ s32 is_zero_yz(vu0_q v) {
    s32 zero = vec_y(v) == 0.0f && vec_z(v) == 0.0f;
    return (u8)zero;
}

/* Whether a is less than b. */
static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

/* Limits a vector to a length, in place. */
static __inline__ void to_length(vu0_q *v, f32 length) {
    *v = vu0_from_quad(vector_limit_length(*v, length));
}

/* Scales a vector, in place. */
static __inline__ void scale_by(vu0_q *v, vu0_q s) {
    *v = vu0_scale_xyz(*v, s);
}

/* A quaternion from its four numbers. */
static __inline__ vu0_q make(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* The quaternion of three turns from the sine and cosine of each half angle. */
static __inline__ vu0_q quat_of(vu0_q a, vu0_q b, vu0_q c, f32 *sc) {
    f32 sx, cx, sy, cy, sz, cz;
    f32 sxcz, cxsz, cxcz, sxsz;

    vu0_lanes_xy(a, sc);
    sx = sc[0];
    cx = sc[1];
    vu0_lanes_xy(b, sc);
    sy = sc[0];
    cy = sc[1];
    vu0_lanes_xy(c, sc);
    sz = sc[0];
    cz = sc[1];
    sxcz = sx * cz;
    cxcz = cx * cz;
    cxsz = cx * sz;
    sxsz = sx * sz;
    return make(cy * sxcz - sy * cxsz, cy * sxsz + sy * cxcz, cy * cxsz - sy * sxcz, -(cy * cxcz + sy * sxsz));
}

/* The quaternion of three angles. A macro, because the calls of two of them share vf15 and acc. */
#define euler_quat(angle)                                          \
    __extension__({                                                \
        const f32 *angle_ = (angle);                               \
        f32 x_ = angle_[0], y_ = angle_[1], z_ = angle_[2];        \
        vu0_q a_ = vu0_c60_out_acc(x_ * 0.5f, vf15, acc);          \
        vu0_q b_ = vu0_c60_out_acc(y_ * 0.5f, vf15, acc);          \
        vu0_q c_ = vu0_c60_out_acc(z_ * 0.5f, vf15, acc);          \
        quat_of(a_, b_, c_, pair);                                 \
    })

/* The rows of the matrix of a quaternion. */
static __inline__ void matrix_from_quat(vu0_q *m, vu0_q q) {
    s32 acc;

    vu0_quat_rows_held(m, q, acc);
}

/* A vector from its two halves. */
static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Per-frame update of the overlay menu: counts down its timers and acts on the current state. State 6 is a camera that
 * draws back from the focus, circles it with the stick, turns home and then blends into the saved view. */
void overlay_update(void) {
    f32 distance;
    vu0_q offset;
    vu0_q sub;
    vu0_q pos;
    vu0_q dir;
    f32 volume;
    s32 i;
    s32 mode;
    Moby *moby;

    sound_update();
    occlusion_fallback_mode = overlay_state.saved_occlusion_mode;
    if (overlay_state.input_delay != 0) {
        overlay_state.input_delay--;
    }
    if (overlay_state.hide != 0) {
        overlay_state.hide--;
    }
    switch (overlay_state.state) {
    case 2:
        if ((u32)(memcard_state.f1C4 - 0xF) >= 2 && memcard_state.f1CC != 0xF && ui_message_box_is_buttonless(4) != 0) {
            volume = 0.35f;
            if (language_setting[0] == 4) {
                volume = 0.4f;
            }
            ui_message_box_open(4, text_get(0x3464), overlay_default_callback, 2, volume, 0, 0, 1);
        }
        gui_context_select(4);
        gui_sources_update();
        gui_update(4);
        break;
    case 4:
        overlay_state.frames++;
        if (overlay_state.frames >= 0x1F && overlay_state.delay != 0) {
            overlay_state.delay--;
        }
        if (overlay_state.delay == 0 && (first_player_pad->pressed_buttons & 0x40)) {
            D_00171B2C[0] = 0;
            game_request_level_one();
        }
        break;
    case 3:
        switch (overlay_state.step) {
        case 0:
            if (overlay_state.input_delay == 0) {
                overlay_state.step = 1;
            }
            break;
        case 1:
            if (first_player_pad->pressed_buttons & 0x10) {
                game_state_request_previous(0, 0);
            } else if (first_player_pad->pressed_buttons & 0x40) {
                screen_fade_to_black(4, 0);
                overlay_state.step = 2;
                overlay_state.frames = 0x258;
                overlay_prompt_cancelled = 0;
            }
            break;
        case 2:
            if (overlay_state.frames == 0 || --overlay_state.frames == 0) {
                overlay_prompt_cancelled = 1;
                overlay_state.step = 3;
            } else if (first_player_pad->pressed_buttons & 0x10) {
                screen_fade_to_black(4, 0);
                overlay_prompt_cancelled = 1;
                game_state_request_previous(0, 0);
            } else if (first_player_pad->pressed_buttons & 0x40) {
                overlay_prompt_cancelled = 0;
                game_state_request_previous(0, 0);
            }
            break;
        case 3:
            if (first_player_pad->pressed_buttons & 0x40) {
                game_state_request_previous(0, 0);
            }
            break;
        default:
            game_state_request_previous(0, 0);
            break;
        }
        break;
    case 1:
        overlay_state.frames++;
        if (overlay_state.frames >= 0x1F && overlay_state.delay != 0) {
            overlay_state.delay--;
        }
        switch (memcard_screen_get_state()) {
        case 3:
            if (overlay_state.delay == 0 && (first_player_pad->pressed_buttons & 0x40)) {
                overlay_state.result = 2;
                game_state_request_previous(0, 0);
            }
            break;
        case 8:
            if (overlay_state.delay == 0 && (first_player_pad->pressed_buttons & 0x20)) {
                memcard_screen_set_reply(1);
                overlay_state.result = 2;
            } else if (overlay_state.input_delay == 0 && (first_player_pad->pressed_buttons & 0x10)) {
                if (D_0021EE19 == 0) {
                    memcard_screen_set_reply(2);
                    if (func_00496308() == 0) {
                        memcard_request_clear(1);
                    }
                    memcard_request_clear(3);
                    overlay_state.result = 1;
                    if (D_0021EE18 == 0) {
                        if (is_online_game == 1) {
                            game_state_request_previous(6, 0);
                        } else {
                            game_state_request_previous(0, 0);
                        }
                    }
                } else {
                    overlay_state.result = 2;
                    game_request_level_one();
                }
            }
            break;
        case 15:
            if (overlay_state.delay == 0 && (first_player_pad->pressed_buttons & 0x20)) {
                memcard_screen_set_reply(1);
                overlay_state.result = 2;
            } else if (overlay_state.input_delay == 0 && (first_player_pad->pressed_buttons & 0x10)) {
                if (D_0021EE19 == 0) {
                    memcard_screen_set_reply(2);
                    memcard_request_clear(0);
                    overlay_state.result = 1;
                    if (D_0021EE18 == 0) {
                        game_state_request_previous(0, 0);
                    }
                } else {
                    overlay_state.result = 2;
                    game_request_level_one();
                }
            }
            break;
        case 31:
            if (first_player_pad->pressed_buttons & 0x20) {
                memcard_screen_set_reply(1);
            } else if (first_player_pad->pressed_buttons & 0x10) {
                memcard_screen_set_reply(2);
                memcard_request_clear(0);
            }
            break;
        case 22:
            if (overlay_state.delay == 0 && (first_player_pad->pressed_buttons & 0x40)) {
                memcard_request_clear(0);
                memcard_screen_set_reply(3);
                overlay_state.result = 2;
                {
                    u8 online = D_0021EE18;
                    if (online != 0) {
                        game_state_request_previous(0, 0);
                    } else {
                        game_state_request_previous(online, 0);
                    }
                }
            }
            break;
        case 19:
        case 20:
        case 24:
            if (overlay_state.exit_delay > 0) {
                if (--overlay_state.exit_delay <= 0) {
                    if (memcard_state.f8 == 2) {
                        {
                            s32 v = memcard_state.f10;
                            if (v == 0) {
                                memcard_screen_set_state(0xB);
                            } else if (v == -1) {
                                memcard_state.f10 = 0;
                                memcard_screen_set_state(0xB);
                            } else if (v == -2) {
                                memcard_screen_set_state(7);
                            } else {
                                memcard_screen_set_state(0xE);
                            }
                        }
                        game_state_request_previous(0, 0);
                    } else {
                        overlay_state.result = 2;
                        game_request_level_one();
                    }
                }
            } else if (overlay_state.delay == 0 && (first_player_pad->pressed_buttons & 0x40)) {
                if (D_0021EE19 != 0) {
                    overlay_state.exit_delay = 0xF;
                } else {
                    memcard_request_clear(0);
                    memcard_screen_set_reply(3);
                    overlay_state.result = 2;
                    game_state_request_previous(0, 0);
                }
            }
            break;
        case 1:
        case 18:
            if (memcard_request_pending(1) == 0 && memcard_request_pending(3) == 0) {
                game_state_request_previous(0, 0);
            }
            break;
        case 14:
            if (is_online_game == 1) {
                if (D_0021FB95 == 0) {
                    game_state_request_previous(0, 0);
                }
            } else if (D_002213E0 == 0) {
                break;
            }
        case 4:
        case 5:
        case 7:
            if (overlay_state.delay == 0) {
                s32 buttons = first_player_pad->pressed_buttons;
                if (is_online_game == 0 ? buttons & 0x10 : buttons & 0x40) {
                    memcard_request_clear(0);
                    overlay_state.result = 1;
                    game_state_request_previous(0, 0);
                }
            }
            break;
        case 21:
            if (D_0021EE18 != 0 && D_002213E0 == 0) {
                if (overlay_state.delay == 0) {
                    s32 pad = first_player_pad->pressed_buttons;
                    if (pad & 0x40) {
                        savegame_load_default();
                        memcard_request_clear(0);
                        overlay_state.result = 2;
                        game_request_level_one();
                    } else if (is_online_game == 0 && (pad & 0x10)) {
                        memcard_request_clear(0);
                        overlay_state.result = 1;
                        game_state_request_previous(0, 0);
                    }
                }
            } else if (D_0021EE19 != 0) {
                if (overlay_state.delay == 0 && (first_player_pad->pressed_buttons & 0x40)) {
                    overlay_state.result = 2;
                    game_request_level_one();
                }
            } else if (overlay_state.delay == 0) {
                s32 buttons = first_player_pad->pressed_buttons;
                mode = is_online_game;
                if (mode == 0 ? buttons & 0x10 : buttons & 0x40) {
                    if (mode == 1) {
                        memcard_request_clear(0);
                        overlay_state.result = 2;
                        game_state_request_previous(0, 0);
                    } else {
                        memcard_request_clear(0);
                        overlay_state.result = 1;
                        game_state_request_previous(0, 0);
                    }
                }
            }
            break;
        case 26:
        case 27:
            if (overlay_state.delay == 0) {
                s32 pad = first_player_pad->pressed_buttons;
                if (pad & 0x40) {
                    savegame_load_default();
                    memcard_request_clear(0);
                    memcard_screen_set_reply(3);
                    overlay_state.result = 2;
                    game_request_level_one();
                } else if (pad & 0x10) {
                    memcard_screen_set_reply(3);
                    overlay_state.result = 1;
                    game_state_request_previous(0, 0);
                }
            }
            break;
        case 6:
            if (D_0021EE18 != 0) {
                if (D_002213E0 == 0) {
                    if (overlay_state.delay == 0) {
                        if (first_player_pad->pressed_buttons & 0x40) {
                            savegame_load_default();
                            overlay_state.result = 2;
                            memcard_request_clear(0);
                            game_request_level_one();
                        }
                        if (overlay_state.delay == 0 && (first_player_pad->pressed_buttons & 0x10)) {
                            memcard_request_clear(0);
                            overlay_state.result = 1;
                            game_state_request_previous(0, 0);
                        }
                    }
                } else if (overlay_state.delay == 0) {
                    s32 buttons = first_player_pad->pressed_buttons;
                    if (is_online_game == 1 ? buttons & 0x10 : buttons & 0x40) {
                        memcard_request_clear(0);
                        overlay_state.result = 1;
                        game_state_request_previous(0, 0);
                    }
                }
            } else if (D_0021EE19 != 0) {
                if (overlay_state.delay == 0 && (first_player_pad->pressed_buttons & 0x20)) {
                    overlay_state.result = 2;
                    game_request_level_one();
                }
            } else {
                mode = is_online_game;
                if (overlay_state.delay == 0 && (first_player_pad->pressed_buttons & (mode == 0 ? 0x10 : 0x20))) {
                    memcard_request_clear(0);
                    overlay_state.result = 1;
                    game_state_request_previous(0, 0);
                } else if (mode == 1 && overlay_state.delay == 0 && (first_player_pad->pressed_buttons & 0x10)) {
                    memcard_request_clear(0);
                    overlay_state.result = mode;
                    game_state_request_previous(0, 0);
                    frontend_return_screen = 7;
                }
            }
            break;
        case 11:
            if (memcard_request_pending(1) == 0 && memcard_request_pending(3) == 0) {
                game_state_request_previous(0, 0);
            }
            break;
        }
        break;
    case 6:
        switch (overlay_state.step) {
        case 0:
            *(CamPair *)&overlay_state = *(CamPair *)&camera_position;
            overlay_state.step = 1;
            if (current_level == 0xB) {
                if (vu0_lane_x(*(vu0_q *)overlay_camera_focus) == 200.0f) {
                    overlay_camera_distance = 0xAF;
                } else {
                    overlay_camera_distance = 0x7D;
                }
            }
            break;
        case 1: {
            if (current_level != 0xB) {
                occlusion_fallback_mode = 3;
            }
            sub = camera_position.a;
            sub = vu0_sub_xyz(sub, *(vu0_q *)overlay_camera_focus);
            vu0_store_x_star(&distance, length_of(sub));
            math_approach_accel(&distance, &overlay_state.camera_blend, (f32)overlay_camera_distance, 0.041666668f, 0.041666668f, 5.0000005f);
            pos = vu0_resize_own(sub, distance);
            pos = vu0_add_xyz(pos, *(vu0_q *)overlay_camera_focus);
            camera_position.a = pos;
            overlay_camera_turn_to_focus((f32 *)&overlay_state.f70, 0);
            if ((f32)overlay_camera_distance <= distance) {
                overlay_state.step = 2;
            }
            break;
        }
        case 2:
            if (current_level != 0xB) {
                occlusion_fallback_mode = 3;
            }
            if (first_player_pad->f148 != 0.0f || first_player_pad->f14C != 0.0f) {
                offset = pack(vu0_zero_and_y(first_player_pad->f148), vu0_load_pair(first_player_pad->f14C, 0.0f));
                offset = vu0_turn(offset, camera_position.m);
                to_length(&offset, 1.0f);
                scale_by(&offset, vu0_float_x((f32)-overlay_camera_distance * (overlay_camera_orbit_rate * 0.0174532924f * 0.016666668f)));
                overlay_camera_move(&offset);
            }
            overlay_camera_turn_to_focus((f32 *)&overlay_state.f70, 1);
            overlay_camera_roll((f32 *)first_player_pad->f100);
            break;
        case 3: {
            Mat basis;
            f32 turn_step;
            f32 a;
            f32 length;
            if (current_level != 0xB) {
                occlusion_fallback_mode = 3;
            }
            a = (f32)overlay_camera_distance;
            turn_step = a * (overlay_camera_orbit_rate * 0.0174532924f * 0.016666668f);
            sub = overlay_state.home_position;
            sub = vu0_sub_xyz(sub, *(vu0_q *)overlay_camera_focus);
            pos = vu0_resize_own(sub, a);
            pos = vu0_add_xyz(pos, *(vu0_q *)overlay_camera_focus);
            pos = vu0_sub_xyz(pos, camera_position.a);
            dir = pos;
            transpose(&basis, camera_position.m);
            dir = vu0_turn(pos, basis.r);
            dir = vu0_set_x(dir, vu0_const_x(0));
            if (is_zero_yz(dir)) {
                dir = vu0_set_y(dir, vu0_const_x(0x3F800000));
            }
            dir = vu0_from_quad(vector_limit_length(dir, turn_step));
            dir = vu0_turn(dir, camera_position.m);
            overlay_camera_move(&dir);
            overlay_camera_turn_to_focus((f32 *)&overlay_state.f70, 1);
            length = vu0_read_x(length_of(dir));
            if (below(length, turn_step - 0.01f)) {
                vu0_q *start;
                occlusion_mode_full = 2;
                start = &overlay_state.blend_position;
                *start = camera_position.a;
                matrix_get_euler_angles(camera_position.m, &overlay_state.blend_angles);
                overlay_state.step = 4;
            }
            break;
        }
        case 4:
            if (current_level != 0xB) {
                occlusion_fallback_mode = 3;
            }
            math_approach_accel(&overlay_state.camera_blend, (f32 *)&overlay_state.f70, 1.0f, 0.00055555557f, 0.00055555557f, 0.025000002f);
            {
                s32 acc, vf15;
                f32 pair[2];

                camera_position.a = vu0_lerp_acc(overlay_state.blend_position, overlay_state.home_position, vu0_float_x(overlay_state.camera_blend), acc);
                matrix_from_quat(camera_position.m, quat_nlerp_shortest(euler_quat((f32 *)&overlay_state.blend_angles), euler_quat((f32 *)&overlay_state.home_angles), overlay_state.camera_blend));
            }
            if (1.0f <= overlay_state.camera_blend) {
                game_state_request_previous(0, 0);
            }
            break;
        }
        overlay_state.f7E = 1;
        if (first_player_pad->pressed_buttons & 0x500) {
            if (overlay_state.step == 2) {
                overlay_state.f70 = 0;
                overlay_state.camera_blend = 0;
                overlay_state.step = 3;
            }
        }
        if ((u32)(current_level - 0x16) < 2) {
            for (moby = moby_array; moby < moby_list_start; moby++) {
                if (moby->class_id == 0xD3D && moby->update != 0) {
                    moby->update(moby);
                }
            }
        }
        break;
    case 7:
        if (overlay_state.step != 2) {
            if (overlay_state.step < 3) {
                if (overlay_state.step >= 0) {
                    overlay_state.step++;
                }
            }
        } else {
            game_state_request(3, 2, overlay_state.f54, 0, 0);
            game_state_set_delay_frames(3);
            overlay_state.step++;
        }
        break;
    case 8:
        switch (overlay_state.step) {
        case 0:
            overlay_clear_result();
            overlay_state.step++;
            break;
        case 1:
            if (first_player_pad->f1C4 & overlay_state.result2_buttons) {
                overlay_state.result = 2;
                game_state_request_previous(0, 0);
            } else if (first_player_pad->f1C4 & overlay_state.result1_buttons) {
                overlay_state.result = 1;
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
            if (first_player_pad->f1C4 & overlay_state.result2_buttons) {
                overlay_state.result = 2;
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
                overlay_state.result = 2;
                overlay_state.step++;
            } else if (first_player_pad->f1C0 & 0x10) {
                overlay_state.result = 1;
                game_state_request_previous(overlay_state.f54, 0);
            }
            break;
        case 2:
            overlay_state.frames = 0x384;
            overlay_state.step++;
            overlay_state.delay = 0;
            overlay_state.result = 0;
            progressive_scan = progressive_scan == 0;
            video_mode_apply();
            break;
        case 3:
            if (first_player_pad->f1C4 & 0x20) {
                overlay_state.result = 2;
            } else if (first_player_pad->f1C4 & 0x10) {
                overlay_state.result = 1;
            }
            if (--overlay_state.frames > 0) {
                if (overlay_state.result == 0) {
                    break;
                }
            }
            overlay_state.step++;
            break;
        case 4:
            if (overlay_state.result >= 0) {
                if (overlay_state.result < 2) {
                    progressive_scan = progressive_scan == 0;
                    video_mode_apply();
                }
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
        for (i = 0; i < hero_count_ptr[0]; i++) {
            gui_update(i);
        }
        gui_update(4);
        break;
    case 15:
        if (is_online_game != 0 || D_0021EDD8 != 0) {
            break;
        }
        func_0053C8F8(D_0021EDB8);
    case 11:
        camera_update_all();
        break;
    case 16:
        for (i = 0; i < hero_count_ptr[0]; i++) {
            gui_update(i);
        }
        gui_update(4);
        if (overlay_state.f98 == 0x582 && D_0021DD2C != 0) {
            overlay_voice_done(0x582);
        }
        break;
    }
}

/* The quaternion of a turn about a unit axis, given the sine of half the angle. */
static __inline__ vu0_q quat_of_sine(vu0_q unit, f32 sine) {
    vu0_q quat = unit;
    vu0_q axis = quat;
    vu0_q r, sum;
    s32 acc;

    sum = vu0_sum4_acc(vu0_mul(quat, quat), vu0_ones(), acc);
    quat = vu0_w_float(sqrt_asm(1.0f - sine * sine));
    r = vu0_resize4_sum(axis, sine, sum);
    return vu0_set_w(r, vu0_w_float(vec_w_r(quat)));
}

/* Rolls the camera matrix about its first row by the stick value times the roll rate. */
void overlay_camera_roll(f32 *stick) {
    vu0_q rows[3];
    vu0_q x, y, z, q;
    s32 state, acc;
    f32 angle = *stick * (overlay_camera_roll_rate * 0.017453292f * 0.016666668f);

    q = quat_of_sine(camera_view_axes[0], angle);
    x = camera_view_axes[0];
    y = camera_view_axes[1];
    z = camera_view_axes[2];
    vu0_quat_rows(rows, q, state, acc);
    camera_view_axes[0] = vu0_quat_turn_row(x, state, acc);
    camera_view_axes[1] = vu0_quat_turn_row(y, state, acc);
    camera_view_axes[2] = vu0_quat_turn_row(z, state, acc);
}

/* Moves the camera by a step and puts it back at its set distance from the centre. */
void overlay_camera_move(vu0_q *step) {
    vu0_q *place = &camera_position.a;

    *place = vu0_sub_xyz(*place, *(vu0_q *)overlay_camera_focus);
    *place = vu0_add_xyz(*place, *step);
    *place = vu0_resize_at(place, overlay_camera_distance);
    camera_position.a = vu0_add_xyz(camera_position.a, *(vu0_q *)overlay_camera_focus);
}
