/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x1A4];
    u32 pressed;
} Pad;
typedef struct {
    u8 pad0[0x266D];
    u8 isLocal;
    u8 pad266E[0x2F00 - 0x266E];
    Pad *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 option;
} Driver;
typedef struct {
    u8 pad0[0x2FEA];
    u8 playerIndex;
} DriverIndex;
typedef struct {
    u8 pad0[0x2B8];
    Driver *driver;
} Seat;
typedef struct {
    u8 pad0[0x260];
    s32 zoomed;
    u8 pad264[4];
    Seat *seat;
    u8 pad26C[4];
    u8 camera[1];
} Vars;
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
} Vehicle;
typedef struct {
    u8 pad0[0xA8];
    u8 cameraOption[4];
} Options;

extern Options D_00171D38;
extern s32 D_00222B50[2];
f32 D_00222168[2] = {63.6f, 30.0f};
extern vu0_q D_00222130;
vu0_q *D_00222140 = &D_00222130;
extern void func_L00_005C2100(void *, void *, void *, void *, void *, s32, s32, f32);
extern void func_L01_00563CF0(void *, s32);
extern void func_0043A118(s32, s32, s32, f32, f32, f32, f32);

static __inline__ void rotate(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    *out = vu0_turn(*v, m);
}

static __inline__ void add_xyz(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* Drives the vehicle camera from the driver's pad and, for a local driver, applies it and sets
   the field of view; pad bit 4 toggles between the two view angles. */
void func_L01_004D6A58(Vehicle *vehicle) {
    Vars *vars = vehicle->vars;
    Driver *driver = vars->seat->driver;
    u8 option = D_00171D38.cameraOption[driver->option];
    vu0_q target;

    if (driver != 0 && (driver->pad->pressed & 4) != 0) {
        vars->zoomed ^= 1;
    }
    rotate(&target, D_00222140, vehicle->basis);
    add_xyz(&target, &target, &vehicle->position);
    func_L00_005C2100(vars->camera, driver->pad, &target, D_00222B50, &target, option, 0, 1.0f);
    if (driver->isLocal != 0) {
        s32 index = ((DriverIndex *)vars->seat->driver)->playerIndex;
        func_L01_00563CF0(vars->camera, index);
        func_0043A118(index, 0, 0, D_00222168[vars->zoomed] * 0.017453292f, 0.005f, 0.2f, 0.0f);
    }
}
