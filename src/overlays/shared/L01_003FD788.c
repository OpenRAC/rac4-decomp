/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[8];
    s32 target;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
    u8 padBE[2];
    vu0_q m[3];
    f32 angles[4];
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x25CC - 0xB0];
    s32 state;
    u8 pad25D0[0x2EF0 - 0x25D0];
    Moby *moby;
    void *vehicle;
    u8 pad2EF8[0x2F10 - 0x2EF8];
    s32 index;
    u8 pad2F14[0x31F0 - 0x2F14];
} Player;

typedef struct {
    u16 count;
    u16 pad2;
    u32 last;
    u32 shown;
} Hint;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

extern u8 D_00171DE0[];
extern Hint D_001F1400[];
extern s32 *D_0021DDA4;
extern s32 D_0021DDB4;
extern s32 D_0021DE10;
extern Player *D_0021E808;
extern s32 D_0021E824;
extern s32 D_0021E878;
extern s32 D_00222A9C;
extern Moby *D_00222D14;
extern Player D_00368F60[];

extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453BF8(f32, f32);
extern void func_0045D950(s32, s32, s32);
extern void func_004700B0(Moby *, s32, s32, s32);
extern void func_0047AF68(vu0_q *, vu0_q, vu0_q *);
extern void func_L01_003FDE70(Moby *);
extern void func_L01_003FE140(Moby *);
extern void func_L01_005225E0(s32);
extern void func_L01_00522708(s32, Moby *);
extern s32 func_L01_0055AC18(Moby *, vu0_q *, f32 *, s32, s32);
extern vu0_q func_L01_0059F420(Moby *, s32);

/* The three rows of a turn by three angles. */
static __inline__ void euler_rows(vu0_q *rows, const f32 *angle) {
    vu0_q lanes, xy;
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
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
    rows[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    rows[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    rows[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* The rows of a matrix turned by another one. */
static __inline__ void turn_rows(vu0_q *m, const vu0_q *by) {
    vu0_q x = m[0], y = m[1], z = m[2];
    vu0_q a = by[0], b = by[1], c = by[2];
    s32 acc;

    m[0] = vu0_turn_row(a, x, y, z, acc);
    m[1] = vu0_turn_row(b, x, y, z, acc);
    m[2] = vu0_turn_row(c, x, y, z, acc);
}

/* Turns an object about its own z axis. */
static __inline__ void turn_z(Moby *moby, f32 angle) {
    vu0_q turn[3];
    Vec angles;

    angles.q = 0;
    angles.f[2] = angle;
    euler_rows(turn, angles.f);
    turn_rows(moby->m, turn);
}

/* The squared length of a vector's x and y. */
static __inline__ f32 squared_xy(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(saved[0]);
}

/* 1 if a player on foot stands up to 6 below an object, within 17 of it, and faces it. */
static __inline__ u8 faces(const Moby *moby, const Player *player) {
    struct {
        u8 v;
    } result;
    f32 height = vec_z(moby->pos) - vec_z(player->pos);

    result.v = 0;
    if (player->vehicle == 0 && squared_xy(vu0_sub_xyz(player->pos, moby->pos)) <= 289.0f && height >= 0.0f && height <= 6.0f) {
        const Moby *body = player->moby;

        if (func_00453BF8(body->angles[2], func_004539F0(vec_x(moby->pos) - vec_x(body->pos), vec_y(moby->pos) - vec_y(body->pos))) < 0.7853982f)
            result.v = 1;
    }
    return result.v;
}

/* 1 if a hint was shown on this level already. */
static __inline__ s32 shown(s32 hint) {
    return D_001F1400[hint].shown & (1 << ((D_0021DE10 - 1) % 20));
}

/* Updates a turning object that stays hidden while the object it is linked to is alive; it asks for the hint that fits when a player looks up at
 * it, and sets one of two callbacks to draw it. */
void func_L01_003FD788(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *target;
    s32 i, n;
    Player *player;

    if (D_0021DDB4 == 2)
        return;
    switch (moby->state) {
    case 0:
        moby->flags |= 0x1000;
        if (vars->f30 == -1) {
            if (vars->target == -1)
                goto show;
            target = &D_00222D14[vars->target];
            if (target == 0 || target->state == 0xFE || target->state == 0xFD)
                goto show;
        }
        moby->f30 = 0xFF;
        moby->flags |= 0x41;
        moby->state = 2;
        break;
    show:
        func_004700B0(moby, 0xC0, 0xC0, 0xC0);
        for (n = 0; n < 4; n++)
            func_L01_005225E0(n);
        if (D_0021E878 != 0) {
            vu0_q up;

            moby->flags |= 0x100;
            up = func_L01_0059F420(moby, 1);
            func_0047AF68(moby->m, up, 0);
        }
        moby->state = 1;
        break;
    case 1:
        if (moby->classId == 0x323 || moby->classId == 0x19C4 || moby->classId == 0x2F6) {
            if (D_0021E878 != 0) {
                turn_z(moby, 0.0523598827f);
            } else {
                moby->angles[2] = func_00453B10(moby->angles[2], 0.0523598827f);
            }
            if (D_0021E824 == 1) {
                for (i = 0; player = &D_00368F60[i], i < *D_0021DDA4; i++) {
                    if (D_00171DE0[player->index]) {
                        if (!shown(0x31F) && faces(moby, player))
                            func_0045D950(0x29A8, 0x31F, 2);
                    } else {
                        if (!shown(0x813) && faces(moby, player))
                            func_0045D950(0x3543, 0x813, 2);
                    }
                }
            }
        }
        if (D_0021E808->state != 0x2B)
            func_L01_00522708(0, moby);
        break;
    case 2:
        if (vars->target == -1)
            break;
        target = &D_00222D14[vars->target];
        if (target != 0 && target->state != 0xFE && target->state != 0xFD)
            break;
        moby->flags = (moby->flags | 0x1000) & 0xFFBE;
        func_L01_0055AC18(moby, &moby->pos, moby->angles, 0, 0);
        vars->f30 = -1;
        moby->state = 0;
        break;
    }
    if (moby->visible) {
        if (moby->classId != 0x2F6)
            func_004493E8(&D_00222A9C, func_L01_003FDE70, moby);
        else
            func_004493E8(&D_00222A9C, func_L01_003FE140, moby);
    }
}
