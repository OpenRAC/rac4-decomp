/* Not matching yet: SIZE ours 852 / disc 856 (tools/try_func.py func_L01_005249C0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

/* A matrix row from three floats. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The rotation matrix of three angles. */
static __inline__ void euler_basis(vu0_q *m, f32 first, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(first, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u8 pC[0x10 - 0xC];
    f32 f10;
    f32 f14;
    f32 f18;
    struct Angles *f1C;
} Record;

struct Angles {
    u8 p0[0x24];
    f32 f24;
    f32 f28;
};

typedef struct Vars {
    u8 p0[0x672];
    u8 f672;
    u8 p673[0x679 - 0x673];
    u8 f679;
    u8 p67A[0x688 - 0x67A];
    u8 f688;
    u8 p689[0x6D4 - 0x689];
    s32 f6D4;
} Vars;

typedef struct Player {
    u8 p0[0xAC];
    Vars *vars;
} Player;

typedef struct {
    u8 p0[0x18];
    s32 f18;
    u8 p1C[0x50 - 0x1C];
    s32 f50;
    u8 p54[0x1D0 - 0x54];
    Player *f1D0[4];
    u8 f1E0[16];
} List;

typedef struct {
    vu0_q m[3];
    vu0_q pos;
    f32 angle[4];
    u8 p50[0x84 - 0x50];
    s16 f84;
    u8 p86[0x9C - 0x86];
    s32 f9C;
    s32 fA0;
} Obj;

extern Record *D_00222990;
extern u8 D_0021EBF1;
extern s32 D_0021DE10[1];
extern s16 D_0024AD4C[];
extern u32 D_002228E0[];
extern s32 D_00221479;
extern s32 D_0021DDB8[1];
extern s32 D_0024AEF0[];
extern List *func_0047D4E8(void);
extern s32 func_00497958(void);
extern void func_0045D7B0(s32, s32, s32, s32, f32, f32, f32, f32);

/* Places the object at its spawn record, turned by the record's angles, and on the tenth phase
   sends the message once to a player who has not had it. */
void func_L01_005249C0(Obj *obj) {
    Record *record = &D_00222990[obj->f84];
    struct Angles *angles = record->f1C;
    f32 *angle;
    s32 i;
    s32 phase;
    vu0_q xy;
    vu0_q zw;

    if (D_0021EBF1 != 0) {
        D_0021EBF1 = 0;
    }
    phase = obj->f9C + 1;
    obj->f9C = phase;
    angle = obj->angle;
    if (D_0021DE10[0] == 10 && phase >= 3 && obj->fA0 == 0 && D_0024AD4C[0] == 0) {
        for (i = 0; i < 4; i++) {
            Player *player = func_0047D4E8()->f1D0[i];

            if (player != 0) {
                Vars *vars = player->vars;
                List *list = func_0047D4E8();

                if ((list->f1E0[vars->f672 * 4] ^ 1) & 1) {
                    u8 kind = vars->f679;

                    if (kind == 1 && vars->f688 == 0) {
                        list->f18 = D_00221479;
                        vars->f6D4 = 0x27A9;
                        list->f50 = D_0021DDB8[0];
                        func_0045D7B0(0x27A9, 0x14A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                        obj->fA0 = kind;
                        break;
                    }
                }
            }
        }
    }
    xy = vu0_load_pair(record->f0, record->f4);
    zw = vu0_load_pair(record->f8, D_002228E0[0]);
    obj->pos = vu0_set_xyz(obj->pos, vu0_join(xy, zw));
    if (angles->f24 == 0.0f && angles->f28 == 0.0f) {
        obj->angle[0] = record->f10;
        obj->angle[1] = record->f14;
        obj->angle[2] = record->f18;
    } else {
        obj->angle[0] = 0;
        obj->angle[1] = angles->f24;
        obj->angle[2] = angles->f28;
    }
    euler_basis(obj->m, obj->angle[0], angle);
    if (func_00497958() != 3) {
        D_0024AEF0[0] = 1;
    }
}
