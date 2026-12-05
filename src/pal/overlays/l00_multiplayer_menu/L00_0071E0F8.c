#include "common.h"

typedef struct Type1 {
    u8 pad00[4];
    u8 f4;
    u8 pad05[3];
    s32 f8;
} Type1;

typedef struct Type2 {
    u8 pad00[0x118];
    s32 f118;
} Type2;

extern char D_L00_00220DB0[];
extern char D_L00_003B1860[];
extern s32 func_0011AB04(const char *);
extern const char *func_0045E850(s32);
extern void func_L00_005C1758(s32, s32, s32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, s32, f32);

void func_L00_0071E0F8(Type2 *menu, Type1 *state, const char *text) {
    s32 text_id;
    const char *prepared;

    if (state->f8 != 2) {
        prepared = text;
        goto choose;
    }
    {
        s32 length = func_0011AB04(text);
        char *buffer = D_L00_003B1860;

        if (length >= 0x400) {
            length = 0x3FF;
        }

        func_L00_005C1758((s32)buffer, (s32)text, length);
        prepared = buffer;
    }

choose:
    switch (state->f4) {
        case 1:
            text_id = 0x1B91;
            break;
        case 2:
            text_id = 0x1B92;
            break;
        case 3:
            text_id = 0x1B93;
            break;
        default:
            goto render;
    }
    prepared = func_0045E850(text_id);

render:
    func_L00_00719A28(menu, (s32)D_L00_00220DB0, (s32)prepared, 4, 0, 1, 0, 1.0f);
    if (state->f4 >= 2) {
        menu->f118 = 0x1F;
    }
}
