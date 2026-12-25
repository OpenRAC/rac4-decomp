/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0_acc.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Driver Driver;

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Driver *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Driver *);
} DriverVt;

typedef struct {
    vu0_q position;
    vu0_q rotation;
    u8 pad20[0x27B - 0x20];
    u8 f27B;
} Camera;

struct Driver {
    s32 f0;
    u8 pad4[0x14 - 4];
    DriverVt *f14;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    vu0_q fB0;
    u8 padC0[0x1A52 - 0xC0];
    u16 f1A52;
    u8 pad1A54[0x25CC - 0x1A54];
    s32 f25CC;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 f25D4;
    u8 pad25D8[0x266D - 0x25D8];
    u8 f266D;
    u8 pad266E[0x2EFC - 0x266E];
    Camera *f2EFC;
    u8 pad2F00[0x2F10 - 0x2F00];
    s32 f2F10;
};

typedef struct {
    u8 pad0[0xB0];
    vu0_q fB0;
    u8 padC0[0x1F0 - 0xC0];
    vu0_q f1F0;
    u8 pad200[0x204 - 0x200];
    f32 f204;
    f32 f208;
    u8 pad20C[0x224 - 0x20C];
    f32 f224;
    f32 f228;
    u8 pad22C[0x268 - 0x22C];
    f32 f268;
    u8 pad26C[4];
    union {
        vu0_q all;
        f32 f[4];
    } f270;
    u8 pad280[0x2B0 - 0x280];
    Moby *f2B0;
    u8 pad2B4[0x2B8 - 0x2B4];
    Driver *f2B8;
    u8 pad2BC[0x2D8 - 0x2BC];
    u32 f2D8;
    u8 pad2DC[0x2E0 - 0x2DC];
    u8 f2E0;
} Vehicle;

typedef struct {
    f32 *f0;
    u8 pad4[0x50 - 4];
    u8 f50[0x90 - 0x50];
    f32 f90;
    s32 f94;
    u8 pad98[0xA4 - 0x98];
    f32 fA4;
    u8 padA8[0xCB - 0xA8];
    u8 fCB;
    u8 fCC;
    u8 padCD[0x130 - 0xCD];
    Driver *f130;
    s32 f134;
    u8 pad138[0x140 - 0x138];
    u8 f140[2];
    u8 pad142[0x188 - 0x142];
    f32 f188;
    u8 pad18C[0x1A8 - 0x18C];
    f32 f1A8;
    u8 pad1AC[0x1C0 - 0x1AC];
    u8 f1C0[0x208 - 0x1C0];
    f32 f208;
    u8 pad20C[0x228 - 0x20C];
    f32 f228;
    u8 pad22C[0x244 - 0x22C];
    f32 f244;
    u8 pad248[0x250 - 0x248];
    f32 f250;
    u8 pad254[0x258 - 0x254];
    f32 f258;
    u8 pad25C[0x264 - 0x25C];
    s32 f264;
    Vehicle *f268;
    s32 f26C;
    u8 f270[0x320 - 0x270];
    f32 f320;
    f32 f324;
    f32 f328;
    u8 pad32C[0x330 - 0x32C];
    vu0_q f330;
    union {
        vu0_q all;
        f32 f[4];
    } f340;
    u16 f350;
    u16 f352;
    void (*f354)(void);
    u8 pad358[0x390 - 0x358];
    f32 f390;
    f32 f394;
    u8 pad398[0x39C - 0x398];
    s32 f39C;
    Driver *f3A0;
    u8 pad3A4[0x3A8 - 0x3A4];
    s32 f3A8;
} Vars;

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    union {
        vu0_q all;
        f32 f[4];
    } f10;
    u8 f20;
    u8 pad21[0x24 - 0x21];
    MobyClass *f24;
    u8 pad28[0x30 - 0x28];
    union {
        u64 all;
        struct {
            u8 f30;
            u8 pad31;
            s16 f32;
            u16 f34;
            u16 f36;
        } part;
    } f30;
    u8 pad38[0x55 - 0x38];
    u8 f55;
    u8 pad56[0x64 - 0x56];
    u8 f64;
    u8 pad65[0x67 - 0x65];
    u8 f67;
    u8 pad68[0x90 - 0x68];
    Vehicle *f90;
    u8 pad94[0x98 - 0x94];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *fAC;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF;
    vu0_q fC0[3];
    union {
        vu0_q all;
        f32 f[4];
    } fF0;
};

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Sound;

typedef struct {
    f32 value;
} FloatSetting;

typedef struct {
    s32 value;
} IntSetting;

