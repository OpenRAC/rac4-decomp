/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    vu0_q points[48];
    f32 f330;
    f32 f334;
    s32 f338;
    u8 pad33C[4];
    s32 f340;
    s32 f344;
    s32 f348;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    Class *f24;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    u16 f32;
    u8 pad34[0x70 - 0x34];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    Vars *vars;
    u8 padB0[8];
    struct Moby *parent;
    u8 padBC[0xF0 - 0xBC];
    f32 rot[4];
} Moby;

extern s32 D_00223220;
extern Moby *func_0046C1F0(s32, s32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00472F70(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void func_00470FD0(Moby *);

/* Stores three floats as a turn. */
static __inline__ void set3(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* The last moby up the chain of parents, eight steps at most. */
static __inline__ Moby *root_of(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return (p1 = m->parent) == 0 ? m
         : (p2 = p1->parent) == 0 ? p1
         : (p3 = p2->parent) == 0 ? p2
         : (p4 = p3->parent) == 0 ? p3
         : (p5 = p4->parent) == 0 ? p4
         : (p6 = p5->parent) == 0 ? p5
         : (p7 = p6->parent) == 0 ? p6
         : (p8 = p7->parent) == 0 ? p7 : p8;
}

/* The squared distance between two points. */
static __inline__ f32 length_squared(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_dot_xyz(vu0_sub_xyz(a, b), vu0_sub_xyz(a, b));
    return vu0_read_x(saved[0]);
}

/* A random angle between the two bounds in degrees, in radians a frame. */
static __inline__ f32 spin_rate(f32 low, f32 high) {
    return func_00472F10(low, high) * 0.017453292f * 0.020000001f;
}

/* Spawns a burst of 24 pieces thrown out from the corners of a box around the position,
   spinning at random and owned by the topmost parent of the owner. */
Moby *func_L01_00497380(Moby *owner, vu0_q *position, vu0_q *target, vu0_q *velocity, f32 scale) {
    f32 points[24][4];
    f32 *p;
    Moby *m;
    Vars *vars;
    s32 i;

    p = points[0];
    p[0] = -12.0f;
    p[1] = 12.0f;
    p[2] = 36.0f;
    p[3] = 0.0f;
    p = points[1];
    p[0] = -12.0f;
    p[1] = -12.0f;
    p[2] = 36.0f;
    p[3] = 0.0f;
    p = points[2];
    p[0] = 12.0f;
    p[1] = 12.0f;
    p[2] = 36.0f;
    p[3] = 0.0f;
    p = points[3];
    p[0] = 12.0f;
    p[1] = -12.0f;
    p[2] = 36.0f;
    p[3] = 0.0f;
    p = points[4];
    p[0] = -12.0f;
    p[1] = 12.0f;
    p[2] = -36.0f;
    p[3] = 0.0f;
    p = points[5];
    p[0] = -12.0f;
    p[1] = -12.0f;
    p[2] = -36.0f;
    p[3] = 0.0f;
    p = points[6];
    p[0] = 12.0f;
    p[1] = 12.0f;
    p[2] = -36.0f;
    p[3] = 0.0f;
    p = points[7];
    p[0] = 12.0f;
    p[1] = -12.0f;
    p[2] = -36.0f;
    p[3] = 0.0f;
    p = points[8];
    p[0] = 36.0f;
    p[1] = -12.0f;
    p[2] = 12.0f;
    p[3] = 0.0f;
    p = points[9];
    p[0] = 36.0f;
    p[1] = -12.0f;
    p[2] = -12.0f;
    p[3] = 0.0f;
    p = points[10];
    p[0] = 36.0f;
    p[1] = 12.0f;
    p[2] = 12.0f;
    p[3] = 0.0f;
    p = points[11];
    p[0] = 36.0f;
    p[1] = 12.0f;
    p[2] = -12.0f;
    p[3] = 0.0f;
    p = points[12];
    p[0] = -36.0f;
    p[1] = -12.0f;
    p[2] = 12.0f;
    p[3] = 0.0f;
    p = points[13];
    p[0] = -36.0f;
    p[1] = -12.0f;
    p[2] = -12.0f;
    p[3] = 0.0f;
    p = points[14];
    p[0] = -36.0f;
    p[1] = 12.0f;
    p[2] = 12.0f;
    p[3] = 0.0f;
    p = points[15];
    p[0] = -36.0f;
    p[1] = 12.0f;
    p[2] = -12.0f;
    p[3] = 0.0f;
    p = points[16];
    p[0] = -12.0f;
    p[1] = 36.0f;
    p[2] = 12.0f;
    p[3] = 0.0f;
    p = points[17];
    p[0] = -12.0f;
    p[1] = 36.0f;
    p[2] = -12.0f;
    p[3] = 0.0f;
    p = points[18];
    p[0] = 12.0f;
    p[1] = 36.0f;
    p[2] = 12.0f;
    p[3] = 0.0f;
    p = points[19];
    p[0] = 12.0f;
    p[1] = 36.0f;
    p[2] = -12.0f;
    p[3] = 0.0f;
    p = points[20];
    p[0] = -12.0f;
    p[1] = -36.0f;
    p[2] = 12.0f;
    p[3] = 0.0f;
    p = points[21];
    p[0] = -12.0f;
    p[1] = -36.0f;
    p[2] = -12.0f;
    p[3] = 0.0f;
    p = points[22];
    p[0] = 12.0f;
    p[1] = -36.0f;
    p[2] = 12.0f;
    p[3] = 0.0f;
    p = points[23];
    p[0] = 12.0f;
    p[1] = -36.0f;
    p[2] = -12.0f;
    p[3] = 0.0f;
    m = func_0046C1F0(0x260D, 0x350);
    if (m) {
        vu0_q point, factor;

        m->pos = *position;
        m->f30 = 0xFF;
        vars = m->vars;
        m->parent = root_of(owner);
        factor = vu0_const_x(0x3ECCCCCD);
        m->f32 = 0x40;
        m->f31 = 1;
        {
            f32 x, y, z, low, high;
            vu0_q turn;

            x = func_00472F70();
            low = 45.0f;
            high = 120.0f;
            y = func_00472F70();
            z = func_00472F70();
            set3(m->rot, x, y, z);
            m->f70 = m->f24->f24 + m->f24->f24;
            vars->f0 = *velocity;
            vars->f10 = *target;
            vars->f330 = scale;
            vars->f338 = 0;
            vars->f334 = length_squared(*position, *target) + 1.0f;
            x = spin_rate(low, high);
            y = spin_rate(low, high);
            z = spin_rate(low, high);
            turn = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
            vars->f20 = vu0_set_xyz(vars->f20, turn);
        }
        for (i = 0; i < 24; i++) {
            f32 x, y;

            point = *(vu0_q *)points[i];
            x = func_00472F70();
            y = func_00472F70();

            point = vu0_add_xyz(point, func_004FF8C0(&D_00223220, 6.0f, x, y));
            vars->points[i] = vu0_scale_xyz(point, factor);
        }
        vars->f340 = -1;
        vars->f344 = -1;
        vars->f348 = -1;
        func_00474368(m, 1, -1);
        func_00470FD0(m);
    }
    return m;
}
