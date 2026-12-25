/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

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

extern s32 D_00222698;
extern Moby *D_00222914;
extern s32 D_00222960;
extern Cuboid *D_002229A0;
extern s16 *D_00288D20[];
extern void callback_list_append(void *, void (*)(void), void *);
extern Hook *class_vtable_get(s32, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern void func_004E1A58(Moby *, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_L01_005A4648(Moby *);
extern s32 func_L13_004DCC70(Moby *);
extern void func_L13_004DCD48(void);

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
void func_L13_004DC548(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *member;
    s16 *p, *q, *r, *t, *u;
    s32 all_on, still_on, duration;
    vu0_q part_position;

    switch (moby->state) {
    case 0:
        func_L13_004DCC70(moby);
        return;
    case 1:
        if (entered(moby)) {
            for (p = D_00288D20[vars->watchers];
                 (vars->watchers & 0xFF) != 0xFF && vars->watchers <= D_00222960 && p != 0 &&
                 (p[-1] >= 0 || p == D_00288D20[vars->watchers]);
                 p++) {
                member = (Moby *)((s32)D_00222914 + ((*p & 0x7FFF) << 8));
                if (member == 0) {
                    break;
                }
                class_vtable_get(member->class, 0xC, 0x28)->start(member);
            }
        }
        all_on = 1;
        for (q = D_00288D20[vars->buttons];
             (vars->buttons & 0xFF) != 0xFF && vars->buttons <= D_00222960 && q != 0 &&
             (q[-1] >= 0 || q == D_00288D20[vars->buttons]);
             q++) {
            member = (Moby *)((s32)D_00222914 + ((*q & 0x7FFF) << 8));
            if (member == 0) {
                break;
            }
            if (!(member->marks & 4)) {
                all_on = 0;
                break;
            }
        }
        if (all_on) {
            moby_set_state(moby, 2, -1);
        }
        if (moby->sound == -1) {
            moby->sound = sound_play_moby(1, 4, moby);
        }
        break;
    case 2:
        if (moby->sound == -1) {
            moby->sound = sound_play_moby(1, 4, moby);
        }
        vars->timer++;
        duration = vars->duration;
        still_on = 1;
        for (q = D_00288D20[vars->buttons];
             (vars->buttons & 0xFF) != 0xFF && vars->buttons <= D_00222960 && q != 0 &&
             (q[-1] >= 0 || q == D_00288D20[vars->buttons]);
             q++) {
            member = (Moby *)((s32)D_00222914 + ((*q & 0x7FFF) << 8));
            if (member == 0) {
                break;
            }
            if (!(member->marks & 4)) {
                still_on = 0;
                break;
            }
        }
        part_position = between(D_002229A0[vars->from].pos, D_002229A0[vars->to].pos, (f32)vars->timer / (f32)duration);
        for (r = D_00288D20[vars->parts];
             (vars->parts & 0xFF) != 0xFF && vars->parts <= D_00222960 && r != 0 &&
             (r[-1] >= 0 || r == D_00288D20[vars->parts]);
             r++) {
            member = (Moby *)((s32)D_00222914 + ((*r & 0x7FFF) << 8));
            if (member == 0) {
                break;
            }
            set(&member->pos, &part_position);
        }
        if (vars->timer >= duration) {
            for (t = D_00288D20[vars->parts];
                 (vars->parts & 0xFF) != 0xFF && vars->parts <= D_00222960 && t != 0 &&
                 (t[-1] >= 0 || t == D_00288D20[vars->parts]);
                 t++) {
                member = (Moby *)((s32)D_00222914 + ((*t & 0x7FFF) << 8));
                if (member == 0) {
                    break;
                }
                member->marks |= 4;
            }
            D_00222914[vars->base_moby].marks |= 4;
            for (p = D_00288D20[vars->watchers];
                 (vars->watchers & 0xFF) != 0xFF && vars->watchers <= D_00222960 && p != 0 &&
                 (p[-1] >= 0 || p == D_00288D20[vars->watchers]);
                 p++) {
                member = (Moby *)((s32)D_00222914 + ((*p & 0x7FFF) << 8));
                if (member == 0) {
                    break;
                }
                class_vtable_get(member->class, 0xC, 0x28)->stop(member);
            }
            func_004E1A58(moby, 1);
            sound_play_moby(2, 0, moby);
            moby_set_state(moby, 3, -1);
        } else if (!still_on) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (entered(moby)) {
            for (u = D_00288D20[vars->buttons];
                 (vars->buttons & 0xFF) != 0xFF && vars->buttons <= D_00222960 && u != 0 &&
                 (u[-1] >= 0 || u == D_00288D20[vars->buttons]);
                 u++) {
                Moby *part = (Moby *)((s32)D_00222914 + ((*u & 0x7FFF) << 8));
                if (part == 0) {
                    break;
                }
                func_L01_005A4648(part);
            }
        }
        vars->sink_height -= 0.8333334f;
        if (vars->sink_height < 0.0f) {
            vars->sink_height = 0.0f;
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        moby->flags |= 2;
        moby->collision = 0;
        break;
    }
    callback_list_append(&D_00222698, func_L13_004DCD48, moby);
}