typedef struct {
    vu0_q *value;
} VectorRef;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[16];
} Settings;

extern Settings D_00171DB8;
extern s32 *hero_count_ptr;
extern IntSetting D_0021EE54;
extern vu0_q *D_L01_00222190;
extern vu0_q vehicle_camera_offset[];
vu0_q *D_L01_002221F0 = vehicle_camera_offset;
extern vu0_q D_L01_00222200[];
VectorRef D_L01_00222210 = { D_L01_00222200 };
FloatSetting D_L01_00222214 = { -10.0f };
extern s32 D_L00_00222390[2];

extern void func_0046C6B0(Moby *);
extern void func_004740D0(Moby *, s32, f32);
extern f32 point_height_above_surface(vu0_q, Moby *, vu0_q *);
extern void func_L00_006ACEE0(Moby *, s32);
extern Vehicle *func_L01_006B21C8(s32, Moby *);
extern void func_L01_004D7930(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void func_L01_00522D40(s32, vu0_q, vu0_q *, s32, s32, s32);
extern void func_00458270(void *, vu0_q *, f32, f32, Moby *);
extern void aim_search_update(void);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern void func_L01_0059DF50(void *, vu0_q, vu0_q *, vu0_q *);
extern f32 func_00476080(f32 *, f32, f32);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_0053E0A0(Vehicle *, u32, u16, s32);
extern void func_L01_004D87D0(Moby *);
extern void func_L01_004D8F88(Moby *);
extern void func_L01_004D89D8(Moby *, s32);
extern void func_L01_004D8B20(Moby *);
extern void func_L01_004D84B0(Moby *);
extern void func_L01_004D8D58(Moby *);
extern Sound *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern f32 angle_spring_step(f32 *, f32 *, s32, f32, f32, f32, f32);
extern void func_L01_0053C428(s32, Moby *, u32, f32, vu0_q *, f32, f32, s32, s32, s32, f32, f32, f32, f32);
extern void joint_layer_update(Moby *, void *, s32, f32, f32);
extern void vehicle_spawn_damage_smoke(Vehicle *, Moby *);

/* 1 if a driver is in a state. */
static __inline__ s32 is_doing(Driver *driver, s32 state) {
    return driver->f25CC == state;
}

/* 1 if a driver is in a state and the flag of his camera is set. */
static __inline__ s64 is_held(Driver *driver, s32 state) {
    s64 r;

    if (driver->f2EFC != 0) {
        r = 0;
        if (driver->f2EFC->f27B) {
            r = is_doing(driver, state);
        }
    } else {
        r = 0;
    }
    return r;
}

/* 1 the first time it is asked in a state. */
static __inline__ s32 first_run(Moby *moby) {
    u8 f = moby->fBE;

    if ((f ^ 1) & 1) {
        moby->fBE = f | 1;
        return 1;
    }
    return 0;
}

/* Turns a vector by three rows. */
static __inline__ vu0_q turn(vu0_q v, const vu0_q *m) {
    s32 acc;
    vu0_q x = m[0], y = m[1], z = m[2];

    return vu0_turn4_row(v, x, y, z, vu0_unit_r(), acc);
}

/* The length of a vector. */
static __inline__ vu0_q length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_mul(v, v);

    return vu0_sqrt_into(vu0_sum_xyz(squares, vu0_ones()), saved, squares);
}

typedef struct {
    u8 set;
} Flag;

/* Whether two heights are close. */
static __inline__ s32 is_near(f32 a, f32 b, f32 limit) {
    Flag near;

    near.set = fabsf(a - b) <= limit;
    return near.set;
}

/* Copies the place of the body to the vehicle. */
static __inline__ void follow(Vehicle *vehicle, Moby *moby, Vars *vars) {
    vehicle->f1F0 = moby->f10.all;
    vehicle->f208 = moby->fF0.f[2];
    vehicle->f204 = vars->f250;
}

/* Lets the driver go and stops the engine sound. */
#define RELEASE(moby, vars, sound)                                              \
    func_L01_004D87D0(moby);                                                    \
    func_L01_004D8F88(moby);                                                    \
    func_00474368(moby, 5, -1);                                                 \
    sound = func_004546C8((vars)->f264);                                        \
    if (sound != 0 && (moby) == sound->f1C && sound->f10) {                     \
        func_004E2A48((vars)->f264);                                            \
        (vars)->f264 = -1;                                                      \
    }

