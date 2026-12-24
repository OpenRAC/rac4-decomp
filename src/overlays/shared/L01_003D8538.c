/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x70];
    s32 f70;
    s32 f74;
    u8 pad78[4];
    f32 f7C;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[0x87];
    void (*update)(void);
    Vars *vars;
};

typedef struct {
    u8 pad0000[0x2EF0];
    Moby *moby;
} Player;

extern s32 D_0021E878[2];
extern f32 func_00472690(void);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern f32 func_004539F0(f32, f32);
extern void func_004726D8(vu0_q *, f32, f32);
extern Player *func_L01_003D8760(vu0_q);
extern f32 func_004725D8(f32, f32);
extern vu0_q func_L01_0059F1A8(Moby *, vu0_q, s32, f32);
extern Moby *func_0043DAF0(Moby *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);
extern void func_004706F0(Moby *);
extern void func_00476C38(Moby *);
extern f32 func_0047AEB0(vu0_q);
extern void func_003D7900(void);

static __inline__ void set_rotation(f32 *out, f32 x, f32 y, f32 z, f32 w) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved);
    return vu0_read_x(root);
}

/* Throws a class 0xCDB ammo pickup from the point towards a random direction and returns it, or 0. */
Moby *func_L01_003D8538(vu0_q *position) {
    f32 rotation[4];
    vu0_q velocity;
    vu0_q down;
    Player *player;
    Moby *pickup;
    Vars *vars;
    f32 spin;

    pickup = 0;
    set_rotation(rotation, 0.0f, 0.0f, func_00472690(), 0.0f);
    if (D_0021E878[0] != 0) {
        down = func_0047ACC0(*position, 1);
        rotation[1] = func_004539F0(vec_z(down), length_xy(down));
        rotation[2] = func_004539F0(vec_x(down), vec_y(down));
    }
    func_004726D8(&velocity, 0.033333335f, 0.06666667f);
    player = func_L01_003D8760(*position);
    if (player != 0) {
        velocity = func_L01_0059F1A8(player->moby, velocity, 0, func_004725D8(3.0f, 6.0f) * 0.016666668f);
        spin = func_004725D8(180.0f, 360.0f);
        pickup = func_0043DAF0(player->moby, 2, 0xCDB, 0, *position, rotation, velocity, 0xFF, spin,
                               func_004725D8(10.0f, 15.0f), 0xB4, 0, 0x90, 0);
        if (pickup != 0) {
            vars = pickup->vars;
            func_004706F0(pickup);
            func_00476C38(pickup);
            pickup->f20 = 1;
            pickup->update = func_003D7900;
            vars->f70 = -1;
            vars->f74 = -1;
            if (D_0021E878[0] != 0) {
                vars->f7C = func_0047AEB0(pickup->position);
            } else {
                vars->f7C = vu0_load_f((f32 *)((u8 *)pickup + 0x18));
            }
        }
    }
    return pickup;
}
