/* cflags: -mvu0-use-vf0-vf3 -fno-gcse */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s32 f44;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    s32 pad54[3];
    u32 f60;
    u32 f64;
    u32 f68;
    s32 f6C;
    s16 f70;
    s16 f72;
    f32 f74;
    s32 pad78[2];
} Trail;

typedef struct {
    vu0_q f0;
    vu0_q pos;
    s32 player;
    s32 f24;
    s32 f28;
    f32 f2C;
    u8 pad30[0x24];
    s32 color;
} Vars;

typedef struct Moby {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[8];
    struct Moby *parent;
    s16 classId;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

extern u8 *D_003660F8[];
extern s32 D_003BDBD8[];
extern u8 D_00247800[];
extern s32 D_00222B50[2];
extern Trail D_003A6320;

extern void func_004EE000(s32);
extern s32 func_L00_005A7230(vu0_q *, s32, Moby *, vu0_q *, f32);
extern void func_004EE150(void);
extern void func_L00_005E8F58(Moby *, vu0_q, u8 *, s32, Moby *, s32, s32, s32, s32, f32, f32, f32);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern s32 func_004E2038(s32, s32, Moby *, s32);
extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 func_00453C68(s32, s32, f32);
extern f32 func_004725D8(f32, f32);
extern void func_004329D8(Trail *, s32);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

/* Blows up a shot: damage, a burst and a trail in the shot's color, and three to seven pieces
 * thrown away from the ground. */
void func_L01_0042AD00(Moby *moby) {
    Trail trail;
    vu0_q velocity;
    vu0_q forward;
    vu0_q up;
    Vars *vars = moby->vars;
    s32 hit;
    s32 count;
    s32 i;
    vu0_q *pos = &vars->pos;
    s32 player = vars->player;

    if (player >= 0 && D_003660F8[player] != NULL) {
        player = *(s32 *)(D_003660F8[player] + 0x2F14);
    } else {
        player = -1;
    }
    func_004EE000(player);
    hit = func_L00_005A7230(pos, 0x1000, moby, NULL, 4.0f);
    func_004EE150();
    func_L00_005E8F58(moby, vars->pos, D_00247800, hit, moby->parent, vars->f28, 3, 3, vars->f24, vars->f2C, 2.0f,
                      2.0f);
    up = func_0047ACC0(vars->pos, 1);
    *(&forward) = moby->basis[0];
    if (moby->parent->classId == 0x2064) {
        func_004E2038(0xB, 0, moby, 0x2064);
    }
    if (vars->color == -1) {
        func_0041B500(vars->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 2, 0.55f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800,
                      0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0,
                      0, *(vu0_q *)D_00222B50);
    } else {
        s32 full = D_003BDBD8[vars->color];
        s32 c2 = func_00453C68(full, 0x808080, 0.2f);
        s32 c4 = func_00453C68(D_003BDBD8[vars->color], 0x808080, 0.4f);
        s32 c6 = func_00453C68(D_003BDBD8[vars->color], 0x808080, 0.6f);
        s32 c8 = func_00453C68(D_003BDBD8[vars->color], 0x808080, 0.8f);

        func_0041B500(vars->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 0, 0.55f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0,
                      c4, c2, c8, full, c6, c6, c6 | 0x7F000000, 0, 0, 0, 0, 0, *(vu0_q *)D_00222B50);
    }
    trail = D_003A6320;
    trail.f38 = func_004725D8(0.4f, 1.0f);
    trail.f34 = 1.0f;
    trail.f74 = 1.4f;
    trail.f20 = up;
    trail.f30 = 10.0f;
    trail.f42 = 0x23;
    trail.f40 = 0x2D;
    trail.f70 = 2;
    trail.f4C = 0.45f;
    trail.f48 = 0x28;
    trail.f3E = 0xA;
    trail.f4A = 0xF;
    trail.f3C = 0xF;
    trail.f50 = 2.0f;
    if (vars->color == -1) {
        trail.f60 = 0x807F1010;
        trail.f64 = 0x80FF4040;
        trail.f68 = 0x80FF3030;
    } else {
        u32 c = func_00453C68(D_003BDBD8[vars->color], 0x808080, 0.3f) | 0x7F000000;

        trail.f60 = c;
        trail.f68 = c;
        trail.f64 = c;
    }
    trail.f0 = vars->pos;
    func_004329D8(&trail, 5);
    count = func_00472590(3, 7);
    for (i = 0; i < count; i++) {
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = vu0_scale_xyz(forward, vu0_lit_x(0.002777778f));
        a = *(vu0_q *)(basis + 0x20);
        velocity = vu0_scale_xyz(a, vu0_float_x(func_004725D8(3.0f, 7.0f) * 0.016666668f));
        b = *(vu0_q *)(basis + 0x10);
        velocity = vu0_scale_xyz(b, vu0_float_x(func_004725D8(5.0f, -5.0f) * 0.016666668f));
        velocity = vu0_scale_xyz(up, vu0_lit_x(0.083333336f));
        mode = func_00472560(3) ? 0 : 2;
        piece = func_00414308(&vars->pos, &velocity, func_00472590(0x78, 0x96), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= func_004725D8(0.75f, 1.25f);
        }
    }
}
