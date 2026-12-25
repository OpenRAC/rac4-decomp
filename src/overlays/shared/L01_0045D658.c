/* cflags: -O2 -G8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x9C];
    s32 f9C;
    u8 padA0[0x500];
    u128 f5A0;
    u8 pad5B0[0x6F];
    u8 f61F;
} Inner;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0x14];
    u16 f34;
    u8 pad36[0x76];
    Inner *fAC;
    u8 padB0[0x40];
    u128 fF0;
} Obj;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    union {
        u8 b[4];
        s32 i;
    } fC;
    u128 f10;
} Msg;

extern s32 D_00222B20;
void func_L01_00459978(Obj *);
void func_L01_0045BF60(Obj *);
void func_L01_005AC168(Obj *, u128, f32);
void func_L01_005ABD28(Obj *, f32, f32);
s32 moby_start_action(Obj *, s32, void (*)(void), s32, s32, s32, f32);
void moby_set_state(Obj *, s32, s32);
void func_L01_005B0B70(Obj *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_L01_00550700(u8 *, Obj *, u128 *, u128 *, s32, s32);
void bot_choose_next_state(Obj *);
void func_L01_0045C138(void);

/* Message handler of the moby: starts a jump towards a given point or with given speeds, stores
   a target vector, starts an effect, or places the moby and restarts it. */
void func_L01_0045D658(Obj *moby, u32 message, Msg *data) {
    Inner *pvars = moby->fAC;
    func_L01_00459978(moby);
    switch (message) {
        case 1:
            if (data->fC.b[0] != 0) {
                func_L01_0045BF60(moby);
            }
            if (data->fC.b[1] != 0) {
                func_L01_005AC168(moby, data->f10, data->f8 + vec_z(data->f10) - vu0_lane_z(moby->f10));
            } else {
                func_L01_005ABD28(moby, data->f0 * 0.016666668f, data->f4 * 0.016666668f);
            }
            moby_start_action(moby, 9, func_L01_0045C138, 0, 0, 0, 14.0f);
            moby_set_state(moby, 1, 1);
            break;
        case 0:
            func_L01_005ABD28(moby, data->f0 * 0.016666668f, data->f4 * 0.016666668f);
            moby_start_action(moby, 9, func_L01_0045C138, 0, 0, 0, 14.0f);
            pvars->f9C = data->fC.i;
            moby_set_state(moby, 1, 1);
            break;
        case 2:
            pvars->f5A0 = *(u128 *)data;
            moby_set_state(moby, 0xA, 4);
            break;
        case 4:
            func_L01_00550700((u8 *)&D_00222B20, moby, &moby->f10, &moby->fF0, 0, 0);
            bot_choose_next_state(moby);
            break;
        case 3:
            break;
        case 5:
            moby->f10 = *(u128 *)data;
            moby->fF0 = data->f10;
            moby->f34 = (moby->f34 & 0xFF7F) | 0x800;
            pvars->f61F = 1;
            func_L01_005B0B70(moby, 0x1C, 8, 4, 4, 0xFFFF, 0xFFFF, -1, 9);
            moby_set_state(moby, 2, 2);
            break;
    }
}
