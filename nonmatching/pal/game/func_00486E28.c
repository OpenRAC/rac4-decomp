/* cflags: @divpad -mvu0-use-vf0-vf3 */
/* PAL near miss. MATCH, only with an inline assembly block for ordinary instructions.
 * Check: python3 tools/check_func.py --version pal func_00486E28 nonmatching/pal/game/func_00486E28.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 f0;
    s32 flags;
    u8 pad8[0x1C];
    f32 gravity;
    u8 pad28[0x50];
    f32 size;
    u8 pad7C[0x40];
    f32 radius;
    u8 padC0[0x38];
    f32 speed;
    s32 kind;
    u8 pad100[0x20];
    vu0_q velocity;
    u8 pad130[0x40];
    vu0_q position;
} Data;

extern s32 D_0021DE40;
extern s32 D_0021DE98;
extern void func_00414BC0(vu0_q *, vu0_q *, s32, f32, f32);
extern s32 func_00472E70(s32 low, s32 high);
extern f32 func_00472EB8(f32 low, f32 high);
extern f32 func_00472F70(void);
extern vu0_q func_004785C0(f32 low, f32 high);
extern void func_004925B0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern void func_00493BD0(vu0_q *, f32 *, s32, f32, f32);

/* The length of a vector on the ground. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* vu0_lane_w by address: the whole vector is loaded right behind it, and by value cse makes one register of the two. */
static __inline__ f32 lane_w_at(vu0_q *v) {
    f32 r;
    vu0_q a, b;

    __asm__("lwc1 %0, 12+%3" : "=f"(r), "=r"(a), "=r"(b) : "m"(*v));
    return r;
}

static __inline__ void set_vector(vu0_q *v, f32 x, f32 y, f32 z, f32 w) {
    *v = vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

static __inline__ void add_x(vu0_q *v, vu0_q x) {
    *v = vu0_add_x(*v, x);
}

static __inline__ void add_y(vu0_q *v, vu0_q y) {
    *v = vu0_add_y(*v, y);
}

static __inline__ void add_z(vu0_q *v, vu0_q z) {
    *v = vu0_add_z(*v, z);
}

static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* The splash of a moby in the water: ripples where it is, larger ones while it rises or sinks, and drops round it. Their
 * number grows with its speed. */
void func_00486E28(void *moby, Data *data) {
    vu0_q position;
    s32 color;
    s32 count;
    s32 i;

    position = data->position;
    add_z(&position, vu0_lit_x(0.04f));
    color = D_0021DE98 == 4 ? 0x18204030 : 0x18808080;
    count = 0;
    if ((D_0021DE40 & 0xF) == (((s32)moby >> 8) & 0xF)) {
        func_004785C0(-data->size * 0.5f, data->size * 0.5f);
        func_00493BD0(&position, NULL, color, data->size * func_00472EB8(0.4f, 0.6f), 5250.0f);
    }
    if (fabs_asm(vu0_lane_z(data->velocity)) > 0.020000001f) {
        if (!(data->flags & 0x80000)) {
            f32 length = data->size * 40.0f * fabs_asm(vu0_lane_z(data->velocity));

            if (data->kind == 0xE) {
                length *= 0.5f;
            }
            while (length > data->size) {
                f32 offset[4];
                u32 ripple = D_0021DE98 == 4 ? 0x80204030 : 0x80462828;

                *(vu0_q *)offset = 0;
                func_00414BC0(&position, (vu0_q *)offset, ripple, data->size, length);
                length -= 2.0f;
                func_00493BD0(&position, NULL, color, data->size, (length - data->size) * 210000.0f * 0.0333333f);
                count += (s32)(fabs_asm(vu0_lane_z(data->velocity)) * 25.166666f * data->size);
            }
        }
        func_00493BD0(&position, NULL, color, data->size, func_00472EB8(10500.0f, 21000.0f));
        count += (s32)(fabs_asm(vu0_lane_z(data->velocity)) * 25.166666f * data->size);
    }
    if (length_xy(data->velocity) > 0.020000001f) {
        if ((D_0021DE40 & 1) == (((s32)moby >> 8) & 1)) {
            func_004785C0(-data->size * 0.5f, data->size * 0.5f);
            func_00493BD0(&position, NULL, color, data->size, 10500.0f);
        }
        count += (s32)(data->speed * 4.0f * data->size);
    }
    for (i = 0; i < count; i++) {
        vu0_q velocity, place, change;
        vu0_q vf15, lanes, w;
        f32 pair[2];
        f32 angle, radius, sine, cosine, x, y, z, speed;
        s32 life, fade;
        u32 inner, outer;

        angle = func_00472F70();
        radius = func_00472EB8(0.0f, data->radius * 0.5f + 0.040000003f);
        lanes = vu0_call_c60_vf(angle, vf15);
        pair[0] = vec_x(lanes);
        pair[1] = vec_x(__builtin_prot3w(lanes));
        sine = pair[0];
        cosine = pair[1];
        x = cosine * radius;
        y = sine * radius;
        z = func_00472EB8(0.0f, fabs_asm(vu0_lane_z(data->velocity)) * 0.8f) + 0.040000003f;
        speed = func_00472EB8(0.1f, 0.3f);
        set_vector(&velocity, x, y, z, speed);
        place = position;
        add_x(&place, vu0_float_x(func_00472EB8(0.0f, cosine * data->size * 0.5f)));
        add_y(&place, vu0_float_x(func_00472EB8(0.0f, sine * data->size * 0.5f)));
        life = (func_00472E70(40, 80) * 5 + 2) / 6;
        fade = (func_00472E70(10, 30) * 5 + 2) / 6;
        w = vu0_w_float(lane_w_at(&velocity));
        change = vu0_scale_xyz(velocity, vu0_lit_x(0.25f));
        add_z(&change, vu0_float_x(-(data->gravity * 0.00040000002f) * (life + 1)));
        set_w(&change, w);
        inner = data->kind == 0xE ? 0x80688040 : 0x80806060;
        outer = data->kind == 0xE ? 0x80688040 : 0x60808080;
        if (D_0021DE98 == 4) {
            inner = 0x80204030;
            outer = 0x80204030;
        }
        func_004925B0(&place, &velocity, &change, inner, outer, 1, life, fade, 0x23);
    }
}