/* Per-frame update of a vehicle's body: sets it up, waits for a driver, rises with him, drives, or follows a remote one. */
void func_L01_004D79A8(Moby *moby) {
    Vars *vars = moby->fAC;
    Vehicle *vehicle = vars->f268;
    Driver *driver;
    Sound *sound;
    vu0_q place;

    if (vars->fCB == 1) {
        func_0046C6B0(moby);
        return;
    }
    driver = 0;
    moby->f55 |= 0x10;
    if (vehicle != 0) {
        driver = vehicle->f2B8;
        vehicle->f2E0 = 0;
        if (driver != 0) {
            vars->f130 = driver;
        }
        if (vars->f134 == 0) {
            vehicle->f2D8 = (vehicle->f2D8 & 0xFFFFFDFF) | 0x500;
        } else if (vars->f134 == 1) {
            vehicle->f2D8 = (vehicle->f2D8 & 0xFFFFFEFF) | 0x600;
        } else {
            vehicle->f2D8 = vehicle->f2D8 & 0xFFFFFCFF;
        }
    }
    if (*hero_count_ptr >= 2) {
        moby->f64 = 1;
    }
    switch (moby->f20) {
    case 0: {
        Vars *own = moby->fAC;

        own->f0 = &own->f90;
        if ((moby->f30.all & 0x104100000000ULL) == 0x4100000000ULL && moby->f98 == 0) {
            moby->f30.part.f34 |= 0x4020;
        } else {
            moby->f30.part.f34 |= 0x5020;
        }
        own->f94 = 200;
        own->fCC = 3;
        own->f90 = 200.0f;
        own->fA4 = 2.0f;
        moby->f24->f46 = 5;
        func_004740D0(moby, 2, 0.0f);
        point_height_above_surface(moby->f10.all, moby, &moby->f10.all);
        moby->fBE &= 0xE7;
        func_L00_006ACEE0(moby, -1);
        vehicle = func_L01_006B21C8(0x10C2, moby);
        own->f268 = vehicle;
        own->f134 = 10;
        moby->f90 = vehicle;
        moby->f30.part.f32 = 0x1FF;
        moby->f30.part.f30 = 0xFF;
        func_L01_004D7930(moby);
        func_00474368(moby, 1, -1);
        break;
    }
    case 5:
        follow(vehicle, moby, vars);
    case 1:
        if (moby->f55 & 2) {
            func_004740D0(moby, 2, 0.0f);
        }
        if (moby->f20 == 1) {
            if (driver != 0 && driver->f266D != 0) {
                vu0_turn_held(*D_L01_00222190, moby->fC0);
                driver->f14->f3C(driver, 0x98, 1, 0, 1);
                vars->f26C = driver->f14->f4C(driver);
                func_L01_00522D40(vars->f26C, driver->f2EFC->position, &driver->f2EFC->rotation, 3, 0x3C, 0);
                place = turn(*D_L01_002221F0, moby->fC0);
                place = vu0_add_xyz(place, moby->f10.all);
                func_00458270(vars->f270, &place, moby->fF0.f[2], 0.0f, moby);
                if (D_00171DB8.fA8[vehicle->f2B8->f2F10] == 0) {
                    vars->f350 |= 8;
                }
                vars->f324 = 1.0471976f;
                vars->f328 = -0.87266463f;
                vars->f340.f[1] = D_L01_00222214.value * 0.017453292f;
                vars->f390 = 102.00001f;
                vu0_store_x(&vars->f394, length_xyz(*D_L01_00222210.value));
                vars->f352 = driver->f1A52;
                vars->f39C = vars->f26C;
                vars->f3A8 = driver->f2F10;
                vars->f3A0 = driver;
                if (D_0021EE54.value == 1) {
                    vars->f354 = aim_search_update;
                }
                vars->f330 = *D_L01_00222210.value;
                vars->f340.all = *(vu0_q *)D_L00_00222390;
                func_00474368(moby, 2, -1);
                func_004740D0(moby, 2, 0.0f);
                break;
            } else if (vehicle->f2B8 != 0) {
                vehicle->f2B8->f14->f3C(vehicle->f2B8, 0x98, 1, 0, 1);
                func_00474368(moby, 3, -1);
                func_004740D0(moby, 2, 0.0f);
                break;
            }
        }
        {
            f32 z;
            vu0_q old = moby->f10.all;

            if (fabsf(vec_z(old) - vu0_lane_z(vehicle->f270.all) + 1.0f) > 0.01f) {
                z = vec_z(old);
                math_approach_accel(&z, &vars->f258, vu0_load_f(&vehicle->f270.f[2]) - 1.0f, 0.00080000004f, 0.00080000004f, 0.040000003f);
                moby->f10.all = vu0_set_z(moby->f10.all, vu0_load_x(z));
                func_L01_0059DF50(vars->f50, vu0_sub_xyz(moby->f10.all, old), &moby->fF0.all, &moby->fF0.all);
            } else if (moby->f20 == 5) {
                func_00474368(moby, 1, -1);
            }
        }
        if (vars->f140[1] != 0) {
            func_00476080(&vars->f250, 0.0f, 0.030000001f);
            vars->f228 = vars->f1A8 = vars->f250;
        }
        break;
    case 2: {
        f32 z;

        if (first_run(moby)) {
            func_004E2EF0(3, 0, moby);
            vars->f250 = 0.0f;
        }
        z = vu0_lane_z(moby->f10.all);
        math_approach_accel(&z, &vars->f258, vu0_lane_at(&vehicle->f270.f[2]), 0.0024f, 0.0024f, 0.120000005f);
        moby->f10.all = vu0_set_z(moby->f10.all, vu0_load_x(z));
        if (vehicle->f2B8 == 0 || (is_held(vehicle->f2B8, 0x31) & 0xFF)) {
            if (vehicle->f2B8 != 0 && (is_held(vehicle->f2B8, 0x31) & 0xFF) && vehicle->f2B8->f266D != 0) {
                func_0053E0A0(vehicle, vehicle->f2B8->f0, 4, -1);
            }
            RELEASE(moby, vars, sound)
        } else {
            func_L01_004D89D8(moby, 0);
            func_L01_004D8F88(moby);
            func_L01_004D8B20(moby);
            func_L01_004D84B0(moby);
            follow(vehicle, moby, vars);
            if (is_near(vu0_lane_z(moby->f10.all), vu0_lane_z(vehicle->f270.all), vars->f258)) {
                func_00474368(moby, 4, -1);
            }
        }
        break;
    }
    case 3: {
        f32 z;

        z = vu0_lane_z(moby->f10.all);
        func_00476080(&z, vu0_load_f((f32 *)&vehicle->fB0 + 2), 0.080000006f);
        moby->f10.all = vu0_set_z(moby->f10.all, vu0_load_x(z));
        angle_spring_step(&moby->fF0.f[2], &vehicle->f268, 0, vehicle->f228, 0.072000004f, 0.21600002f, 0.09424779f);
        if (vehicle->f2B8 == 0) {
            func_00474368(moby, 1, -1);
        } else {
            vehicle->f2B8->fA0 = vu0_add_xyz(vu0_turn(*D_L01_00222190, moby->fC0), moby->f10.all);
            vehicle->f2B8->fB0 = moby->fF0.all;
        }
        math_approach_accel(&vars->f188, &vars->f244, vehicle->f224, 0.0016000001f, 0.0016000001f, 0.120000005f);
        math_approach_accel(&vars->f208, &vars->f244, vehicle->f224, 0.0016000001f, 0.0016000001f, 0.120000005f);
        vars->f1A8 = vars->f188;
        vars->f228 = vars->f208;
        func_L01_004D8D58(moby);
        break;
    }
    case 4:
        if (vehicle->f2B0->f67 == 10) {
            break;
        }
        if (vars->f320 >= 0.98f) {
            func_L01_0053C428(vars->f26C, moby, 0x600F0FFF, 1.0f, 0, 0.0f, 90.0f, 0x57, -1, 4, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            func_L01_0053C428(vars->f26C, moby, 0x600FFF0F, 1.0f, 0, 0.0f, 90.0f, 0x57, -1, 4, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        if (vehicle->f2B8 == 0 || (is_held(vehicle->f2B8, 0x31) & 0xFF) || vehicle->f2B8->f25D4 == 0x14) {
            if (vehicle->f2B8 != 0 && vehicle->f2B8->f266D != 0 &&
                ((is_held(vehicle->f2B8, 0x31) & 0xFF) || vehicle->f2B8->f25D4 == 0x14)) {
                func_0053E0A0(vehicle, vehicle->f2B8->f0, 4, -1);
            }
            RELEASE(moby, vars, sound)
        } else {
            func_L01_004D89D8(moby, 1);
            func_L01_004D8F88(moby);
            func_L01_004D8B20(moby);
            func_L01_004D84B0(moby);
            follow(vehicle, moby, vars);
            vehicle->f2D8 |= 0x800;
        }
        break;
    case 6:
    case 7:
        break;
    }
    joint_layer_update(moby, vars->f140, 0, 1.0f, 0.0f);
    joint_layer_update(moby, vars->f1C0, 1, 1.0f, 0.0f);
    vehicle_spawn_damage_smoke(vehicle, moby);
}
