/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 buttons;
    s32 parts;
    s32 from;
    s32 to;
    s32 f10;
    s32 base_moby;
    s32 duration;
    s32 timer;
    s32 watchers;
    f32 sink_height;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 flags;
    u8 pad36[0x6E - 0x36];
    s16 sound;
    u8 pad70[0x98 - 0x70];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class;
    u8 marks;
    u8 padBF[0x100 - 0xBF];
} Moby;

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[4];
    void (*start)(Moby *);
    void (*stop)(Moby *);
} Hook;

extern s32 D_L01_00222B98;
extern Moby *D_002214F4;
extern s32 D_L13_002229E0;
extern Cuboid *D_L13_00222A20;
extern s16 *D_L13_00288DA0[];
extern void func_00449A28(void *, void (*)(void), void *);
extern Hook *func_0046DD08(s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern void func_004E29B8(Moby *, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_L01_005A89C0(Moby *);
extern s32 func_L13_004DE878(Moby *);
extern void func_L13_004DE970(void);

/* True the first time it is asked in a state. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->marks ^ 1) & 1) {
        moby->marks |= 1;
        return 1;
    }
    return 0;
}

/* Copies a vector. */
static __inline__ void set(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* A point part of the way between two others. */
static __inline__ vu0_q between(vu0_q from, vu0_q to, f32 part) {
    to = vu0_sub_xyz(to, from);
    to = vu0_scale_xyz(to, vu0_float_x(part));
    return vu0_add_xyz(from, to);
}

/* Updates a lift: waits until all its buttons are on, moves its parts to the upper place, then sinks its own platform. */
void func_L13_004DE138(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *member;
    s16 *p, *q, *v, *r, *t, *u;
    s32 all_on, still_on, duration;
    vu0_q part_position;

    switch (moby->state) {
    case 0:
        func_L13_004DE878(moby);
        return;
    case 1:
        if (entered(moby)) {
            for (p = D_L13_00288DA0[vars->watchers];
                 (vars->watchers & 0xFF) != 0xFF && vars->watchers <= D_L13_002229E0 && p != 0 &&
                 (p[-1] >= 0 || p == D_L13_00288DA0[vars->watchers]);
                 p++) {
                member = (Moby *)((s32)D_002214F4 + ((*p & 0x7FFF) << 8));
                if (member == 0) {
                    break;
                }
                func_0046DD08(member->class, 0xC, 0x28)->start(member);
            }
        }
        all_on = 1;
        for (q = D_L13_00288DA0[vars->buttons];
             (vars->buttons & 0xFF) != 0xFF && vars->buttons <= D_L13_002229E0 && q != 0 &&
             (q[-1] >= 0 || q == D_L13_00288DA0[vars->buttons]);
             q++) {
            member = (Moby *)((s32)D_002214F4 + ((*q & 0x7FFF) << 8));
            if (member == 0) {
                break;
            }
            if (!(member->marks & 4)) {
                all_on = 0;
                break;
            }
        }
        if (all_on) {
            func_00474368(moby, 2, -1);
        }
        if (moby->sound == -1) {
            moby->sound = func_004E2EF0(1, 4, moby);
        }
        break;
    case 2:
        if (moby->sound == -1) {
            moby->sound = func_004E2EF0(1, 4, moby);
        }
        vars->timer++;
        duration = (vars->duration * 5 + 2) / 6;
        still_on = 1;
        for (v = D_L13_00288DA0[vars->buttons];
             (vars->buttons & 0xFF) != 0xFF && vars->buttons <= D_L13_002229E0 && v != 0 &&
             (v[-1] >= 0 || v == D_L13_00288DA0[vars->buttons]);
             v++) {
            member = (Moby *)((s32)D_002214F4 + ((*v & 0x7FFF) << 8));
            if (member == 0) {
                break;
            }
            if (!(member->marks & 4)) {
                still_on = 0;
                break;
            }
        }
        part_position = between(D_L13_00222A20[vars->from].pos, D_L13_00222A20[vars->to].pos, (f32)vars->timer / (f32)duration);
        for (r = D_L13_00288DA0[vars->parts];
             (vars->parts & 0xFF) != 0xFF && vars->parts <= D_L13_002229E0 && r != 0 &&
             (r[-1] >= 0 || r == D_L13_00288DA0[vars->parts]);
             r++) {
            member = (Moby *)((s32)D_002214F4 + ((*r & 0x7FFF) << 8));
            if (member == 0) {
                break;
            }
            set(&member->pos, &part_position);
        }
        if (vars->timer >= duration) {
            for (t = D_L13_00288DA0[vars->parts];
                 (vars->parts & 0xFF) != 0xFF && vars->parts <= D_L13_002229E0 && t != 0 &&
                 (t[-1] >= 0 || t == D_L13_00288DA0[vars->parts]);
                 t++) {
                member = (Moby *)((s32)D_002214F4 + ((*t & 0x7FFF) << 8));
                if (member == 0) {
                    break;
                }
                member->marks |= 4;
            }
            D_002214F4[vars->base_moby].marks |= 4;
            for (p = D_L13_00288DA0[vars->watchers];
                 (vars->watchers & 0xFF) != 0xFF && vars->watchers <= D_L13_002229E0 && p != 0 &&
                 (p[-1] >= 0 || p == D_L13_00288DA0[vars->watchers]);
                 p++) {
                member = (Moby *)((s32)D_002214F4 + ((*p & 0x7FFF) << 8));
                if (member == 0) {
                    break;
                }
                func_0046DD08(member->class, 0xC, 0x28)->stop(member);
            }
            func_004E29B8(moby, 1);
            func_004E2EF0(2, 0, moby);
            func_00474368(moby, 3, -1);
        } else if (!still_on) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        if (entered(moby)) {
            for (u = D_L13_00288DA0[vars->buttons];
                 (vars->buttons & 0xFF) != 0xFF && vars->buttons <= D_L13_002229E0 && u != 0 &&
                 (u[-1] >= 0 || u == D_L13_00288DA0[vars->buttons]);
                 u++) {
                Moby *part = (Moby *)((s32)D_002214F4 + ((*u & 0x7FFF) << 8));
                if (part == 0) {
                    break;
                }
                func_L01_005A89C0(part);
            }
        }
        vars->sink_height -= 1.0000001f;
        if (vars->sink_height < 0.0f) {
            vars->sink_height = 0.0f;
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        moby->flags |= 2;
        moby->collision = 0;
        break;
    }
    func_00449A28(&D_L01_00222B98, func_L13_004DE970, moby);
}
