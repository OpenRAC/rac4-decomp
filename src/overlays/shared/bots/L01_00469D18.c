/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x9C];
    s32 f9C;
    u8 padA0[0x400];
    u128 f4A0;
    u8 pad4B0[0x55];
    u8 f505;
} Inner469D18;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0x14];
    u16 f34;
    u8 pad36[0x76];
    Inner469D18 *fAC;
    u8 padB0[0x40];
    u128 fF0;
} Arg469D18;

typedef struct {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    union {
        u8 b;
        s32 i;
    } fC;
    u128 f10;
} Msg469D18;

void func_L01_00468D48(Arg469D18 *);
void func_L01_004696B0(Arg469D18 *);
void func_L01_00469AF8(void);
void func_L01_005ABD28(Arg469D18 *, f32, f32);
s32 moby_start_action(Arg469D18 *, s32, void (*)(void), s32, s32, s32, f32);
void moby_set_state(Arg469D18 *, s32, s32);
void func_L01_005B0B70(Arg469D18 *, s32, s32, s32, s32, s32, s32, s32, s32);

/* Handles a message sent to a bot: 0 and 1 launch it with the given per-second speeds, 2 sets a
   new goal, 5 places it at a position and rotation. */
void func_L01_00469D18(Arg469D18 *moby, s32 message, Msg469D18 *data) {
    Inner469D18 *vars = moby->fAC;
    func_L01_00468D48(moby);
    switch (message) {
        case 1:
            if (data->fC.b != 0) {
                func_L01_004696B0(moby);
            }
            func_L01_005ABD28(moby, data->f0 * 0.016666668f, data->f4 * 0.016666668f);
            moby_start_action(moby, 0xD, func_L01_00469AF8, 0, 0, 0, 8.5f);
            moby_set_state(moby, 1, 1);
            break;
        case 0:
            func_L01_005ABD28(moby, data->f0 * 0.016666668f, data->f4 * 0.016666668f);
            moby_start_action(moby, 0xD, func_L01_00469AF8, 0, 0, 0, 8.5f);
            vars->f9C = data->fC.i;
            moby_set_state(moby, 1, 1);
            break;
        case 2:
            vars->f4A0 = *(u128 *)data;
            moby_set_state(moby, 10, 4);
            break;
        case 5:
            moby->f10 = *(u128 *)data;
            moby->fF0 = data->f10;
            moby->f34 = (moby->f34 & 0xFF7F) | 0x800;
            vars->f505 = 1;
            func_L01_005B0B70(moby, 0x1A, 7, 4, -1, 0xFFFF, 0xFFFF, -1, -1);
            moby_set_state(moby, 2, -1);
            break;
    }
}
