/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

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

extern s32 D_0021EEA8[2];
extern f32 func_00472F70(void);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern f32 func_00454208(f32, f32);
extern void func_00472FB8(vu0_q *, f32, f32);
extern Player *hero_find_nearest_to_point(vu0_q);
extern f32 func_00472EB8(f32, f32);
extern vu0_q func_L01_005A3520(Moby *, vu0_q, s32, f32);
extern Moby *moby_spawn_debris(Moby *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);
extern void moby_update_bounds(Moby *);
extern void func_00477558(Moby *);
extern f32 func_0047B7E8(vu0_q);
extern void ammo_pickup_update(void);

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
Moby *ammo_pickup_throw(vu0_q *position) {
    f32 rotation[4];
    vu0_q velocity;
    vu0_q down;
    Player *player;
    Moby *pickup;
    Vars *vars;
    f32 spin;

    pickup = 0;
    set_rotation(rotation, 0.0f, 0.0f, func_00472F70(), 0.0f);
    if (D_0021EEA8[0] != 0) {
        down = func_0047B5F8(*position, 1);
        rotation[1] = func_00454208(vec_z(down), length_xy(down));
        rotation[2] = func_00454208(vec_x(down), vec_y(down));
    }
    func_00472FB8(&velocity, 0.040000003f, 0.080000006f);
    player = hero_find_nearest_to_point(*position);
    if (player != 0) {
        velocity = func_L01_005A3520(player->moby, velocity, 0, func_00472EB8(3.0f, 6.0f) * 0.020000001f);
        spin = func_00472EB8(180.0f, 360.0f);
        pickup = moby_spawn_debris(player->moby, 2, 0xCDB, 0, *position, rotation, velocity, 0xFF, spin,
                               func_00472EB8(10.0f, 15.0f), 0xB4, 0, 0x90, 0);
        if (pickup != 0) {
            vars = pickup->vars;
            moby_update_bounds(pickup);
            func_00477558(pickup);
            pickup->f20 = 1;
            pickup->update = ammo_pickup_update;
            vars->f70 = -1;
            vars->f74 = -1;
            if (D_0021EEA8[0] != 0) {
                vars->f7C = func_0047B7E8(pickup->position);
            } else {
                vars->f7C = vu0_load_f((f32 *)((u8 *)pickup + 0x18));
            }
        }
    }
    return pickup;
}
