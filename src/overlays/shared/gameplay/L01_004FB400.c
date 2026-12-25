/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0_axis.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    vu0_q position;
    vu0_q turn;
    vu0_q rows[2];
} Limb;

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Shape;

typedef struct {
    u8 pad00[0x24];
    Shape *shape;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    s16 f32;
    u16 f34;
    u16 f36;
    u8 pad38[0x28];
    s32 f60;
    u8 pad64[0xC];
    f32 scale;
    u8 pad74[0x4A];
    u8 fBE;
    u8 padBF[0x39];
    f32 fF8;
} Moby;

typedef struct {
    u8 pad000[0x50];
    f32 f50;
    s32 f54;
    u8 f58;
    u8 f59;
    u8 f5A;
    u8 pad05B[9];
    f32 f64;
    u8 pad068[0x24];
    u8 f8C;
    u8 pad08D[0x10B];
    f32 f198;
    s32 f19C;
    u8 pad1A0[4];
    s32 f1A4;
    u8 pad1A8[0xD];
    u8 f1B5;
    u8 pad1B6[0x1E];
    s32 f1D4;
    u8 pad1D8[0x14];
    s32 f1EC;
    u8 pad1F0[0x35];
    u8 f225;
    u8 pad226[2];
    f32 f228;
    f32 f22C;
    f32 f230;
    union {
        f32 value;
        s32 word;
    } f234;
    f32 f238;
    f32 f23C;
    f32 f240;
    f32 f244;
    f32 f248;
    f32 f24C;
    f32 f250;
    u8 pad254[4];
    f32 f258;
    f32 f25C;
    f32 f260;
    f32 f264;
    s32 f268;
    u8 pad26C[8];
    f32 f274;
    u8 f278[6];
    u8 f27E;
    u8 pad27F;
    u8 f280;
    u8 pad281[0x3F];
    Limb f2C0[2];
    Limb f340[2];
    Limb f3C0;
} Vars;

/* The bones of the two pairs of limbs. */
s32 D_00222590[2] = {0, 2};
s32 D_00222598[2] = {1, 3};
extern s32 level_shot_color;

extern void func_0046C718(Moby *, s32, Limb *);
extern void moby_set_state(Moby *, s32, s32);
extern void func_0047BC38(Moby *, s32);
extern s32 func_L00_006F5670(s32);
extern void func_L01_004FB2A8(void);

/* Clears count + 1 bytes, the last one first. */
static __inline__ void clear_back(u8 *p, s32 i) {
    p += i;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
}
/* Sets a gun turret up: its size, its default strengths where the level gives none, and its two pairs of limbs and its head. */
s32 func_L01_004FB400(Moby *moby, Vars *vars) {
    s32 i;
    f32 angle;
    u8 *flags;
    Limb *head;

    func_L01_004FB2A8();
    if (moby->f30 < 9) {
        moby->f30 = 0x88;
    }
    if (moby->f32 < 9) {
        moby->f32 = 0x80;
    }
    vars->f198 = 36.0f;
    vars->f19C = 4;
    moby->f36 |= 0x10;
    moby->scale = moby->shape->scale;
    moby->f34 |= 0x5120;
    if (vars->f54 >= 2) {
        vars->f50 = vars->f54;
    } else {
        vars->f54 = 400;
        vars->f50 = 400.0f;
    }
    if (vars->f58 < 2) {
        vars->f58 = 4;
    }
    if (vars->f59 < 2) {
        vars->f59 = 4;
    }
    if (vars->f5A < 2) {
        vars->f5A = 15;
    }
    vars->f64 = 0.95f;
    vars->f1A4 = 0;
    vars->f1B5 = 0;
    vars->f1D4 = 0;
    vars->f8C = 3;
    vars->f1EC = 6;
    func_0047BC38(moby, 8);
    moby->fBE &= 0xE7;
    moby->f60 = func_L00_006F5670(level_shot_color);
    vars->f234.word = 0;
    vars->f22C = moby->fF8;
    vars->f230 = 0;
    vars->f238 = 0;
    vars->f23C = 0;
    vars->f240 = 0;
    angle = vars->f234.value;
    for (i = 0; i < 2; i++) {
        func_0046C718(moby, D_00222590[i], &vars->f2C0[i]);
        vars->f2C0[i].turn = vu0_axis_quat_half(1, angle);
        func_0046C718(moby, D_00222598[i], &vars->f340[i]);
        flags = vars->f278;
        head = &vars->f3C0;
    }
    vars->f225 = 0;
    vars->f244 = 0.0f;
    vars->f248 = 0.0f;
    vars->f24C = 0.0f;
    vars->f250 = 0.0f;
    vars->f258 = moby->fF8;
    vars->f25C = 0.0f;
    vars->f260 = 0.0f;
    vars->f264 = 0.0f;
    clear_back(flags, 5);
    vars->f27E = 0;
    vars->f268 = 0xFF;
    func_0046C718(moby, 10, head);
    vars->f280 = 0;
    vars->f228 = 0.0f;
    vars->f274 = 0.0f;
    moby_set_state(moby, 1, -1);
    return 1;
}
