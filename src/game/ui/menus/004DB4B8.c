#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[0x10];
    u8 f10;
} Clip;

typedef struct {
    u8 pad00[0x48];
    Clip *f48[1];
} Info;

typedef struct {
    u8 pad00[0x23];
    u8 f23;
    Info *f24;
    u8 pad28[0x4C];
    u16 f74;
} Model;

typedef struct {
    u8 pad0000[0x13A8];
    f32 f13A8;
    s32 f13AC;
    u8 pad13B0[0x10];
    s32 f13C0[4];
    s32 f13D0;
    s32 f13D4;
    s32 f13D8;
    s32 f13DC;
    u8 f13E0;
} State;

extern State D_00321B98;
extern u8 D_00171D38[];
extern s16 D_00171B52[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern void func_0046D668(void);
extern void func_0046D6A8(s32, s32, s32, s32);
extern Model *func_0046D708(s32, s32, const vu0_q *);
extern void moby_start_anim_blend(void *, void *, s32, f32, s32);
extern void func_0047EB60(Model *, s32);
extern void func_0046E728(Model *);
extern void moby_update_pose(Model *);
extern void moby_update_bounds(Model *);
extern void func_00461E90(Model *);
extern void func_00461E48(s32);

/* Sets up the view and the menu's model, in the place for a normal or a wide screen, and in one state a second model. */
void func_004DB4B8(void) {
    vu0_q place, xy, zw;
    Model *model;
    s32 track;

    D_00321B98.f13C0[0] = 0;
    D_00321B98.f13C0[1] = 1;
    D_00321B98.f13C0[2] = 2;
    D_00321B98.f13D8 = 3;
    D_00321B98.f13DC = 10;
    D_00321B98.f13D4 = 0;
    D_00321B98.f13E0 = 0;
    func_0046D668();
    func_0046D6A8(0x19, 0xC5, 0x32, 0x16B);
    zw = vu0_pair_const_q(0xBF19999A, 0);
    place = vu0_join(vu0_pair_const_q(0xC0000000, 0), zw);
    if (D_00171D38[0xB3] != 0) {
        vu0_q x = vu0_pair_const_q(0xC0266666, 0);

        place = vu0_join(x, vu0_pair_const_q(0xBF266666, 0));
    }
    model = func_0046D708(0, 0x23F7, &place);
    track = D_00321B98.f13C0[D_00321B98.f13D4];
    moby_start_anim_blend(model, model->f24->f48[track], track, 0.0f, 0);
    D_00321B98.f13D0 = model->f24->f48[track]->f10;
    model->f23 = 0x80;
    model->f74 |= 0x1003;
    func_0047EB60(model, 1);
    func_0046E728(model);
    moby_update_pose(model);
    moby_update_bounds(model);
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        vu0_q second;
        const vu0_q *at = &second;

        f32 up = 1.0f;

        xy = vu0_xy_mixed(-2.0f, up);
        second = vu0_join(xy, zw);
        if (D_00171D38[0xB3] != 0) {
            vu0_q x = vu0_xy_mixed(-2.6f, up);

            second = vu0_join(x, vu0_pair_const_q(0xBF266666, 0));
        }
        model = func_0046D708(1, 0x23F7, at);
        func_00461E90(model);
        func_00461E48(D_00171B52[0]);
        model->f74 |= 0x1003;
        moby_start_anim_blend(model, model->f24->f48[D_00321B98.f13D4], D_00321B98.f13D4, 0.0f, 0);
        func_0047EB60(model, 0);
        model->f23 = 0;
        func_0046E728(model);
        moby_update_pose(model);
        moby_update_bounds(model);
        D_00321B98.f13A8 = 0.1f;
        D_00321B98.f13AC = 10;
    }
}
