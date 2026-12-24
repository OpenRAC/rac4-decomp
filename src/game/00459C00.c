/* cflags: @divpad */
#include "common.h"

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

extern void func_00449BF8(s32, s32, s32, s32);
extern void func_00448C68(s32);
extern void func_004E7990(s32, u64, s32);
extern char *func_0045E080(s32);
extern char *func_0045E038(s32);
extern char *func_0011AFC8(char *, char *, s32);
extern void *func_0011A518(void *, s32, s32);
extern void func_00454350(s32);
extern void func_00438C88(void);
extern s32 func_00465C08(void);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_0044ABC0(s32, s32, s32, s32, s32, s32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_004572E0(s32, s32, u64, char *, s32);
extern void func_004576A0(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00469618(Box *, s32, void *, s32, s32, s32, s32, char *, char *, s32);
extern void func_00448D98(void);

extern State D_00239660;
extern s32 D_0021EDC8;
extern s32 D_0021EDD4;
extern s32 D_001D3F40[];
extern u8 D_002213E0;
extern u8 D_0021FB94;
extern u8 D_0021EE18;
extern u8 D_0021EE19;
extern char D_0021ED40[];
extern char D_0021ED48[];
extern char D_0021ED58[];
extern f32 D_00221EA0;
extern s32 D_00221E9C;
char *D_0021ED10 = 0;
char *D_0021ED14 = 0;
char *D_0021ED18 = 0;
u8 D_0021ED1C = 0;

/* Draws the overlay of the current mode: message boxes with their button prompts, the yes or no prompt and the
   progress messages. Draws nothing while the blank-frame counter runs. The widescreen test adds nothing to the box
   height either way; the disc still loads the flag for it. */
void func_00459C00(void)
{
    char text_buffer[0x200];
    Box box;
    Box message_box;
    Box choice_box;
    char progress_text[0x100];
    Box *box_ptr;

    if (D_00239660.f7E == 0 && D_0021EDC8 == 0) {
        func_00449BF8(0, 0, 0, 0x30);
    }
    if (D_00239660.f7C != 0) {
        return;
    }
    func_00448C68(0);
    func_004E7990(0x42, 0x8000000044UL, 0);
    func_004E7990(0x47, 0x5360B, 0);
    switch (D_00239660.f40) {
    case 4: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 id;
        char *prompt;
        if (D_00239660.f5C <= 0) break;
        func_0011AFC8((char *)s, func_0045E080(0x194), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        id = D_00239660.f44 ? 0 : 0x2F12;
        func_0011A518(&message_box, 0, 0x1C);
        message_box.f2 = D_001D3F40[1];
        message_box.f4 = 0x4C;
        message_box.f6 = 0x1B4;
        message_box.f8 = 0x100;
        message_box.fA = 0x68;
        message_box.f10 = 0x10;
        message_box.f12 = 1;
        box = message_box;
        prompt = id ? func_0045E080(id) : 0;
        func_00454350(0);
        func_00469618(&box, 0x80D6CBBE, p, 1, 1, -1, 0, prompt, 0, 0);
        break;
    }
    case 5: {
        char *t;
        s32 id;
        char *prompt;
        if (D_00239660.f5C <= 0) break;
        t = func_0045E080(D_00239660.f80 ? 0x1B3 : 0x1B2);
        id = D_00239660.f44 ? 0 : 0x2F12;
        func_0011A518(&choice_box, 0, 0x1C);
        choice_box.f2 = D_001D3F40[1];
        choice_box.f4 = 0x4C;
        choice_box.f6 = 0x1B4;
        choice_box.f8 = 0x100;
        choice_box.fA = 0x68;
        choice_box.f10 = 0x10;
        choice_box.f12 = 1;
        box = choice_box;
        prompt = id ? func_0045E080(id) : 0;
        func_00454350(0);
        func_00469618(&box, 0x80D6CBBE, t, 1, 1, -1, 0, prompt, 0, 0);
        break;
    }
    case 1: {
        s32 ok, prompt_id, second_prompt_id;
        char *text;
        char *first_prompt;
        char *second_prompt;
        ok = 1;
        if (D_00239660.f5C <= 0) break;
        prompt_id = 0;
        second_prompt_id = 0;
        text = D_0021ED40;
        func_00438C88();
        switch (func_00465C08()) {
        case 8:
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = func_0045E080(0x1A3);
            break;
        case 14:
            if (D_002213E0) {
                if (D_0021EDD4 == 0) {
                    text = func_0045E080(0x195);
                }
                prompt_id = D_0021EDD4 == 1 ? 0x11E8 : 0x197;
                break;
            }
        case 15:
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = func_0045E080(0x19F);
            break;
        case 31:
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            if (D_0021EDD4 == 1) {
                text = func_0045E080(0x11E9);
            } else {
                text = func_0045E080(0x1A8);
            }
            break;
        case 12:
            text = func_0045E080(0x1AF);
            break;
        case 9: case 10:
            text = func_0045E080(0x1AD);
            break;
        case 16: case 17:
            text = func_0045E080(0x1AE);
            break;
        case 25: case 29:
            if (D_0021EDD4 == 0) {
                text = func_0045E080(0x1AB);
            }
            if (D_0021FB94) {
                text = func_0045E038(0x1EBB);
            } else {
                text = func_0045E080(0x1AB);
            }
            break;
        case 23: case 30:
            text = func_0045E080(0x1AC);
            break;
        case 19:
            prompt_id = 0x2F12;
            text = func_0045E080(0x1B0);
            break;
        case 20:
            prompt_id = 0x2F12;
            text = func_0045E080(0x1B2);
            break;
        case 3:
            text = func_0045E080(0x194);
            prompt_id = D_00239660.f44 ? 0 : 0x2F12;
            break;
        case 21:
            if (D_002213E0) {
                text = func_0045E080(0x195);
                prompt_id = 0x11E8;
                if (D_0021EDD4 == 0) prompt_id = 0x197;
                break;
            }
            if (D_0021EE18) {
                char *fmt = D_0021ED48;
                text = func_0045E080(0x198);
                prompt_id = 0x8E2;
                second_prompt_id = 0x8DF;
                func_0011D920(text_buffer, fmt, text, 1, 1, func_0045E080(0x19A));
                text = text_buffer;
                break;
            } else if (D_0021EDD4 == 0) {
                char *fmt = D_0021ED48;
                text = func_0045E080(0x198);
                prompt_id = 0x8E2;
                func_0011D920(text_buffer, fmt, text, 1, 1, func_0045E080(0x19A));
                text = text_buffer;
                break;
            } else {
                text = func_0045E080(0x198);
                prompt_id = 0x11E8;
                break;
            }
        case 24:
            if (D_0021EDD4 == 0) {
                text = func_0045E080(0x1B3);
            } else if (D_0021FB94) {
                text = func_0045E080(0x2EE4);
            } else {
                text = func_0045E080(0x1B2);
            }
            prompt_id = 0x2F12;
            break;
        case 22:
            prompt_id = 0x2F12;
            text = func_0045E080(0x1B1);
            break;
        case 27: {
            char *fmt = D_0021ED48;
            text = func_0045E080(0x1A1);
            prompt_id = 0x8E2;
            second_prompt_id = 0x8DF;
            func_0011D920(text_buffer, fmt, text, 1, 1, func_0045E080(0x11E8));
            text = text_buffer;
            break;
        }
        case 26:
            prompt_id = 0x8E2;
            second_prompt_id = 0x8DF;
            text = func_0045E080(0x1A5);
            break;
        case 4: case 5: case 6:
            if (D_0021EE18 && !D_002213E0) {
                prompt_id = 0x8E2;
                second_prompt_id = 0x8DF;
                text = func_0045E080(0x19B);
                break;
            }
            if (D_0021EE19) {
                prompt_id = 0x8E2;
                text = func_0045E080(0x19B);
                break;
            }
            if (D_002213E0) {
                text = func_0045E080(0x195);
                prompt_id = 0x11E8;
                if (D_0021EDD4 == 0) prompt_id = 0x197;
                break;
            }
            prompt_id = 0x197;
            text = func_0045E080(0x19D);
            if (D_0021EDD4) {
                prompt_id = 0x254;
                second_prompt_id = 0x194A;
            }
            break;
        case 7:
            text = func_0045E080(0x195);
            prompt_id = 0x11E8;
            if (D_0021EDD4 == 0) prompt_id = 0x197;
            break;
        default:
            ok = 0;
            break;
        }
        if (!ok) break;
        func_0011A518(&message_box, 0, 0x1C);
        message_box.f2 = D_001D3F40[1];
        message_box.f4 = 0x4C;
        message_box.f6 = 0x1B4;
        message_box.f8 = 0x100;
        message_box.fA = 0x68;
        message_box.f10 = 0x10;
        message_box.f12 = 1;
        box = message_box;
        first_prompt = prompt_id ? func_0045E080(prompt_id) : 0;
        second_prompt = second_prompt_id ? func_0045E080(second_prompt_id) : 0;
        func_00454350(0);
        func_00469618(&box, 0x80D6CBBE, text, 1, 1, -1, 0, first_prompt, second_prompt, 0);
        break;
    }
    case 3: {
        f32 t;
        s32 col;
        s32 color;
        t = 1.0f - (f32)D_00239660.f44 / 30.0f;
        func_0044ABC0(0x64, 0x12C, 0x60, 0x1A0, (s32)(t * 80.0f), 0x40404);
        color = func_00453C68(0x20FFFF, 0x8020FFFF, t);
        switch (D_00239660.f58) {
        case 0:
        case 1:
            col = color;
            func_004572E0(0xCA, 0x118, col, func_0045E080(0x8E2), -1);
            func_004572E0(0x135, 0x118, col, func_0045E080(0x8DF), -1);
            break;
        case 2:
            col = color;
            func_004572E0(0xCA, 0x118, col, func_0045E080(0x8E2), -1);
            func_004572E0(0x135, 0x118, col, func_0045E080(0x8DF), -1);
            break;
        case 3:
            col = color;
            func_004572E0(0x100, 0x118, col, func_0045E080(0x2F12), -1);
            break;
        }
        break;
    }
    case 8: {
        s32 v;
        Box *screen_box;
        char *a, *b, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(D_00221EA0 * 100.0f + 0.5f + (D_00221E9C == 1 ? z0 : z1)); }
        screen_box = &box;
        func_004576A0(screen_box, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = D_0021ED10) == 0) a = func_0045E080(0x8E2);
        if ((b = D_0021ED14) == 0) b = func_0045E080(0x8DF);
        if ((c = D_0021ED18) == 0) c = func_0045E080(0x17C);
        func_00454350(0);
        func_00469618(screen_box, 0x80F0F0F0, c, 1, 1, -1, 0, a, b, D_0021ED1C);
        break;
    }
    case 9: {
        s32 v;
        char *a, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(D_00221EA0 * 100.0f + 0.5f + (D_00221E9C == 1 ? z0 : z1)); }
        box_ptr = &box;
        func_004576A0(box_ptr, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = D_0021ED10) == 0) a = func_0045E080(0x8E2);
        if ((c = D_0021ED18) == 0) c = func_0045E080(0x17C);
        func_00454350(0);
        func_00469618(box_ptr, 0x80F0F0F0, c, 1, 1, -1, 0, a, 0, D_0021ED1C);
        break;
    }
    case 10: {
        s32 v;
        char *left, *right;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(D_00221EA0 * 100.0f + 0.5f + (D_00221E9C == 1 ? z0 : z1)); }
        func_004576A0(&box, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        switch (D_00239660.f58) {
        case 0:
            break;
        case 1: {
            left = func_0045E080(0x2F12);
            right = func_0045E080(0x8C1);
            func_0011D920(progress_text, func_0045E080(0x50A), 0xF);
            func_00454350(0);
            func_00469618(&box, 0x80D6CBBE, progress_text, 1, 1, -1, 0, left, right, 0);
            break;
        }
        case 2:
            break;
        case 3: {
            char *t1, *first_prompt, *second_prompt;
            char *fmt = D_0021ED58;
            char *text = progress_text;
            D_00239660.f60 = D_00239660.f5C / 60 + 1;
            t1 = func_0045E080(0x511);
            first_prompt = func_0045E080(0x512);
            second_prompt = func_0045E080(0x513);
            func_0011D920(text, fmt, t1, first_prompt, D_00239660.f60, second_prompt);
            left = func_0045E080(0x8E3);
            right = func_0045E080(0x8DF);
            func_00454350(0);
            func_00469618(&box, 0x80D6CBBE, text, 1, 1, -1, 0, left, right, 0);
            break;
        }
        }
        break;
    }
    case 2: case 6: case 7:
        break;
    }
    func_00448D98();
}
