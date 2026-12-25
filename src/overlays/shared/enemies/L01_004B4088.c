/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x9C];
    s32 f9C;
    u8 padA0[0x580];
    u128 goal;
    u8 pad630[0x56];
    u8 spawn_fade;
} Inner4B4088;

typedef struct {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[0x14];
    u16 mode_flags;
    u8 pad36[0x76];
    Inner4B4088 *vars;
    u8 padB0[0x40];
    u128 rotation;
} Arg4B4088;

typedef struct {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    union {
        u8 b;
        s32 i;
    } fC;
    u128 f10;
} Msg4B4088;

void func_L01_004B2D40(Arg4B4088 *);
void func_L01_004B3CC8(Arg4B4088 *);
void func_L01_004B3DC0(void);
void func_L01_004B3F20(void);
void func_L01_005ABD28(Arg4B4088 *, f32, f32);
s32 moby_start_action(Arg4B4088 *, s32, void (*)(void), s32, s32, s32, f32);
void moby_set_state(Arg4B4088 *, s32, s32);
void func_L01_005B0B70(Arg4B4088 *, s32, s32, s32, s32, s32, s32, s32, s32);

/* Handles an order sent to a trooper, after resetting it: 0 and 1 launch it with a velocity, 2
   sends it to a point, 3 plays action 10, 5 places it at a position and rotation and fades it
   in. */
void func_L01_004B4088(Arg4B4088 *moby, s32 command, Msg4B4088 *params) {
    Inner4B4088 *vars = moby->vars;
    func_L01_004B2D40(moby);
    switch (command) {
        case 1:
            if (params->fC.b != 0) {
                func_L01_004B3CC8(moby);
            }
            func_L01_005ABD28(moby, params->f0 * 0.016666668f, params->f4 * 0.016666668f);
            moby_start_action(moby, 3, func_L01_004B3DC0, 0, 0, 0, 0.0f);
            moby_set_state(moby, 1, 1);
            break;
        case 0:
            func_L01_005ABD28(moby, params->f0 * 0.016666668f, params->f4 * 0.016666668f);
            moby_start_action(moby, 3, func_L01_004B3DC0, 0, 0, 0, 0.0f);
            vars->f9C = params->fC.i;
            moby_set_state(moby, 1, 1);
            break;
        case 2:
            vars->goal = *(u128 *)params;
            moby_set_state(moby, 0xB, 5);
            break;
        case 3:
            moby_start_action(moby, 0xA, func_L01_004B3F20, 0, 0, 1, 0.0f);
            moby_set_state(moby, 2, 2);
            break;
        case 4:
            break;
        case 5:
            moby->position = *(u128 *)params;
            moby->rotation = params->f10;
            moby->mode_flags = (moby->mode_flags & 0xFF7F) | 0x800;
            vars->spawn_fade = 1;
            func_L01_005B0B70(moby, 0x18, 8, 4, 0x29, 0xFFFF, 0xFFFF, -1, -1);
            moby_set_state(moby, 3, 3);
            break;
    }
}
