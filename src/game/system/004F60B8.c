#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x74];
    s32 f74;
} Type1;

typedef struct {
    u8 pad0[0x10];
    char f10[0x40];
    u8 f50;
    u8 f51;
} Type2;

extern s32 D_001D3F44[];
extern s32 font_current;
extern Type1 level_load_state;
extern Type2 D_003289E8;
extern void func_00448C68(s32);
extern void func_00448D98(void);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void func_00454350(s32);
extern s32 func_00454780(const char *, s32, f32);
extern void func_00454A70(f32, f32, f32, f32, u64, const char *, s32, s32, s32, u64, f32, f32);
extern void func_004E7990(s32, u64, s32);
extern void func_004F3898(void);

/* Draws the name of the current track in a dark box at the lower left; both fade in from the thirtieth frame on. */
void func_004F60B8(void) {
    s32 font;
    s32 width;
    s32 bottom;
    s32 alpha;
    s32 shade;
    u64 color;
    s32 left;

    func_004F3898();
    if (D_003289E8.f51 != 0 && level_load_state.f74 > 30) {
        font = font_current;
        func_00454350(0);
        width = func_00454780(D_003289E8.f10, -1, 1.2f);
        bottom = D_001D3F44[0];
        left = bottom - 0x5A;
        func_00448C68(1);
        alpha = level_load_state.f74 - 30;
        alpha <<= 1;
        if (alpha > 160) {
            alpha = 160;
        }
        color = (alpha << 24) | 0xC37A33;
        shade = alpha > 64 ? 64 : alpha;
        func_004E7990(0x42, 0x8000000044UL, 0);
        func_004E7990(0x47, 0x33001, 0);
        draw_rounded_box(bottom - 0x5C, bottom - 0x45, 0x56, width + 0x5E, shade, 0);
        func_00454A70(90.0f, left, 1.2f, 1.2f, color, D_003289E8.f10, -1, 0, 0, 0x80000000UL, 0.0f, 0.0f);
        func_00454350(font);
        func_00448D98();
    }
}
