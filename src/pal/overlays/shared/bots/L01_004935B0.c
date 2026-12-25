#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad000[0x50];
    u128 f50;
    u8 pad060[0x6C - 0x60];
    u16 f6C;
    u8 pad06E[0x123 - 0x6E];
    u8 f123;
    u8 pad124[0x350 - 0x124];
    u8 f350;
} Data004935B0;

typedef struct {
    u8 pad00[0xAC];
    Data004935B0 *fAC;
} Obj004935B0;

extern f32 func_0046C940(void *);
extern void func_L01_005AB390(u8 *arg0, u128 arg1);
extern s32 func_00480F40(void *);
extern s32 anim_passed_frame_mp(u8 *moby, f32 value);
extern int func_L01_00597190(float x, float y, float z, void *object, int bone, int mode, int first, int second, int third);
extern s32 func_00481A48(void *object, s32 mode, s32 temporary);
extern s32 moby_start_action(s32 a, s32 lvl, void (*cb)(s32, s32), s32 fa, s32 fc, s32 fb, f32 f);

/* State 1: distance-gated calls on obj (below 27 / above 39) with the 0xAC data fields; state 4: `moby_start_action` slot 6. Returns 1. */
s32 func_L01_004935B0(Obj004935B0 *obj, s32 state)
{
    Data004935B0 *data = obj->fAC;

    switch (state) {
    case 1:
        if (func_0046C940(obj) < 27.0f) {
            func_L01_005AB390((u8 *)obj, data->f50);
        } else {
            func_00480F40(obj);
        }
        if (anim_passed_frame_mp((u8 *)obj, 27.0f) != 0) {
            func_L01_00597190(0.5f, (f32)data->f350, 1.0f, obj, 0, (data->f6C & 0x1000) ? 0x800 : 1, 0, 1, 0);
        } else if (func_0046C940(obj) > 39.0f) {
            func_00481A48(obj, data->f123, 0);
        }
        break;
    case 4:
        moby_start_action((s32)obj, 6, NULL, 0, 0, 0, 0.0f);
        break;
    }
    return 1;
}
