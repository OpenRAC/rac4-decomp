/* cflags: @divpad */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct State {
    u8 pad0[0x40];
    s32 f40;
    s32 f44;
    u8 pad48[0x10];
    s32 f58;
    s32 f5C;
    s32 f60;
    u8 pad64[0x18];
    s16 f7C;
    s16 f7E;
    s32 f80;
} State;

typedef struct Box {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
} Box;

extern void func_0044A2A0(s32, s32, s32, s32);
extern void func_004492A8(s32);
extern void func_004E88B8(s32, u64, s32);
extern char *func_0045E898(s32);
extern char *func_0045E850__pal(s32);
extern char *libc_strncpy(char *, char *, s32);
extern void *libc_memset(void *, s32, s32);
extern void func_00454B68(s32);
extern void func_00439280(void);
extern s32 func_00466450(void);
extern s32 func_0011D920__pal(char *, const char *, ...);
extern void func_0044B268(s32, s32, s32, s32, s32, s32);
extern s32 func_00454480(s32, s32, f32);
extern void font_draw_centered(s32, s32, u64, char *, s32);
extern void func_00457EB8(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void text_draw_three_lines(Box *, s32, void *, s32, s32, s32, s32, char *, char *, s32);
extern void func_004493D8(void);

extern State overlay_state;
extern s32 split_screen_mode;
extern s32 is_online_game;
extern s32 screen_info[];
extern u8 D_002214E0__pal;
extern u8 D_0021FC3C;
extern u8 D_0021EE98;
extern u8 D_0021EE99;
extern char D_0021EDC0[];
extern char D_0021EDC8[];
extern char D_0021EDD8[];
extern f32 D_00221FA0;
extern s32 D_00221F9C;
char *D_0021ED90 = 0;
char *D_0021ED94 = 0;
char *D_0021ED98 = 0;
u8 D_0021ED9C = 0;

/* Draws the overlay of the current mode: message boxes with their button prompts, the yes or no prompt and the
   progress messages. Draws nothing while the blank-frame counter runs. The widescreen test adds nothing to the box
   height either way; the disc still loads the flag for it. */
void func_0045A408(void)
{
    char text_buffer[0x200];
    Box box;
    Box message_box;
    Box choice_box;
    char progress_text[0x100];
    Box *box_ptr;

    if (overlay_state.f7E == 0 && split_screen_mode == 0) {
        func_0044A2A0(0, 0, 0, 0x30);
    }
    if (overlay_state.f7C != 0) {
        return;
    }
    func_004492A8(0);
    func_004E88B8(0x42, 0x8000000044UL, 0);
    func_004E88B8(0x47, 0x5360B, 0);
    switch (overlay_state.f40) {
    case 4: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 id;
        char *prompt;
        if (overlay_state.f5C <= 0) break;
        libc_strncpy((char *)s, func_0045E898(0x194), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        id = overlay_state.f44 ? 0 : 0x2F12;
        libc_memset(&message_box, 0, 0x1C);
        message_box.f2 = screen_info[1];
        message_box.f4 = 0x4C;
        message_box.f6 = 0x1B4;
        message_box.f8 = 0x100;
        message_box.fA = 0x68;
        message_box.f10 = 0x10;
        message_box.f12 = 1;
        box = message_box;
        prompt = id ? func_0045E898(id) : 0;
        func_00454B68(0);
        text_draw_three_lines(&box, 0x80D6CBBE, p, 1, 1, -1, 0, prompt, 0, 0);
        break;
    }
    case 5: {
        char *t;
        s32 id;
        char *prompt;
        if (overlay_state.f5C <= 0) break;
        t = func_0045E898(overlay_state.f80 ? 0x1B3 : 0x1B2);
        id = overlay_state.f44 ? 0 : 0x2F12;
        libc_memset(&choice_box, 0, 0x1C);
        choice_box.f2 = screen_info[1];
        choice_box.f4 = 0x4C;
        choice_box.f6 = 0x1B4;
        choice_box.f8 = 0x100;
        choice_box.fA = 0x68;
        choice_box.f10 = 0x10;
        choice_box.f12 = 1;
        box = choice_box;
        prompt = id ? func_0045E898(id) : 0;
        func_00454B68(0);
        text_draw_three_lines(&box, 0x80D6CBBE, t, 1, 1, -1, 0, prompt, 0, 0);
        break;
    }
    case 1: {
        s32 ok, prompt_id, second_prompt_id;
        char *text;
        char *first_prompt;
        char *second_prompt;
        ok = 1;
        if (overlay_state.f5C <= 0) break;
        prompt_id = 0;
        second_prompt_id = 0;
        text = D_0021EDC0;
        func_00439280();
        switch (func_00466450()) {
        case 8:
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = func_0045E898(0x1A3);
            break;
        case 14:
            if (D_002214E0__pal) {
                if (is_online_game == 0) {
                    text = func_0045E898(0x196);
                }
                prompt_id = is_online_game == 1 ? 0 : 0x197;
                break;
            }
        case 15:
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = func_0045E898(0x1A0);
            break;
        case 31:
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            if (is_online_game == 1) {
                text = func_0045E898(0x11E9);
            } else {
                text = func_0045E898(0x1A9);
            }
            break;
        case 12:
            text = func_0045E898(0x1AF);
            break;
        case 9: case 10:
            text = func_0045E898(0x1AD);
            break;
        case 16: case 17:
            text = func_0045E898(0x1AE);
            break;
        case 25: case 29:
            if (is_online_game == 0) {
                text = func_0045E898(0x1AB);
            }
            if (D_0021FC3C) {
                text = func_0045E850__pal(0x1EBB);
            } else {
                text = func_0045E898(0x1AB);
            }
            break;
        case 23: case 30:
            text = func_0045E898(0x1AC);
            break;
        case 19:
            prompt_id = 0x2F12;
            text = func_0045E898(0x1B0);
            break;
        case 20:
            prompt_id = 0x2F12;
            text = func_0045E898(0x1B2);
            break;
        case 3:
            text = func_0045E898(0x194);
            prompt_id = overlay_state.f44 ? 0 : 0x2F12;
            break;
        case 21:
            if (D_002214E0__pal) {
                text = func_0045E898(0x196);
                prompt_id = 0x11E8;
                if (is_online_game == 0) prompt_id = 0x197;
                break;
            }
            if (D_0021EE98) {
                char *fmt = D_0021EDC8;
                text = func_0045E898(0x199);
                prompt_id = 0x8E2;
                second_prompt_id = 0x8DF;
                func_0011D920__pal(text_buffer, fmt, text, 1, 1, func_0045E898(0x19A));
                text = text_buffer;
                break;
            } else if (is_online_game == 0) {
                char *fmt = D_0021EDC8;
                text = func_0045E898(0x199);
                prompt_id = 0x8E2;
                func_0011D920__pal(text_buffer, fmt, text, 1, 1, func_0045E898(0x19A));
                text = text_buffer;
                break;
            } else {
                text = func_0045E898(0x199);
                prompt_id = 0x11E8;
                break;
            }
        case 24:
            if (is_online_game == 0) {
                text = func_0045E898(0x1B3);
            } else if (D_0021FC3C) {
                text = func_0045E898(0x2EE4);
            } else {
                text = func_0045E898(0x1B2);
            }
            prompt_id = 0x2F12;
            break;
        case 22:
            prompt_id = 0x2F12;
            text = func_0045E898(0x1B1);
            break;
        case 27: {
            char *fmt = D_0021EDC8;
            text = func_0045E898(0x1A2);
            prompt_id = 0x8E2;
            second_prompt_id = 0x8DF;
            func_0011D920__pal(text_buffer, fmt, text, 1, 1, func_0045E898(0x11E8));
            text = text_buffer;
            break;
        }
        case 26:
            prompt_id = 0x8E2;
            second_prompt_id = 0x8DF;
            text = func_0045E898(0x1A5);
            break;
        case 4: case 5: case 6:
            if (D_0021EE98 && !D_002214E0__pal) {
                prompt_id = 0x8E2;
                second_prompt_id = 0x8DF;
                text = func_0045E898(0x19C);
                break;
            }
            if (D_0021EE99) {
                prompt_id = 0x8E2;
                text = func_0045E898(0x19C);
                break;
            }
            if (D_002214E0__pal) {
                text = func_0045E898(0x196);
                prompt_id = 0x11E8;
                if (is_online_game == 0) prompt_id = 0x197;
                break;
            }
            prompt_id = 0x197;
            text = func_0045E898(0x19E);
            if (is_online_game) {
                prompt_id = 0x254;
                second_prompt_id = 0x194A;
            }
            break;
        case 7:
            text = func_0045E898(0x196);
            prompt_id = 0x11E8;
            if (is_online_game == 0) prompt_id = 0x197;
            break;
        default:
            ok = 0;
            break;
        }
        if (!ok) break;
        libc_memset(&message_box, 0, 0x1C);
        message_box.f2 = screen_info[1];
        message_box.f4 = 0x4C;
        message_box.f6 = 0x1B4;
        message_box.f8 = 0x100;
        message_box.fA = 0x68;
        message_box.f10 = 0x10;
        message_box.f12 = 1;
        box = message_box;
        first_prompt = prompt_id ? func_0045E898(prompt_id) : 0;
        second_prompt = second_prompt_id ? func_0045E898(second_prompt_id) : 0;
        func_00454B68(0);
        text_draw_three_lines(&box, 0x80D6CBBE, text, 1, 1, -1, 0, first_prompt, second_prompt, 0);
        break;
    }
    case 3: {
        f32 t;
        s32 col;
        s32 color;
        t = 1.0f - (f32)overlay_state.f44 / 25.0f;
        func_0044B268(0x64, 0x12C, 0x60, 0x1A0, (s32)(t * 80.0f), 0x40404);
        color = func_00454480(0x20FFFF, 0x8020FFFF, t);
        switch (overlay_state.f58) {
        case 0:
        case 1:
            col = color;
            font_draw_centered(0xCA, 0x118, col, func_0045E898(0x8E2), -1);
            font_draw_centered(0x135, 0x118, col, func_0045E898(0x8DF), -1);
            break;
        case 2:
            col = color;
            font_draw_centered(0xCA, 0x118, col, func_0045E898(0x8E2), -1);
            font_draw_centered(0x135, 0x118, col, func_0045E898(0x8DF), -1);
            break;
        case 3:
            col = color;
            font_draw_centered(0x100, 0x118, col, func_0045E898(0x2F12), -1);
            break;
        }
        break;
    }
    case 8: {
        s32 v;
        Box *screen_box;
        char *a, *b, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(D_00221FA0 * 100.0f + 0.5f + (D_00221F9C == 1 ? z0 : z1)); }
        screen_box = &box;
        func_00457EB8(screen_box, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = D_0021ED90) == 0) a = func_0045E898(0x8E2);
        if ((b = D_0021ED94) == 0) b = func_0045E898(0x8DF);
        if ((c = D_0021ED98) == 0) c = func_0045E898(0x17C);
        func_00454B68(0);
        text_draw_three_lines(screen_box, 0x80F0F0F0, c, 1, 1, -1, 0, a, b, D_0021ED9C);
        break;
    }
    case 9: {
        s32 v;
        char *a, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(D_00221FA0 * 100.0f + 0.5f + (D_00221F9C == 1 ? z0 : z1)); }
        box_ptr = &box;
        func_00457EB8(box_ptr, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = D_0021ED90) == 0) a = func_0045E898(0x8E2);
        if ((c = D_0021ED98) == 0) c = func_0045E898(0x17C);
        func_00454B68(0);
        text_draw_three_lines(box_ptr, 0x80F0F0F0, c, 1, 1, -1, 0, a, 0, D_0021ED9C);
        break;
    }
    case 10: {
        s32 v;
        char *left, *right;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(D_00221FA0 * 100.0f + 0.5f + (D_00221F9C == 1 ? z0 : z1)); }
        func_00457EB8(&box, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        switch (overlay_state.f58) {
        case 0:
            break;
        case 1: {
            left = func_0045E898(0x2F12);
            right = func_0045E898(0x8C1);
            func_0011D920__pal(progress_text, func_0045E898(0x50A), 0xF);
            func_00454B68(0);
            text_draw_three_lines(&box, 0x80D6CBBE, progress_text, 1, 1, -1, 0, left, right, 0);
            break;
        }
        case 2:
            break;
        case 3: {
            char *t1, *first_prompt, *second_prompt;
            char *fmt = D_0021EDD8;
            char *text = progress_text;
            overlay_state.f60 = overlay_state.f5C / 50 + 1;
            t1 = func_0045E898(0x511);
            first_prompt = func_0045E898(0x512);
            second_prompt = func_0045E898(0x513);
            func_0011D920__pal(text, fmt, t1, first_prompt, overlay_state.f60, second_prompt);
            left = func_0045E898(0x8E3);
            right = func_0045E898(0x8DF);
            func_00454B68(0);
            text_draw_three_lines(&box, 0x80D6CBBE, text, 1, 1, -1, 0, left, right, 0);
            break;
        }
        }
        break;
    }
    case 2: case 6: case 7:
        break;
    }
    func_004493D8();
}
