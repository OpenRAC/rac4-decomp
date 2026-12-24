/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    u8 p10[0x10];
    vu0_q f20;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    u8 p44[4];
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    u8 p54[0xC];
    u32 f60;
    u32 f64;
    u32 f68;
    u8 p6C[4];
    s16 f70;
    u8 p72[2];
    f32 f74;
    u8 p78[8];
} Trail;

typedef struct {
    u8 p0[0x10];
    vu0_q f10;
    u8 p20[0x31 - 0x20];
    u8 f31;
    u8 p32[2];
    u16 f34;
    u8 p36[0x98 - 0x36];
    s32 f98;
    u8 p9C[0xBC - 0x9C];
    u16 fBC;
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    f32 f14;
} Vars;

typedef struct {
    vu0_q direction;
    Moby *moby;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 cls;
    f32 damage;
    s32 f20;
} Record;

typedef struct {
    u8 p0[0x2F14];
    s32 f2F14;
} Player;

extern struct {
    u8 p0[6];
    u8 f6;
    u8 p7;
} D_0021DE30;
extern s32 D_0021E694[2];
extern s32 D_00222950[2];
extern Player *D_00363038[];
extern s32 D_L05_003B7CD8[];
extern Trail D_L05_003A2080;
extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_004EE000(s32);
extern s32 func_L00_005A7230(vu0_q *, s32, Moby *, Record *, f32);
extern void func_004EE150(void);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern u32 func_00453C68(u32, u32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_004329D8(Trail *, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Damages everything near a place. */
static __inline__ void strike(vu0_q *place, Moby *moby, Record *record) {
    func_L00_005A7230(place, 0x1000, moby, record, 0.75f);
}

/* Blows up an object: the flash and the trails in its team's colour, then the damage around it. */
s32 func_L05_004A0618(Moby *moby, Vars *vars) {
    f32 damage;
    vu0_q direction;

    func_004E1F90(2, 0, moby);
    damage = vars->f14;
    if (vars->fC == -1) {
        func_0041B500(moby->f10, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 0, 0.75f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0, 0,
                      0x7F1010, 0x600000, 0xFF4040, 0xFF0000, 0xFF0000, 0xFF3030, 0x7FFF6060, 0x28FF0000, 0xFF3030, 0, 0, 0,
                      *(vu0_q *)D_00222950);
    } else {
        u32 c0 = D_L05_003B7CD8[vars->fC];
        u32 c2 = func_00453C68(c0, 0x808080, 0.2f);
        u32 c4 = func_00453C68(D_L05_003B7CD8[vars->fC], 0x808080, 0.4f);
        u32 c6 = func_00453C68(D_L05_003B7CD8[vars->fC], 0x808080, 0.6f);
        u32 c8 = func_00453C68(D_L05_003B7CD8[vars->fC], 0x808080, 0.8f);

        func_0041B500(moby->f10, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 0, 0.75f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0,
                      c4, c2, c8, c0, c6, c6, c6 | 0x7F000000, 0, 0, 0, 0, 0, *(vu0_q *)D_00222950);
    }
    direction = func_0047ACC0(moby->f10, 1);
    {
        {
            Trail trail = D_L05_003A2080;

            trail.f38 = func_004725D8(0.4f, 1.0f);
            trail.f34 = 1.0f;
            trail.f74 = 1.4f;
            trail.f20 = direction;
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
            if (vars->fC == -1) {
                trail.f60 = 0x807F1010;
                trail.f64 = 0x80FF4040;
                trail.f68 = 0x80FF3030;
            } else {
                u32 color = func_00453C68(D_L05_003B7CD8[vars->fC], 0x808080, 0.3f) | 0x7F000000;

                trail.f60 = color;
                trail.f68 = color;
                trail.f64 = color;
            }
            trail.f0 = moby->f10;
            func_004329D8(&trail, 5);
        }
    }
    {
        {
            Record record;
            s32 id;

            record.moby = moby;
            record.flags = 0x80800;
            if (D_0021E694[0] == 1) {
                record.flags = 0x80801;
            } else if (D_0021DE30.f6 != 0) {
                record.flags = 0x80C00;
            }
            record.damage = damage;
            record.f20 = 1;
            record.direction = *(vu0_q *)D_00222950;
            record.direction = unit_of(record.direction);
            record.direction = vu0_set_w(record.direction, vu0_w_bits(0x45AFDF66));
            record.f18 = 3;
            record.f19 = 3;
            record.cls = moby->fBC;
            id = vars->f8;
            if (id >= 0 && D_00363038[id] != 0) {
                id = D_00363038[id]->f2F14;
            } else {
                id = -1;
            }
            func_004EE000(id);
            strike(&moby->f10, moby, &record);
        }
    }
    func_004EE150();
    vars->f0 = 0x1E;
    moby->f31 = 0;
    moby->f98 = 0;
    moby->f34 |= 1;
    return 1;
}
