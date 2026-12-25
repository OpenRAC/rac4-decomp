/* cflags: -ffast-math @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Shape;

typedef struct {
    s32 kind;
    Moby *f4;
} BotTask;

typedef struct {
    u8 pad0[4];
    Moby *f4;
    Moby *f8;
    u8 padC[0xD4];
    s32 fE0;
    s32 fE4;
    u8 padE8[0x2A];
    u8 f112;
    u8 pad113[0x45];
    f32 f158;
    u8 pad15C[0x14];
    f32 f170;
    u8 pad174[0x50];
    f32 f1C4;
    u8 pad1C8[0xC];
    s32 f1D4;
    u8 pad1D8[0x138];
    vu0_q target_position;
    Moby *target;
    u8 pad324[6];
    s16 f32A;
    u8 pad32C[2];
    s16 f32E;
    u8 pad330[0x340];
    u8 override_state;
    u8 f671;
    u8 bot_index;
    u8 f673;
    u8 f674;
    u8 f675;
    u8 f676;
    u8 f677;
    u8 pad678[2];
    u8 f67A;
    u8 pad67B[0x27];
    s16 f6A2;
    s16 f6A4;
    s16 f6A6;
    s16 f6A8;
    s16 f6AA;
    s16 f6AC;
    s16 f6AE;
    s16 f6B0;
    u8 pad6B2[0xA];
    BotTask *task;
    u8 pad6C0[4];
    s32 f6C4;
    Moby *tool_moby;
    u8 pad6CC[0x10];
    s32 f6DC;
    vu0_q goal;
    union { vu0_q v; f32 f[4]; } f6F0;
    vu0_q f700;
    vu0_q follow_position;
    u8 pad720[0x14];
    s32 f734;
    u8 pad738[4];
    s32 f73C;
    u8 pad740[4];
    s32 f744;
    s32 f748;
    u8 pad74C[8];
    f32 f754;
    f32 speed;
    f32 acceleration;
    u8 pad760[4];
    f32 f764;
    s32 f768;
} Vars;

struct Moby {
    u8 pad0[0x10];
    union { vu0_q v; f32 f[4]; } f10;
    u8 f20;
    u8 pad21[3];
    Shape *f24;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0xE];
    f32 f44;
    u8 pad48[0x1F];
    u8 step;
    u8 f68;
    u8 order;
    u16 state_frames;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0x10];
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 fBE;
    u8 padBF;
    vu0_q fC0;
    u8 padD0[0x30];
};

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x23C];
    Moby *f2EC;
    u8 pad2F0[0x1B0];
    s32 f4A0;
    u8 pad4A4[0x2128];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x918];
    Moby *f2EF0;
    struct { u8 pad0[0x2B0]; s32 f2B0; } *f2EF4;
} Hero;

typedef struct {
    u8 pad0[0x90];
    vu0_q f90;
    u8 padA0[0x130];
    Moby *f1D0[4];
    s32 f1E0[2];
} Squad;

typedef struct {
    f32 f0;
    s32 f4;
    u8 pad8[0x1E];
    s16 f26;
    u8 pad28[0xB0];
    f32 fD8;
    f32 fDC;
} Anim;

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    f32 f10;
} Spot;

typedef struct {
    f32 (*f0)(Moby *);
    s32 (*f4)(Moby *, Moby *);
    Moby *(*f8)(Moby *);
    s32 (*fC)(Moby *, Moby *);
} UseHooks;

typedef struct {
    u8 pad0[0xC];
    s32 (*fC)(Moby *);
    u8 pad10[4];
    s32 (*f14)(Moby *);
    f32 (*f18)(Moby *);
    u8 pad1C[8];
    void (*f24)(Moby *, vu0_q *);
} AimHooks;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    u8 pad1C[4];
    union { vu0_q v; f32 f[4]; } f20;
} Hit;

typedef struct {
    u16 f0;
    u8 pad2[2];
    u32 f4;
    u32 f8;
} Record;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Handle;

extern Hero *current_hero;
extern s32 current_level;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 current_mission;
extern s32 game_frame_count;
extern u32 D_0021DA70;
extern Cuboid *level_cuboids;
extern Moby *moby_array;
extern Moby *sphere_hit_mobys[];
extern Hit trace_result;
extern vu0_q D_00242360[];
extern u32 D_002239D0[1];
extern Record message_records[];
extern const s32 D_003B2D30[];

extern Squad *func_0047D4E8(void);
extern Anim *func_004765F0(void *);
extern Anim *func_00476690(void *);
extern s32 moby_get_action(void *);
extern s32 func_00483368(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_start_action(void *, s32, void *, s32, s32, s32, f32);
extern s32 moby_stop_action(void *, s32, s32);
extern s32 func_00472518(void *, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 func_00488870(void *, f32, f32, f32, f32);
extern s32 func_004888E0(void *, f32, f32, f32, f32, f32, f32, f32);
extern void func_0047BC80(void *);
extern s32 func_0047BC10(void *);
extern s32 func_0047D278(s32);
extern s32 sound_play_moby(s32, s32, void *);
extern void func_004E1A58(void *, s32);
extern void sound_stop_handle(s32);
extern void func_004DFF28(s32 *, void *, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void moby_set_tint(void *, s32, s32, s32);
extern void moby_clear_tint(void *, s32);
extern s32 func_00510CA8(void *);
extern void *class_vtable_get(s32, s32, s32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern void moby_damage_queue_hit(void *, s32, s32, vu0_q, vu0_q, f32);
extern s32 message_request_once(s32, s32, s32);
extern void func_004259B0(void *, void *, s32);
extern void func_004259C8(void *);
extern s32 func_00480F40(void *);
extern void func_00461240(s32);
extern Handle *sound_from_handle(s16);
extern s32 coll_test_sphere(void *, s32, void *, s32, f32);
extern Spot *func_L00_005F1AE8(void *);
extern s32 func_L01_0043C160(void *);
extern vu0_q func_L01_0043C180(void *);
extern void func_L01_0043BA70(void *);
extern void func_L01_0043BAD0(void *);
extern vu0_q moby_cover_sphere_get(void *);
extern void * func_L01_0049B4D8(void *, vu0_q);
extern void func_L01_004A3208(void *, s32, s32, s32);
extern vu0_q func_L01_004A34C0(void *, s32);
extern void func_L01_004A36B0(void *, vu0_q);
extern void func_L01_004A37B8(void *);
extern void func_L01_004A47E8(void *, f32);
extern void func_L01_004A4B08(void *, f32);
extern s32 func_L01_004A4C48(void *);
extern void func_L01_004A6398(void *, void *);
extern s32 func_L01_004A6808(void *);
extern void func_L01_004A6908(void *);
extern void func_L01_004A7748(void *);
extern void func_L01_004A7C30(void *, s32);
extern void func_L01_004A7FF0(void *);
extern void func_L01_004A89F8(void);
extern void func_L01_004A9120(void);
extern s32 func_L01_004A93E8(void);
extern s32 func_L01_004A9428(void);
extern void func_L01_004A9550(void);
extern s32 func_L01_004A99A8(void);
extern void func_L01_004A9CD8(void);
extern void func_L01_004A9F50(void);
extern void func_L01_0056FC88(s16, s32);
extern s32 point_light_add_dynamic(void *, f32, s32, f32);
extern void func_L01_005A2388(void *, void *, s32);
extern void func_L01_005A4D00(void *, void *, s32);
extern void func_L01_005A4D30(void *, void *);
extern vu0_q func_L01_005A5440(u8);
extern s32 func_L01_005A5850(void);
extern s32 func_L01_005A5878(void *);
extern void squad_update(void);
extern s32 func_L01_005AB4A0(void *, vu0_q, f32);
extern void func_L01_005AF340(void *);
extern s32 func_L01_005B4EB0(void *, void *);
extern Moby *moby_group_find_closest(void *);

/* Returns 1 the first time a state runs. */
static __inline__ s32 entered(Moby *m) {
    if ((m->fBE ^ 1) & 1) {
        m->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Stores a float. */
static __inline__ void store_f(f32 *d, f32 v) { *d = v; }
/* Returns the moby's height plus an offset. */
static __inline__ f32 above(Moby *m, f32 h) { f32 k = h; f32 z = vu0_load_f(&m->f10.f[2]); return z + k; }
static __inline__ void store(vu0_q *d, vu0_q v) { *d = v; }
/* Returns the sum of a stored vector and another. */
static __inline__ vu0_q add_to(vu0_q *a, vu0_q b) { return vu0_add_xyz(*a, b); }
/* Returns a stored vector minus another. */
static __inline__ vu0_q sub_from(vu0_q *a, vu0_q b) { return vu0_sub_xyz(*a, b); }
/* Sets the z of a vector. */
static __inline__ void set_z(vu0_q *v, f32 z) { *v = vu0_set_z(*v, vu0_float_x(z)); }
/* Sets the point the bot heads for. */
static __inline__ void set_goal(Moby *m, vu0_q p) { store(&m->fAC->goal, p); }
/* Sets the bot's speed value. */
static __inline__ void set_speed(Moby *m, f32 speed) { store_f(&m->fAC->speed, speed); }
/* Sets the bot's acceleration value (probably). */
static __inline__ void set_accel(Moby *m, f32 accel) { store_f(&m->fAC->acceleration, accel); }

#define is_gone(m) ((m) == 0 || (m)->f20 == 0xFE || (m)->f20 == 0xFD)

#define is_still(m) (func_004765F0(m)->fDC == 0.0f && func_004765F0(m)->fD8 == 0.0f)
#define is_ready(m) ((func_004765F0(m)->f4 & 4) && is_still(m))

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) { return pcpyld_asm(zw, xy); }

/* The vector at `at`, scaled to the length; a zero vector stays zero. */
static __inline__ vu0_q resized(const vu0_q *at, f32 length) {
    vu0_q v = *at;
    vu0_q weight = vu0_ones();
    vu0_q r, sum;
    vu0_q saved[2];
    s32 state;

    vu0_resize_start(v, length, weight, r, sum, state);
    saved[0] = sum;
    if (vu0_low_word(sum)) {
        r = vu0_times_q_last(v, state);
    } else {
        r = vu0_clear_xyz(r);
    }
    return r;
}

/* Goes back to the state that belongs to the mode. */
static __inline__ void set_default_state(Moby *m) {
    switch (m->order) {
    case 0:
    case 1:
        moby_set_state(m, 2, -1);
        break;
    case 2:
        moby_set_state(m, 5, -1);
        break;
    case 3:
    case 6:
        moby_set_state(m, 2, 1);
        break;
    case 4:
    case 5:
    default:
        moby_set_state(m, 2, 1);
        break;
    }
}

/* Releases the bot's task and forgets it. */
static __inline__ void drop_target(Moby *m, Vars *v) {
    func_L01_005A4D30(m, v->task);
    v->task = 0;
}

/* Ends the bot's task through a shared routine and forgets it. */
static __inline__ void cancel_target(Moby *m, Vars *v, s32 done) {
    func_L01_005A4D00(m, v->task, done);
    v->task = 0;
}

/* Clears the visible bit of the bot's tool moby. */
static __inline__ void hide_weapon(Vars *v) {
    if (v->tool_moby != 0) {
        v->tool_moby->fBE &= ~4;
    }
}

/* Returns the squared length of a vector in the ground plane. */
static __inline__ f32 length_sq_xy(vu0_q d) {
    vu0_q saved[1];

    d = vu0_sum_xy(vu0_square(d));
    saved[0] = d;
    return vu0_read_x(d);
}

/* Returns the dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q r = vu0_dot_xyz(a, b);

    saved[0] = r;
    return vu0_read_x(r);
}

/* Returns the squared length of a vector. */
static __inline__ f32 length_sq(vu0_q d) {
    vu0_q saved[1];
    vu0_q r = vu0_sum_xyz(vu0_mul(d, d), vu0_ones());

    saved[0] = r;
    return vu0_read_x(r);
}

/* The point (cosine, sine, 0) * length of an angle. r is read before it is set, as on the disc: only its w is left. */
static __inline__ vu0_q direction(f32 angle, f32 length) {
    s32 vf15;
    vu0_q r;
    vu0_q lanes = vu0_call_c60(angle, vf15);
    f32 pair[2];
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_set_xyz(r, vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0)));
}

