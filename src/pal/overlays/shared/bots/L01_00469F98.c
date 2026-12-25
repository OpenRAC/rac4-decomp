/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad000[0x23];
    u8 f23;
    u8 pad024[0x12];
    u16 f36;
    u8 pad038[0x74];
    u8 *vars;
    u8 padB0[0x10];
    vu0_q fC0;
    vu0_q fD0;
} Moby;

extern s32 func_L01_0046B070(void *);
extern s32 moby_motion_update(void *);
extern void func_L01_0046AFD8(void *, s32);
extern s32 func_L01_005767F8(void *, void *, s32);
extern f32 func_L01_00598DF8(s32 *, s32, s32);
extern void func_00470970(void *, u32, u64, u64, u64);

// Ticks the bot's fade-out timer, scaling its orientation and lighting as it goes.
void func_L01_00469F98(Moby *moby) {
    u8 *vars;
    s32 timer;

    if (func_L01_0046B070(moby) == 0) {
        vars = moby->vars;
        moby_motion_update(moby);
        if (vars[0x482] == 0) {
            func_L01_005767F8(func_L01_0046AFD8, moby, 0);
        }
        if (vars[0x505] != 0) {
            timer = vars[0x505];
            func_L01_00598DF8(&timer, 0xFF, 4);
            if ((vars[0x505] = *(u8 *)&timer) < 0xFF) {
                vu0_q s = vu0_float_x((f32)timer / 255.0f);
                moby->fC0 = vu0_scale_xyz(moby->fC0, s);
                moby->fD0 = vu0_scale_xyz(moby->fD0, s);
            }
            func_00470970(moby, 0xFF209010, 15, 15, 0);
            moby->f23 = 0x46 - (timer >> 3);
            moby->f36 |= 8;
        }
    }
}
