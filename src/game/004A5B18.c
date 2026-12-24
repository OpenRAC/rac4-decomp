/* cflags: @divpad -ffast-math */
#include "common.h"

typedef struct State {
    f32 power;
    f32 power_shown;
    f32 power_limit;
    f32 health;
    f32 health_shown;
    f32 health_limit;
    u8 pad18[8];
    f32 f20;
    u8 pad24[4];
    u8 riding;
    u8 pad29[3];
    f32 slide;
    char text[8];
    s32 health_flash;
    s32 power_flash;
    u8 pad40[0x10];
} State;

typedef struct Vehicle {
    u8 pad0[0x324];
    s32 *kind;
} Vehicle;

typedef struct Player {
    u8 pad0[0x2EF4];
    Vehicle *vehicle;
} Player;

extern State D_00307F68[];
extern s32 D_0021EDD4;
extern char D_0021F6B8[];
extern s32 D_00221628;
extern s32 D_00221630;
extern s32 D_003D16E8[];

extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_00453C68(s32, s32, f32);
extern f32 func_00475710(f32, f32, f32);
extern void func_00497AE0(s32, s32, f32, f32, s32);
extern s32 func_00498918(s32, s32);
extern s32 func_004989C0(s32, s32);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_00504238(s32, f32, f32);
extern s32 func_00505328(s32, u32);
extern s32 func_005054F8(u32, s32);
extern s32 func_00505B20(void);
extern Player *func_00510BE8(s32);

/* Draws the health and power bars of the player: slides the two panels, writes the health and sets both ends of the bar that is shown. */
void func_004A5B18(void) {
    s32 index = func_00505B20();
    State *state = &D_00307F68[index];
    Player *player = func_00510BE8(index);
    s32 color;
    s32 part;
    f32 now;
    f32 shown;

    part = D_00221628;
    func_00504238(part, 0.5f, func_00475710(state->slide, 0.0f, 0.6f) * -0.14423077f + 0.5f);
    part = D_00221630;
    func_00504238(part, 0.5f, (1.0f - func_00475710(state->slide, 0.4f, 1.0f)) * -0.14423077f + 0.5f);
    if (state->riding) {
        func_005054F8(func_004A1A60(&D_00221630, 9), D_003D16E8[*player->vehicle->kind]);
    }
    if (D_0021EDD4 != 1) {
        part = func_004A1A60(&D_00221628, 9);
        func_00497AE0(part, func_004A1A60(&D_00221628, 0xA), state->f20, 0.0f, 0);
        func_0011D920(state->text, D_0021F6B8, state->health_limit >= 100.0f ? 3 : 2, (s32)state->health, (s32)state->health_limit);
    }
    if (state->riding) {
        now = state->power / state->power_limit;
        shown = state->power_shown / state->power_limit;
        color = func_00498918(4, 1);
        color = func_00453C68(color, 0x80FFFFFF, func_00475710((f32)state->power_flash, 15.0f, 30.0f));
        func_00505328(func_004A1A60(&D_00221630, 7), color);
        func_00497AE0(func_004A1A60(&D_00221630, 6), func_004A1A60(&D_00221630, 8), shown < now ? shown : now, 0.0f, 0);
        part = func_004A1A60(&D_00221630, 6);
        func_00497AE0(part, func_004A1A60(&D_00221630, 7), shown > now ? shown : now, 0.0f, 0);
    } else {
        now = state->health / state->health_limit;
        shown = state->health_shown / state->health_limit;
        color = func_004989C0(index, 1);
        color = func_00453C68(color, 0x80FFFFFF, func_00475710((f32)state->health_flash, 15.0f, 30.0f));
        func_00505328(func_004A1A60(&D_00221628, 7), color);
        func_00497AE0(func_004A1A60(&D_00221628, 6), func_004A1A60(&D_00221628, 8), shown < now ? shown : now, 0.0f, 0);
        part = func_004A1A60(&D_00221628, 6);
        func_00497AE0(part, func_004A1A60(&D_00221628, 7), shown > now ? shown : now, 0.0f, 0);
    }
}