/* The heading of the cross product of a and b. */
static __inline__ f32 cross_heading(vu0_q a, vu0_q b) {
    vu0_q x, y;

    vu0_cross_twice(&x, &y, a, b);
    return math_atan2(vec_x(x), vec_y(y));
}

/* Counts one more occurrence in a saved record and marks it seen on this level. */
static __inline__ void add_record(s32 record) {
    Record *base = message_records;
    Record *rec = base + record;
    u32 current;

    if (rec->f0 <= 0xFFFE) rec->f0++;
    current = D_0021DA70;
    if (rec->f4 < current) rec->f4 = current;
    rec->f8 = rec->f8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* Returns the larger of two floats. */
static __inline__ f32 max_f(f32 a, f32 b) { return a < b ? b : a; }

/* Whether the object is far from the player and in front of the camera. */
static __inline__ s32 is_left_behind(Moby *m, Squad *s) {
    s32 r = 0;

    if (m->step < 4) {
        if (length_sq_xy(vu0_sub_xyz(m->f10.v, current_hero->fA0)) > 144.0f) {
            if (dot(s->f90, vu0_sub_xyz(current_hero->fA0, m->f10.v)) > 0.0f) {
                r = 1;
            }
        }
    }
    return r;
}

/* Per-frame update of a squad member: runs its current state, one case per state, and moves it.
 * direction()'s r is read before it is set, as on the disc: only its w is left. */
void func_L01_0049E420(Moby *moby) {
    vu0_q goal;
    Vars *vars = moby->fAC;
    Squad *squad = func_0047D4E8();

    switch (moby->f20) {
    case 1:
        if (entered(moby)) {
            set_goal(moby, add_to(&moby->f10.v, vu0_scale_xyz(moby->fC0, vu0_const_x(0x41200000))));
            set_speed(moby, 1.0f);
            func_L01_004A36B0(moby, moby->f10.v);
        }
        func_L01_004A37B8(moby);
        if (vars->f748 >= 0 && func_00472518(&current_hero->fA0, vars->f748, 0)) {
            vars->f748 = -1;
        }
        if (vars->f748 < 0 && vars->f671 == 0) {
            moby_set_state(moby, 3, 1);
        }
        break;
    case 2:
        if (entered(moby)) {
            func_00488870(moby, 1.2f, 1.0f, 4.0f, 5.0f);
            func_004888E0(moby, 0.019444445f, 0.019444445f, 0.12083334f, 0.5f, 0.5f, 0.5f, 0.5f);
            func_L01_004A3208(moby, 2, 1, 0);
            set_speed(moby, 1.0f);
        }
        vars->f677 = 1;
        func_L01_004A36B0(moby, vars->follow_position);
        set_goal(moby, func_L01_004A34C0(moby, 1));
        if (current_hero->f25D4 == 0xF || current_hero->f25D4 == 9) {
            set_accel(moby, 0.33333334f);
        } else {
            set_accel(moby, 0.20833334f);
        }
        if (current_level == 1 && current_hero->f2EC != 0 && current_hero->f2EC->fBC == 0x2643) {
            vars->f158 = 0.25f;
        }
        func_L01_004A37B8(moby);
        if (moby->order == 2) {
            if (vars->f675 == 0) {
                moby_set_state(moby, 5, -1);
            }
        } else if (vars->f671 != 0) {
            moby_set_state(moby, 1, -1);
        } else if (func_004765F0(moby)->f4 & 4) {
            vars->f6A6 = 0;
        }
        break;
    case 11:
        if (func_L01_005A5878(moby)) {
            if (vars->f32E <= 0) {
                func_0047BC80(moby);
            }
            vars->f6DC = 600;
            func_L01_004A36B0(moby, moby->f10.v);
            set_accel(moby, 0.125f);
            set_goal(moby, func_L01_004A34C0(moby, 0));
            set_speed(moby, 1.0f);
            moby_set_state(moby, moby->f68, -1);
        } else {
            moby_set_state(moby, moby->f68, -1);
        }
        func_L01_004A37B8(moby);
        break;
    case 3:
        if (entered(moby)) {
            func_L01_004A36B0(moby, moby->f10.v);
            set_accel(moby, 0.125f);
            set_goal(moby, current_hero->fA0);
            set_speed(moby, 1.0f);
            moby->step = 0;
        }
        func_L01_004A37B8(moby);
        if (moby->step == 0) {
            if (is_still(moby) && is_ready(moby)) {
                moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
                moby->step++;
            }
        } else if (moby->step == 1) {
            if (moby_get_action(moby) != 2) {
                set_default_state(moby);
            }
        }
        break;
    case 4:
        if (entered(moby)) {
            func_L01_004A36B0(moby, moby->f10.v);
            set_accel(moby, 0.125f);
            set_goal(moby, add_to(&moby->f10.v, vu0_sub_xyz(moby->f10.v, current_hero->fA0)));
            set_speed(moby, 1.0f);
            moby->step = 0;
        }
        func_L01_004A37B8(moby);
        if (moby->step == 0) {
            if (is_still(moby) && is_ready(moby)) {
                moby_start_action(moby, 1, 0, 0, 0, 0, 0.0f);
                moby->step++;
            }
        } else if (moby->step == 1) {
            if (moby_get_action(moby) != 1) {
                set_default_state(moby);
            }
        }
        break;
    case 5: {
        f32 distance = length_sq_xy(vu0_sub_xyz(moby->f10.v, vars->target_position));

        if (vars->f671 != 0 || vars->f675 != 0 || (func_004765F0(moby)->f4 & 0x200) || (func_004765F0(moby)->f4 & 0x400)) {
            func_L01_004A3208(moby, 2, 1, 0);
            vars->f6A6 += 30;
            moby_set_state(moby, 2, -1);
        } else if (distance < 4.0f && moby->f68 != 6 && vars->target->fBC != 0x213A) {
            func_L01_004A3208(moby, 1, 1, 0);
            moby_set_state(moby, 6, -1);
        } else if (distance < 256.0f || !func_L01_004A4C48(moby) || !func_0047D278(2) || (moby->f68 == 10 && vars->f677 != 0)) {
            if (func_004765F0(vars->target) != 0 && vars->f6AA <= 0 && func_0047D278(3) && distance < 400.0f && 64.0f < distance) {
                moby_set_state(moby, 9, -1);
            } else if (vars->f6C4 != 0) {
                func_L01_004A3208(moby, 2, 1, 0);
                moby_set_state(moby, 8, -1);
            } else {
                func_L01_004A3208(moby, 2, 1, 0);
                moby_set_state(moby, 7, -1);
            }
        } else {
            func_L01_004A3208(moby, 7, 1, 0);
            moby_set_state(moby, 10, -1);
        }
        func_L01_004A37B8(moby);
        break;
    }
    case 6:
        if (entered(moby)) {
            set_accel(moby, 0.16666667f);
            set_speed(moby, 1.0f);
        }
        func_L01_005B4EB0(moby, vars->target);
        set_goal(moby, vars->target_position);
        func_L01_004A36B0(moby, add_to(&moby->f10.v, vu0_resize_copy(vu0_sub_xyz(vars->target_position, moby->f10.v), 2.0f - vars->f170)));
        func_L01_004A37B8(moby);
        if (moby_get_action(moby) == 0) {
            if (vars->f675 != 0 || (func_004765F0(moby)->f4 & 0x200) || 8.0f < length_sq_xy(vu0_sub_xyz(moby->f10.v, vars->target_position))) {
                moby_set_state(moby, 5, -1);
            } else {
                moby_start_action(moby, 8, func_L01_004A9428, 0, 0, 0, 0.0f);
            }
        }
        break;
    case 7:
        if (entered(moby)) {
            func_L01_004A3208(moby, 2, 1, 0);
            set_accel(moby, 0.125f);
            set_speed(moby, 1.0f);
            vars->f677 = 4;
        }
        set_goal(moby, vars->target_position);
        func_L01_004A36B0(moby, vars->follow_position);
        func_L01_004A37B8(moby);
        if (moby_get_action(moby) == 0) {
            if (vars->f677 == 0 || vars->f675 != 0 || (func_004765F0(moby)->f4 & 0x200)) {
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    case 8: {
        s32 held = 0;

        if (vars->task != 0) {
            held = vars->task->kind == 7;
        }
        if (entered(moby)) {
            func_L01_004A3208(moby, 2, 1, 0);
            set_accel(moby, 0.16666667f);
            moby->step = 1;
        }
        if (vars->f6C4 == 0) {
            set_default_state(moby);
            func_L01_004A37B8(moby);
            break;
        }
        set_goal(moby, func_L01_004A34C0(moby, 1));
        func_L01_004A36B0(moby, vars->follow_position);
        if (moby->step == 1) {
            func_L01_004A37B8(moby);
            if (moby->order == 2 && (vars->f675 != 0 || (func_004765F0(moby)->f4 & 0x200))) {
                set_default_state(moby);
            } else if (is_ready(moby) && moby_get_action(moby) == 0) {
                if (held) {
                    moby_start_action(moby, 14, 0, 0, 0, 0, 0.0f);
                }
                vars->f6A2 = rand_int(25, 100);
                moby->state_frames = 0;
                moby->step++;
            }
        } else if (moby->step == 2) {
            func_L01_004A37B8(moby);
            if (moby_get_action(moby) == 0) {
                moby->step++;
            }
        } else if (moby->step == 3) {
            set_speed(moby, 0.5f);
            func_L01_004A37B8(moby);
            if (vars->f675 != 0 && !held) {
                set_default_state(moby);
            } else if (vars->f6A2 == 0 && vars->target != 0) {
                vars->f677 = 4;
                moby->step++;
            }
        } else if (moby->step == 4) {
            set_speed(moby, 1.5f);
            func_L01_004A37B8(moby);
            if (vars->f677 == 0 && moby_get_action(moby) == 0) {
                set_speed(moby, 0.5f);
                moby->step = 1;
            } else if (vars->f675 != 0 && !held) {
                set_default_state(moby);
            }
        }
        if (held) {
            BotTask *target;
            Moby *t;

            /* do { } while (0): the disc reads the target and sets the timer before the load of the table. */
            do {
                vars->f6AC = 60;
                target = vars->task;
            } while (0);
            t = &moby_array[target->f4->fAC->f1D4];
            if (is_gone(t)) {
                drop_target(moby, vars);
                moby_set_state(moby, 8, 2);
            } else {
                func_L01_005A2388(t, moby, 60);
                func_L01_005A2388(moby, t, 60);
            }
            vars->f6A4 = 10;
            vars->f673 = 7;
        }
        break;
    }
    case 9:
        if (entered(moby)) {
            set_speed(moby, 1.0f);
            set_accel(moby, 0.125f);
            func_L01_004A36B0(moby, moby->f10.v);
            moby_start_action(moby, 3, func_L01_004A9F50, 0, 0, 0, 0.0f);
        }
        func_L01_004A37B8(moby);
        if (moby_get_action(moby) == 0) {
            set_default_state(moby);
        }
        break;
    case 10:
        if (entered(moby)) {
            vars->f677 = 2;
            vars->f6A2 = 60;
            func_L01_004A36B0(moby, moby->f10.v);
            set_accel(moby, 0.125f);
            set_speed(moby, 1.0f);
        }
        set_goal(moby, vars->target_position);
        func_L01_004A37B8(moby);
        if (moby_get_action(moby) == 0) {
            if (vars->f677 == 0 || vars->f675 != 0 || moby->state_frames > 300) {
                set_default_state(moby);
            }
        }
        break;
    case 12: {
        BotTask *t;

        if (vars->task == 0 || vars->task->f4 == 0 || vars->task->kind != 4 || vars->task->f4->f20 == 0xFE || vars->task->f4->f20 == 0xFD) {
            cancel_target(moby, vars, 0);
            set_default_state(moby);
            func_L01_004A37B8(moby);
            break;
        }
        if (entered(moby)) {
            set_accel(moby, 0.20833334f);
            set_speed(moby, 1.0f);
            moby->step = 0;
            vars->f67A = 0;
        }
        t = vars->task;
        func_L01_004A36B0(moby, add_to(&t->f4->f10.v, vu0_resize_copy(vu0_sub_xyz(vars->follow_position, vars->task->f4->f10.v), 14.0f)));
        func_L01_004A37B8(moby);
        if (moby_get_action(moby) != 0) {
            break;
        }
        set_goal(moby, func_L01_004A34C0(moby, 1));
        if (vars->f67A != 0) {
            if (func_00476690(vars->task->f4)->f26 > 0) {
                func_L01_004A7C30(moby, 4);
                drop_target(moby, vars);
                set_default_state(moby);
            } else if (moby->state_frames > 120) {
                vars->f67A = 0;
            }
        } else {
            moby_start_action(moby, 3, func_L01_004A9F50, 0, 0, 0, 0.0f);
        }
        break;
    }
    case 13: {
        Spot *spot;

        if (vars->task == 0 || vars->task->kind != 2 || vars->task->f4 == 0) {
            cancel_target(moby, vars, 0);
            set_default_state(moby);
            func_L01_004A37B8(moby);
            break;
        }
        if (entered(moby)) {
            set_accel(moby, 0.16666667f);
            set_speed(moby, 1.0f);
            func_L01_004A3208(moby, 0, 1, 0);
            vars->f67A = 0;
        }
        func_L01_005B4EB0(moby, vars->task->f4);
        set_goal(moby, func_L01_004A34C0(moby, 1));
        spot = func_L00_005F1AE8(vars->task->f4);
        if (spot != 0 && spot->fC >= 0) {
            func_L01_004A36B0(moby, level_cuboids[spot->fC].f30);
        } else {
            func_L01_004A36B0(moby, vars->task->f4->f10.v);
        }
        func_L01_004A37B8(moby);
        if (is_gone(vars->task->f4)) {
            moby_stop_action(moby, 6, 0);
            drop_target(moby, vars);
            moby_set_state(moby, 2, 1);
            break;
        }
        if (moby_get_action(moby) == 6) {
            break;
        }
        if (vars->f67A != 0) {
            func_L01_0049B4D8(vars->task->f4, vars->f700);
            if (current_level != 10 && current_level != 30) {
                sound_play_moby(0x17, 0, moby);
            }
            moby_set_state(moby, 14, -1);
            break;
        }
        if (spot != 0 && spot->f10 > 0.0f) {
            vars->f6AE = (s32)spot->f10 + 1;
            vars->f6B0 = (s32)spot->f10;
        } else {
            vars->f6AE = 181;
            vars->f6B0 = 180;
        }
        if (func_004765F0(moby)->f4 & 4) {
            vu0_q from;
            vu0_q to;
            f32 z;

            if (spot != 0 && spot->fC >= 0) {
                from = level_cuboids[spot->fC].f30;
            } else {
                from = moby->f10.v;
            }
            z = above(moby, 1.0f);
            set_z(&from, z);
            to = vars->task->f4->f10.v;
            store(&to, vu0_add_xyz(to, vu0_sub_xyz(to, from)));
            set_z(&to, z);
            if (coll_test_line(&from, &to, 0, moby, 0)) {
                from = D_00242360[0];
            } else {
                from = vars->task->f4->f10.v;
            }
            set_z(&from, above(moby, 1.0f));
            if (vars->task->f4->fBC == 0x26EB) {
                from = vars->task->f4->f10.v;
            }
            vars->f700 = from;
            moby_start_action(moby, 6, func_L01_004A9120, 0, 0, 0, 0.0f);
        }
        break;
    }
    case 14:
        if (entered(moby)) {
            func_L01_004A3208(moby, 0, 1, 0);
            set_accel(moby, 0.20833334f);
            func_L01_004A36B0(moby, add_to(&moby->f10.v, vu0_scale_xyz(vu0_sub_xyz(current_hero->fA0, moby->f10.v), vu0_const_x(0x3F000000))));
            moby->step = 1;
        }
        set_goal(moby, current_hero->fA0);
        func_L01_004A37B8(moby);
        if (moby->step == 1 && (is_ready(moby) || (func_004765F0(moby)->f4 & 0x200))) {
            moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
            moby->step++;
        }
        if (moby->step == 2 && moby_get_action(moby) != 2) {
            func_L01_004A7C30(moby, 2);
            vars->task->f4->fBE |= 4;
            drop_target(moby, vars);
            set_default_state(moby);
        }
        break;
    case 15: {
        BotTask *t;

        if (vars->task == 0 || vars->task->kind != 3 || is_gone(vars->task->f4) || func_004765F0(vars->task->f4) == 0 || (func_004765F0(vars->task->f4)->f4 & 0x100)) {
            drop_target(moby, vars);
            set_default_state(moby);
            func_L01_004A37B8(moby);
            break;
        }
        if (vars->task->f4 != 0 && vars->task->f4->fBC == 0x268B) {
            vars->task->f4->fAC->f671 = 10;
        }
        if (entered(moby)) {
            func_L01_004A3208(moby, 0, 1, 0);
            set_accel(moby, 0.16666667f);
            set_speed(moby, 1.0f);
            vars->f67A = 0;
            moby->step = 0;
        }
        func_L01_005B4EB0(moby, vars->task->f4);
        set_goal(moby, vars->task->f4->f10.v);
        t = vars->task;
        func_L01_004A36B0(moby, sub_from(&t->f4->f10.v, vu0_resize_copy(vu0_sub_xyz(t->f4->f10.v, moby->f10.v), 2.0f)));
        func_L01_004A37B8(moby);
        if (moby->step == 0) {
            if (func_004765F0(moby)->f4 & 4) {
                moby_start_action(moby, 6, func_L01_004A9120, 0, 0, 0, 0.0f);
                moby_set_tint(vars->task->f4, 1, 0x80808080, 0);
                vars->f6B0 = vars->f6AE = 120;
                moby->step = 1;
            }
        } else if (moby->step == 1) {
            if (vars->f73C == -1) {
                vars->f73C = sound_play_moby(0x10, 4, moby);
            }
            func_L01_004A6398(moby, vars->task->f4);
            if (moby_get_action(moby) != 6) {
                if (vars->f67A != 0) {
                    Anim *a = func_00476690(vars->task->f4);

                    if (a != 0 && a->f0 > 0.0f) {
                        a->f0 = (f32)a->f4;
                    }
                }
                func_L01_004A7C30(moby, 3);
                drop_target(moby, vars);
                moby_set_state(moby, 2, 1);
            }
        }
        break;
    }
    case 20: {
        vu0_q point;

        if (vars->task == 0 || vars->task->kind != 11 || is_gone(vars->task->f4) || (func_00510CA8(vars->task->f4) == 0 && (func_004765F0(vars->task->f4) == 0 || (func_004765F0(vars->task->f4)->f4 & 0x100)))) {
            hide_weapon(vars);
            drop_target(moby, vars);
            set_default_state(moby);
            func_L01_004A37B8(moby);
            break;
        }
        if (entered(moby)) {
            func_L01_004A3208(moby, 9, 1, 0);
            set_accel(moby, 0.16666667f);
            set_speed(moby, 1.0f);
            moby->step = 0;
        }
        point = moby_cover_sphere_get(vars->task->f4);
        func_L01_005B4EB0(moby, vars->task->f4);
        set_goal(moby, point);
        func_L01_004A36B0(moby, vu0_sub_xyz(point, vu0_resize_copy(vu0_sub_xyz(point, moby->f10.v), 5.0f)));
        func_L01_004A37B8(moby);
        if (moby->step == 0) {
            if (vars->f674 == 9 && (func_004765F0(moby)->f4 & 4) && vars->tool_moby != 0) {
                moby->step++;
            }
        } else if (moby->step == 1) {
            hide_weapon(vars);
            if (moby_get_action(moby) != 6) {
                moby_start_action(moby, 6, 0, 0, 0, 0, 0.0f);
            } else if (func_00510CA8(vars->task->f4) != 0 && current_hero->f25CC != 0x37) {
                drop_target(moby, vars);
                set_default_state(moby);
            } else if (vars->task->f4->fBC == 0x268B && vars->task->f4->fAC->task == 0) {
                drop_target(moby, vars);
                set_default_state(moby);
            } else {
                vars->tool_moby->fAC->f8 = vars->task->f4;
                vars->tool_moby->fBE |= 4;
            }
        }
        break;
    }
    case 21:
        if (entered(moby)) {
            func_L01_004A3208(moby, 5, 1, 0);
            func_L01_004A36B0(moby, moby->f10.v);
            set_speed(moby, 1.0f);
            set_accel(moby, 0.16666667f);
            moby->step = 0;
        }
        func_L01_004A37B8(moby);
        if (moby->step == 0) {
            if (moby_get_action(moby) == 0) {
                if (vars->f674 != 5) {
                    func_L01_004A3208(moby, 5, 1, 0);
                } else {
                    moby->step++;
                }
            }
        } else if (moby->step == 1) {
            vu0_q center;
            vu0_q sum;
            s32 n;
            s32 i;
            s32 count;

            sum = vu0_zero_r();
            center = vu0_add_xyz(current_hero->fA0, vu0_scale_xyz(current_hero->f2EF0->fC0, vu0_const_x(0x41000000)));
            n = coll_test_sphere(&center, 1, 0, 0, 32.0f);
            count = 0;
            for (i = 0; i < n; i++) {
                Moby *t = sphere_hit_mobys[i];

                if (t == moby || is_gone(t) || (t->f34 & 1) || t->fBC == 0x268B || t->fBC == 0x2069 || t->fBC == 0x23F7) {
                    continue;
                }
                if (func_0047BC10(t) & vars->f32A) {
                    count++;
                    sum = vu0_add_xyz(sum, t->f10.v);
                }
            }
            if (count > 0) {
                vu0_q offset;

                sum = vu0_scale_xyz(sum, vu0_float_x(1.0f / (f32)count));
                offset = vu0_set_z(vu0_sub_xyz(sum, moby->f10.v), vu0_const_x(0));
                if (length_sq_xy(offset) < 4.0f) {
                    sum = add_to(&moby->f10.v, resized(&offset, 4.0f));
                }
                goal = vu0_max_z(vu0_add_z(vu0_copy(sum), vu0_const_x(0x40400000)), vu0_float_x(above(moby, 2.0f)));
            } else {
                drop_target(moby, vars);
                func_L01_004A3208(moby, 2, 1, 0);
                moby_set_state(moby, 2, 1);
                break;
            }
            set_goal(moby, goal);
            moby->step++;
        } else if (moby->step == 2) {
            if (is_still(moby) && is_ready(moby)) {
                moby->step++;
            }
        } else if (moby->step == 3) {
            vars->f677 = 1;
            if (moby_start_action(moby, 4, func_L01_004A89F8, 0, 0, 0, 0.0f)) {
                moby->step++;
            }
        } else if (moby->step == 4) {
            if (moby_get_action(moby) == 0) {
                drop_target(moby, vars);
                func_L01_004A3208(moby, 2, 1, 0);
                moby_set_state(moby, 2, 1);
            }
        }
        break;
    case 16: {
        AimHooks *hooks;

        if (vars->task == 0 || vars->task->kind != 5 || vars->task->f4 == 0) {
            drop_target(moby, vars);
            set_default_state(moby);
            func_L01_004A37B8(moby);
            break;
        }
        hooks = class_vtable_get(vars->task->f4->fBC, 12, 0x28);
        if (entered(moby)) {
            func_L01_004A3208(moby, 8, 1, 0);
            set_speed(moby, 1.0f);
            set_accel(moby, 0.16666667f);
            moby->step = 0;
            vars->f6B0 = vars->f6AE = 120;
        }
        func_L01_004A37B8(moby);
        vars->f6AC = 60;
        if (moby->step == 0) {
            if (hooks != 0) {
                vu0_q point;

                hooks->f24(vars->task->f4, &point);
                func_L01_004A36B0(moby, point);
                set_goal(moby, vars->task->f4->f10.v);
            }
            if (is_ready(moby) && vars->f674 == 8 && vars->tool_moby != 0) {
                moby->step++;
            }
        } else if (moby->step == 1) {
            if (moby_get_action(moby) != 6) {
                vars->tool_moby->fBE &= ~4;
                if (hooks != 0 && !hooks->f14(vars->task->f4) && !hooks->fC(vars->task->f4)) {
                    moby_start_action(moby, 6, func_L01_004A93E8, 0, 1, 0, 0.0f);
                } else {
                    Moby *next = moby_group_find_closest(vars->task->f4);

                    if (next == 0 || (hooks != 0 && hooks->f14(vars->task->f4))) {
                        func_L01_004A7C30(moby, 5);
                        drop_target(moby, vars);
                        set_default_state(moby);
                    } else {
                        vars->task->f4 = next;
                        moby->step = 0;
                    }
                }
            } else {
                vars->tool_moby->fAC->f4 = vars->task->f4;
                vars->tool_moby->fBE |= 4;
                if (hooks != 0) {
                    if (vars->task != 0) {
                        f32 done = hooks->f18(vars->task->f4);

                        s16 total = 100;

                        vars->f6B0 = total;
                        vars->f6AE = total - (s32)(done * 100.0f);
                    }
                    if (hooks->f14(vars->task->f4) || hooks->fC(vars->task->f4)) {
                        moby_stop_action(moby, 6, 0);
                    }
                }
            }
        }
        break;
    }
    case 17:
        if (vars->task == 0 || vars->task->kind != 8 || vars->task->f4 == 0) {
            cancel_target(moby, vars, 0);
            set_default_state(moby);
            func_L01_004A37B8(moby);
            break;
        }
        if (entered(moby)) {
            func_L01_004A3208(moby, 2, 1, 0);
            set_speed(moby, 1.0f);
            set_accel(moby, 0.16666667f);
            func_L01_004A36B0(moby, vars->task->f4->f10.v);
            vars->f6A2 = rand_int(40, 50);
        }
        vars->f677 = 4;
        set_goal(moby, func_L01_004A34C0(moby, 1));
        func_L01_004A37B8(moby);
        break;
    case 18: {
        UseHooks *hooks;

        if (vars->task == 0 || vars->task->kind != 10 || vars->task->f4 == 0) {
            drop_target(moby, vars);
            set_default_state(moby);
            func_L01_004A37B8(moby);
            break;
        }
        if (entered(moby)) {
            vu0_q ahead;
            vu0_q edge;
            vu0_q stand;
            vu0_q up;
            f32 angle;
            s32 n;
            s32 i;

            ahead = add_to(&moby->f10.v, vu0_scale_xyz(moby->fC0, vu0_const_x(0x3F800000)));
            angle = math_atan2(vec_x(ahead) - vec_x(vars->task->f4->f10.v), vec_y(ahead) - vec_y(vars->task->f4->f10.v));
            angle = angle_add(angle, 0.052359883f);
            edge = vu0_add_xyz(direction(angle, 1.2f), vars->task->f4->f10.v);
            angle = angle_add(angle, 1.5707964f);
            up = join(vu0_xy_const(0, 0), vu0_z_const(0x3F800000));
            stand = edge;
            stand = vu0_sub_xyz(stand, direction(angle, 1.0f));
            angle = cross_heading(up, vu0_sub_xyz(edge, vars->task->f4->f10.v));
            set_goal(moby, vu0_add_xyz(stand, func_004FE8D8(D_002239D0, 2.0f, angle)));
            func_L01_004A3208(moby, 1, 1, 0);
            set_speed(moby, 0.0f);
            set_accel(moby, 0.16666667f);
            func_L01_004A36B0(moby, stand);
            vars->f67A = 0;
            moby->step = 0;
            n = coll_test_sphere(&vars->task->f4->f10, 1, moby, 0, 3.0f);
            for (i = 0; i < n; i++) {
                if (sphere_hit_mobys[i]->fBC == 0x1099) {
                    moby_damage_queue_hit(sphere_hit_mobys[i], 0, 0x800, sphere_hit_mobys[i]->f10.v, 0, 1.0f);
                }
            }
        }
        hooks = class_vtable_get(vars->task->f4->fBC, 5, 0x10);
        if (hooks != 0 && hooks->f8(vars->task->f4) != 0 && hooks->f8(vars->task->f4) != moby) {
            drop_target(moby, vars);
            set_default_state(moby);
            func_L01_004A37B8(moby);
            break;
        }
        vars->f6AC = 60;
        func_L01_005B4EB0(moby, vars->task->f4);
        if (moby->step == 0) {
            vars->f170 = 0.1f;
            func_L01_004A37B8(moby);
            if (is_ready(moby) && vars->tool_moby != 0 && vars->f674 == 1 && vars->tool_moby->fBC == D_003B2D30[1] && func_00483368(moby) == 0 && moby_get_action(moby) == 0) {
                if (hooks->f4(vars->task->f4, moby)) {
                    sound_play_moby(0, 0, moby);
                    moby_start_action(moby, 13, func_L01_004A9550, 0, 0, 0, 0.0f);
                    moby->step++;
                } else {
                    drop_target(moby, vars);
                    set_default_state(moby);
                }
            }
            break;
        }
        if (moby->step != 1) {
            break;
        }
        if (moby_get_action(moby) == 0) {
            if (vars->f67A != 0) {
                func_L01_004A7C30(moby, 10);
                drop_target(moby, vars);
                set_default_state(moby);
                func_L01_004A37B8(moby);
            } else {
                hooks->fC(vars->task->f4, moby);
                moby->step = 0;
            }
        }
        if (hooks != 0 && vars->task != 0) {
            f32 done = hooks->f0(vars->task->f4);

            s16 total = 100;

            vars->f6B0 = total;
            vars->f6AE = total - (s32)(done * 100.0f);
        }
        break;
    }
    case 19:
        if (vars->task == 0 || vars->task->kind != 6 || vars->task->f4 == 0) {
            drop_target(moby, vars);
            set_default_state(moby);
            func_L01_004A37B8(moby);
            break;
        }
        if (entered(moby)) {
            BotTask *t;
            vu0_q step;
            f32 distance;

            func_L01_004A3208(moby, 10, 1, 0);
            distance = 2.0f;
            set_speed(moby, 0.5f);
            set_accel(moby, 0.16666667f);
            func_L01_004A36B0(moby, vars->task->f4->f10.v);
            t = vars->task;
            step = vu0_resize_copy(vu0_sub_xyz(func_L01_0043C180(t->f4), vars->task->f4->f10.v), distance);
            set_goal(moby, vu0_add_xyz(t->f4->f10.v, step));
            moby->step = 0;
            vars->f6A8 = 0;
            moby->step = 0;
        }
        func_L01_0043BA70(vars->task->f4);
        func_L01_004A37B8(moby);
        func_L01_0043BAD0(vars->task->f4);
        if (moby->step == 0) {
            if (is_ready(moby) && func_00483368(moby) == 0 && moby_get_action(moby) != 15) {
                message_request_once(0x2924, 0x29B, 2);
                add_record(677);
                func_L01_0056FC88(0x292E, 1);
                if (vars->tool_moby != 0) {
                    func_004259B0(vars->task->f4, vars->tool_moby, 0);
                } else {
                    func_004259B0(vars->task->f4, moby, 0);
                }
                moby_start_action(moby, 6, 0, 0, 0, 0, 0.0f);
                moby->step = 1;
            }
        } else {
            Hero *hero = current_hero;

            if (moby->step < 4 && hero->f25CC >= 39 && hero->f25CC < 43 && hero->f4A0 == func_L01_0043C160(vars->task->f4)) {
                s32 i;

                moby->step = 4;
                for (i = 0; i < 4; i++) {
                    Moby *o = func_0047D4E8()->f1D0[i];
                    Vars *ov;

                    if (o != 0 && (ov = o->fAC, o->f20 != 0xFE) && o->f20 != 0xFD && o != moby && ov->task == 0 && o->order != 7 && o->order != 4 && o->order != 6 && o->f20 != 0x18) {
                        moby_set_state(o, 2, 1);
                    }
                }
            } else if (moby->step == 4) {
                if (current_hero->f25CC < 39) {
                    moby->step = 5;
                }
            } else if ((u8)is_left_behind(moby, squad)) {
                vars->f6A8 += 2;
                if (vars->f6A8 > 120) {
                    moby->step = 2;
                }
            }
        }
        if (moby->step == 5 || moby->step == 2) {
            func_004259C8(vars->task->f4);
            drop_target(moby, vars);
            set_default_state(moby);
        } else if (func_00483368(moby) > 0) {
            func_004259C8(vars->task->f4);
            moby->step = 0;
        }
        break;
    case 22:
        if (entered(moby)) {
            func_L01_004A7FF0(moby);
            hide_weapon(vars);
            if (vars->task != 0) {
                if (vars->task->f4 != 0 && vars->task->kind == 6) {
                    func_004259C8(vars->task->f4);
                }
                if (vars->task != 0) {
                    if (vars->task->kind != 11) {
                        cancel_target(moby, vars, 1);
                    } else {
                        drop_target(moby, vars);
                    }
                }
            }
        }
        vars->fE4 &= ~0x100;
        vars->f112 = 0;
        func_00480F40(moby);
        vars->f112 = 5;
        vars->fE4 |= 0x100;
        func_L01_004A47E8(moby, 1.0f);
        if ((game_frame_count & 0x3F) == (((s32)moby >> 8) & 0x3F) && rand_below(3)) {
            func_L01_004A4B08(moby, rand_range(0.25f, 0.75f));
        }
        if (moby->state_frames > 3600) {
            moby_set_state(moby, 23, -1);
        }
        break;
    case 23:
        if (entered(moby)) {
            vars->override_state = 23;
            vars->f764 = moby->f44;
            vars->f1C4 = moby->f10.f[2];
            if (vars->f768 < 0) {
                vars->f768 = point_light_add_dynamic(&moby->f10, 3.0f, 0x60608080, 0.5f);
            }
            moby_set_tint(moby, 3, 0x80808080, 0);
            drop_target(moby, vars);
            func_004DFF28(&vars->f734, moby, 14);
        }
        if (func_L01_004A6808(moby)) {
            Handle *h;

            func_L01_004A7748(moby);
            if (vars->f768 >= 0) {
                func_00461240(vars->f768);
                vars->f768 = -1;
            }
            moby_clear_tint(moby, 0);
            func_L01_004A6908(moby);
            vars->override_state = 0;
            h = sound_from_handle(vars->f734);
            if (h != 0 && moby == h->f1C && h->f10 != 0) {
                sound_stop_handle(vars->f734);
                vars->f734 = -1;
            }
            vars->f734 = -1;
            if (vars->f32E <= 0) {
                func_0047BC80(moby);
            }
            moby_set_state(moby, 2, 1);
        }
        break;
    case 24:
        if (entered(moby)) {
            func_L01_004A3208(moby, 0, 0, 0);
            set_speed(moby, 1.0f);
            set_accel(moby, 0.125f);
            func_L01_004A36B0(moby, moby->f10.v);
            vars->override_state = 24;
            moby->step = 0;
        }
        set_goal(moby, current_hero->fA0);
        if (moby->step == 0) {
            if ((current_level == 13 || current_level == 33) && current_mission == 3) {
                vu0_q to = moby->f10.v;
                vu0_q from;

                set_z(&to, max_f(vu0_load_f(&vars->f6F0.f[2]) - 4.0f, 0.01f));
                from = moby->f10.v;
                if (coll_test_line(&from, &to, 0, moby, 0)) {
                    if (trace_result.f18 == 0 || trace_result.f18 != current_hero->f2EF0) {
                        set_z(&moby->f10.v, vu0_load_f(&trace_result.f20.f[2]) + vars->f754);
                    }
                }
                func_L01_004A36B0(moby, moby->f10.v);
            }
            func_L01_004A37B8(moby);
            if (moby->fBE & 4) {
                moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
                moby->step++;
            }
        } else if (moby->step == 1) {
            func_L01_004A37B8(moby);
            if (moby_get_action(moby) != 2) {
                if ((D_0021E824 != 0 || D_0021E828 != 1) && vars->bot_index < 2) {
                    vars->override_state = 0;
                    moby->fBE &= ~4;
                    squad->f1E0[vars->bot_index] &= 0xFFFFFFFE;
                    moby_set_state(moby, 2, 1);
                } else {
                    moby->step++;
                }
            }
        } else if (moby->step == 2) {
            if (vars->f744 >= 0) {
                func_L01_004A36B0(moby, level_cuboids[vars->f744].f30);
            }
            func_L01_004A37B8(moby);
            if (func_004765F0(moby)->f4 & 4) {
                vars->fE0 |= 0xC00;
                vars->f6F0.v = vu0_add_z(vars->f6F0.v, vu0_const_x(0x43000000));
                moby->step++;
            }
        } else if (moby->step == 3) {
            func_L01_005AB4A0(moby, vars->f6F0.v, 0.23333335f);
            if (moby->f31 == 0 && length_sq(vu0_sub_xyz(moby->f10.v, current_hero->fA0)) > 1024.0f) {
                moby->f98 = 0;
                moby->f31 = 0;
                moby->f34 |= 3;
            }
        }
        break;
    case 25:
        if (entered(moby)) {
            vars->f67A = 0;
            vars->override_state = 25;
            moby_start_action(moby, 16, func_L01_004A99A8, 1, 0, 0, 0.0f);
            if (vars->task != 0) {
                cancel_target(moby, vars, 0);
            }
            hide_weapon(vars);
        }
        if (moby_get_action(moby) == 16) {
            if (vars->f67A != 0) {
                moby->f98 = 0;
                moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
                func_004E1A58(moby, 1);
            }
            if (current_hero->f2EF4 == 0 || current_hero->f2EF4->f2B0 == 0 || func_L01_005A5850()) {
                squad_update();
                goal = vu0_from_quad(func_L01_005A5440(vars->bot_index));
                store(&vars->follow_position, vu0_add_z(vu0_copy(goal), vu0_const_x(0x3F800000)));
                if (length_sq_xy(vu0_sub_xyz(current_hero->fA0, vars->follow_position)) < 64.0f) {
                    moby->f34 &= 0xFFBE;
                    moby->f34 |= moby->f24->f44 & 0x1000;
                    moby->f98 = moby->f24->f10;
                    moby_stop_action(moby, 16, 0);
                    moby_start_action(moby, 17, func_L01_004A9CD8, 1, 0, 0, 0.0f);
                }
            }
        }
        if (moby_get_action(moby) == 0) {
            vars->override_state = 0;
            func_L01_005AF340(moby);
            func_L01_004A3208(moby, 2, 0, 1);
            moby_set_state(moby, 2, 1);
        }
        break;
    }
}
