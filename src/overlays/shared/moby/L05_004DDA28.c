/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0_acc.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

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
    u8 padC0[0x39C - 0xC0];
    s16 f39C;
    u8 pad39E[0x1A52 - 0x39E];
    u16 f1A52;
    u8 pad1A54[0x25CC - 0x1A54];
    s32 f25CC;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 f25D4;
    u8 pad25D8[0x266D - 0x25D8];
    u8 f266D;
    u8 pad266E[0x2EF4 - 0x266E];
    s32 f2EF4;
    u8 pad2EF8[4];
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

/* Something a vehicle can shoot at. */
typedef struct {
    vu0_q f0;
    void *f10;
    u8 pad14[0x3F - 0x14];
    u8 f3F;
} Target;

typedef struct {
    u8 pad0[0x60];
    u16 f60;
} Reaction;

typedef struct {
    s32 f0;
} Link;

typedef struct {
    u8 pad0[0xCB];
    u8 fCB;
    u8 padCC[0x130 - 0xCC];
    vu0_q f130;
    Driver *f140;
    void *f144;
    s32 f148;
    u8 pad14C[0x14E - 0x14C];
    s16 f14E;
    u8 f150[2];
    u8 pad152[0x1B8 - 0x152];
    f32 f1B8;
    u8 pad1BC[0x1D0 - 0x1BC];
    u8 f1D0[0x238 - 0x1D0];
    f32 f238;
    u8 pad23C[0x260 - 0x23C];
    f32 f260;
    u8 pad264[0x268 - 0x264];
    f32 f268;
    u8 pad26C[0x272 - 0x26C];
    u8 f272;
    u8 f273;
    s32 f274;
    Vehicle *f278;
    s32 f27C;
    u8 f280[0x2B0 - 0x280];
    vu0_q f2B0;
    u8 pad2C0[0x30C - 0x2C0];
    void *f30C;
    u8 pad310[0x330 - 0x310];
    f32 f330;
    f32 f334;
    f32 f338;
    u8 pad33C[0x340 - 0x33C];
    vu0_q f340;
    union {
        vu0_q all;
        f32 f[4];
    } f350;
    u16 f360;
    u16 f362;
    void (*f364)(void);
    u8 pad368[0x3A0 - 0x368];
    f32 f3A0;
    f32 f3A4;
    u8 pad3A8[0x3AC - 0x3A8];
    s32 f3AC;
    Driver *f3B0;
    u8 pad3B4[0x3B8 - 0x3B4];
    s32 f3B8;
} Vars;

/* A member of a squad. */
typedef struct {
    u8 pad0[0x672];
    u8 f672;
    u8 pad673[0x679 - 0x673];
    u8 f679;
    u8 pad67A[0x688 - 0x67A];
    u8 f688;
    u8 pad689[0x6D4 - 0x689];
    s32 f6D4;
} Member;

typedef struct {
    u8 pad0[0xAC];
    Member *fAC;
} MemberMoby;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[0x50 - 0x1C];
    s32 f50;
    u8 pad54[0x1D0 - 0x54];
    MemberMoby *f1D0[4];
    struct {
        u8 busy;
        u8 pad1[3];
    } f1E0[4];
} Squad;

struct Moby {
    u8 pad0[0x10];
    union {
        vu0_q all;
        f32 f[4];
    } f10;
    u8 f20;
    u8 pad21[0x24 - 0x21];
    s32 f24;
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
    u8 pad68;
    u8 f69;
    u16 f6A;
    u8 pad6C[0x90 - 0x6C];
    s32 f90;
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

typedef struct {
    vu0_q *axis;
} AxisRef;

/* A place on the stack that is handed on by address. */
typedef struct {
    vu0_q at;
} Place;

extern Settings D_00171D38;
extern s32 *hero_count_ptr;
extern IntSetting game_frame_count;
extern s32 current_level;
extern IntSetting D_0021E694;
extern IntSetting D_0021E698;
extern vu0_q D_00222290[];
AxisRef D_002222A0 = { D_00222290 };
extern vu0_q D_002222B0[];
AxisRef D_002222C0 = { D_002222B0 };
extern vu0_q D_002222D0[];
AxisRef D_002222E0 = { D_002222D0 };
FloatSetting D_002222E4 = { -10.0f };
extern s32 zero_vector[2];
extern s16 D_00247C8C[];

extern s32 color_mix(s32, s32, f32);
extern Sound *sound_from_handle(s16);
extern void func_00457A58(void *, vu0_q *, f32, f32, Moby *);
extern Link *func_0045D090(void *);
extern void message_request_once(s32, s32, s32);
extern void moby_delete(Moby *);
extern void moby_set_anim_frame(Moby *, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_spring_step(f32 *, f32 *, s32, f32, f32, f32, f32);
extern Reaction *func_00476660(void *);
extern Target *func_0047BBD8(void *);
extern void func_0047BC80(void *);
extern Squad *func_0047D4E8(void);
extern u8 func_00483368(void *);
extern f32 func_00488A58(void *);
extern void sound_stop_handle(s32);
extern void hero_teleport(Driver *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void func_0053CCF0(Vehicle *, u32, u16, s32);
extern void func_00666450(void);
extern void func_L00_005E9AA8(vu0_q *, vu0_q *, f32);
extern void func_L00_005F1778(void *, vu0_q *, s32);
extern void func_L01_00520A98(s32, vu0_q, vu0_q *, s32, s32, s32);
extern void func_L01_00539B70(s32, Moby *, u32, f32, vu0_q *, f32, f32, s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_0056CCC8(s32, void *, s32);
extern s32 func_L01_0056CDB0(Moby *);
extern void joint_layer_update(Moby *, void *, s32, f32, f32);
extern s32 func_L01_005A2F40(void *, void *);
extern f32 func_L01_0064EEA8(f32);
extern vu0_q projectile_lead_target(Moby *, void *, vu0_q, f32, f32);
extern void vehicle_spawn_damage_smoke(Vehicle *, Moby *);
extern s32 func_L01_006B36F8(Moby *, s32, s32);
extern void func_L05_004DEB20(Moby *);
extern void func_L05_004DECF8(Moby *);
extern void func_L05_004DF018(Moby *);
extern void func_L05_004DF188(Moby *);
extern void turret_camera_update(Moby *, s32);
extern void turret_fire_guns(Moby *);
extern void func_L05_004DF9A0(Moby *, s32, s32);
extern void func_L05_004DFC28(Moby *);
extern void func_L05_004DFC38(Moby *);
extern void func_L05_004DFD60(Moby *);

/* Makes the three rows of a basis from its angles. */
static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->fC0[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->fC0[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->fC0[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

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
    vehicle->f204 = vars->f260;
}

/* A part of a whole. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* A value kept between 0 and 1. */
static __inline__ f32 limited(f32 x) {
    x = x < 1.0f ? x : 1.0f;
    return x > 0.0f ? x : 0.0f;
}

/* Stops the engine sound. */
#define STOP_SOUND(moby, vars, sound)                                           \
    sound = func_00453EB0((vars)->f274);                                        \
    if (sound != 0 && (moby) == sound->f1C && sound->f10) {                     \
        func_004E1AE8((vars)->f274);                                            \
        (vars)->f274 = -1;                                                      \
    }

/*
 * Per-frame update of a vehicle that can also drive and shoot by itself: takes a waiting player in, waits for a driver, rises, then either
 * drives with the player and draws its beams, or aims and fires at its target.
 */
void func_L05_004DDA28(Moby *moby) {
    Vars *vars = moby->fAC;
    Vehicle *vehicle = vars->f278;
    Driver *driver;
    Sound *sound;

    if (vars->fCB == 1) {
        moby_delete(moby);
        return;
    }
    driver = 0;
    moby->f55 |= 0x10;
    if (vehicle != 0) {
        if (moby->f20 != 0 && vars->f272 != 0 && vehicle->f2B8 == 0) {
            if (func_L01_006B36F8(moby, 1, 0) != 0) {
                Place place;

                vars->f14E = 0;
                vars->f272 = 0;
                euler_basis(moby, moby->fF0.f);
                place.at = vu0_turn_point(*D_002222A0.axis, moby->fC0, moby->f10.all);
                driver = vehicle->f2B8;
                if (driver != 0) {
                    s32 kept = driver->f2EF4;

                    driver->f2EF4 = 0;
                    hero_teleport(driver, &place.at, &moby->fF0.all, 0x98, 1, 1, 0, 1);
                    driver->f2EF4 = kept;
                }
            }
        }
        driver = vehicle->f2B8;
        vehicle->f2E0 = 0;
        if (driver != 0) {
            vars->f140 = driver;
            driver->f39C = 2;
        }
        if (vars->f148 == 0) {
            vehicle->f2D8 = (vehicle->f2D8 & 0xFFFFFDFF) | 0x500;
        } else if (vars->f148 == 1) {
            vehicle->f2D8 = (vehicle->f2D8 & 0xFFFFFEFF) | 0x600;
        } else {
            vehicle->f2D8 = vehicle->f2D8 & 0xFFFFFCFF;
        }
    }
    if (*hero_count_ptr >= 2) {
        moby->f64 = 1;
    }
    switch (moby->f20) {
    case 0:
        if ((D_0021E694.value != 0 || D_0021E698.value != 1) && vars->f273 != 0) {
            moby_delete(moby);
            return;
        }
        func_L05_004DEB20(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
    case 2:
    case 7:
        if (moby->f55 & 2) {
            moby_set_anim_frame(moby, 2, 0.0f);
        }
        if (moby->f20 == 1 || moby->f20 == 2) {
            if (driver != 0 && driver->f266D != 0) {
                vu0_q place;

                vu0_turn_held(*D_002222A0.axis, moby->fC0);
                driver->f14->f3C(driver, 0x98, 1, 0, 1);
                vars->f27C = driver->f14->f4C(driver);
                func_L01_00520A98(driver->f14->f4C(driver), driver->f2EFC->position, &driver->f2EFC->rotation, 3, 0x3C, 0);
                place = turn(*D_002222C0.axis, moby->fC0);
                place = vu0_add_xyz(place, moby->f10.all);
                func_00457A58(vars->f280, &place, moby->fF0.f[2], 0.0f, moby);
                if (D_00171D38.fA8[vehicle->f2B8->f2F10] == 0) {
                    vars->f360 |= 8;
                }
                vars->f360 |= 1;
                vars->f334 = 1.0471976f;
                vars->f338 = -0.87266463f;
                vars->f350.f[1] = D_002222E4.value * 0.017453292f;
                vars->f3A0 = 120.0f;
                vu0_store_x(&vars->f3A4, length_xyz(*D_002222E0.axis));
                vars->f362 = driver->f1A52;
                vars->f3AC = driver->f14->f4C(driver);
                vars->f3B8 = driver->f2F10;
                vars->f3B0 = driver;
                if (D_0021E694.value == 1) {
                    vars->f364 = func_00666450;
                }
                vars->f340 = *D_002222E0.axis;
                vars->f350.all = *(vu0_q *)zero_vector;
                vars->f144 = 0;
                moby_set_state(moby, 3, -1);
                moby_set_anim_frame(moby, 2, 0.0f);
                break;
            } else if (vehicle->f2B8 != 0) {
                vehicle->f2B8->f14->f3C(vehicle->f2B8, 0x98, 1, 0, 1);
                moby_set_state(moby, 4, -1);
                moby_set_anim_frame(moby, 2, 0.0f);
                break;
            }
        }
        {
            f32 z;

            if (fabsf(vu0_lane_z(moby->f10.all) - vu0_lane_z(vehicle->f270.all) + 1.0f) > 0.01f) {
                z = vu0_lane_z(moby->f10.all);
                math_approach_accel(&z, &vars->f268, vu0_load_f(&vehicle->f270.f[2]) - 1.0f, 0.00055555557f, 0.00055555557f, 0.033333335f);
                moby->f10.all = vu0_set_z(moby->f10.all, vu0_load_x(z));
            } else if (moby->f20 == 7) {
                moby_set_state(moby, 1, -1);
            }
        }
        if (vars->f150[1] != 0) {
            math_approach(&vars->f260, 0.0f, 0.025f);
            vars->f238 = vars->f1B8 = vars->f260;
        }
        break;
    case 3: {
        f32 z;

        if (first_run(moby)) {
            vars->f260 = 0.0f;
        }
        z = vu0_lane_z(moby->f10.all);
        math_approach_accel(&z, &vars->f268, vu0_lane_at(&vehicle->f270.f[2]), 0.0016666667f, 0.0016666667f, 0.10000001f);
        moby->f10.all = vu0_set_z(moby->f10.all, vu0_load_x(z));
        if (vars->f144 != 0) {
            Target *target = func_0047BBD8(vars->f144);

            if (target != 0 && func_L01_005A2F40(vars->f144, target)) {
                vars->f130 = target->f0;
            } else {
                vars->f130 = vu0_add_xyz(moby->f10.all, vu0_scale_lit(moby->fC0[0], 5.0f));
            }
            moby->f6A = 0;
            moby->f69 = 1;
            func_L05_004DFD60(moby);
            func_L05_004DF9A0(moby, 0, 0);
            func_L05_004DF018(moby);
        } else if (vehicle->f2B8 == 0 || (is_held(vehicle->f2B8, 0x31) & 0xFF)) {
            if (vehicle->f2B8 != 0 && (is_held(vehicle->f2B8, 0x31) & 0xFF) && vehicle->f2B8->f266D != 0) {
                func_0053CCF0(vehicle, vehicle->f2B8->f0, 4, -1);
            }
            func_L05_004DF188(moby);
            moby_set_state(moby, 7, -1);
            STOP_SOUND(moby, vars, sound)
            break;
        } else {
            turret_camera_update(moby, 0);
            func_L05_004DFC38(moby);
            turret_fire_guns(moby);
            func_L05_004DECF8(moby);
        }
        if (is_near(vu0_lane_z(moby->f10.all), vu0_lane_z(vehicle->f270.all), vars->f268)) {
            STOP_SOUND(moby, vars, sound)
            if (vars->f144 != 0) {
                moby_set_state(moby, 6, -1);
            } else {
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    }
    case 4:
        func_L00_005E9AA8(&moby->f10.all, &vehicle->fB0, 0.033333335f);
        angle_spring_step(&moby->fF0.f[2], &vehicle->f268, 0, vehicle->f228, 0.025f, 0.15f, 0.0523598827f);
        if (vehicle->f2B8 == 0) {
            moby_set_state(moby, 1, -1);
        } else {
            vehicle->f2B8->fA0 = vu0_add_xyz(vu0_turn(*D_002222A0.axis, moby->fC0), moby->f10.all);
            vehicle->f2B8->fB0 = moby->fF0.all;
        }
        vars->f1B8 = vehicle->f224;
        vars->f238 = vehicle->f224;
        func_L05_004DFC28(moby);
        break;
    case 5:
        if (first_run(moby)) {
            moby->f30.part.f36 &= 0xFFEF;
        }
        if (vehicle->f2B0->f67 == 10) {
            break;
        }
        if (vars->f330 >= 0.9f) {
            vu0_q target;
            f32 level, far;
            s32 color;

            func_L01_00539B70(vars->f27C, moby, 0x600F0FFF, 1.0f, 0, 0.0f, 90.0f, 0x57, -1, 4, 0.5f, 0.5f, 40.0f, 40.0f);
            func_L00_005F1778(vars->f30C, &target, 0);
            level = vars->f330 - 0.9f;
            level = ratio(level, 1.0f - 0.9f);
            color = color_mix(0xFF0FFFFF, 0xFF0F0FFF, limited(level));
            far = ratio(vu0_read_x(length_xyz(vu0_sub_xyz(vars->f2B0, target))), 150.0f);
            func_L01_00539B70(vars->f27C, moby, color, fabs_asm(0.9f - far * 0.65f), &target, 0.0f, 90.0f,
                              0x26, -1, 4, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            func_L01_00539B70(vars->f27C, moby, 0x600FFF0F, 1.0f, 0, 0.0f, 90.0f, 0x57, -1, 4, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        if (vehicle->f2B8 == 0 || (is_held(vehicle->f2B8, 0x31) & 0xFF) || vehicle->f2B8->f25D4 == 0x14) {
            if (vehicle->f2B8 != 0 && vehicle->f2B8->f266D != 0 &&
                ((is_held(vehicle->f2B8, 0x31) & 0xFF) || vehicle->f2B8->f25D4 == 0x14)) {
                func_0053CCF0(vehicle, vehicle->f2B8->f0, 4, -1);
            }
            if (current_level >= 7 && D_00247C8C[0] == 0) {
                s32 i;

                for (i = 0; i < 4; i++) {
                    MemberMoby *body = func_0047D4E8()->f1D0[i];

                    if (body != 0) {
                        Member *member = body->fAC;
                        Squad *squad = func_0047D4E8();

                        if (((squad->f1E0[member->f672].busy ^ 1) & 1) && member->f679 == 1 && member->f688 == 0) {
                            squad->f18 = game_frame_count.value;
                            member->f6D4 = 0x2723;
                            squad->f50 = game_frame_count.value;
                            message_request_once(0x2723, 0xCB, 2);
                            break;
                        }
                    }
                }
            }
            func_L05_004DF188(moby);
            moby->f30.part.f36 |= 0x10;
            moby_set_state(moby, 7, -1);
            STOP_SOUND(moby, vars, sound)
        } else {
            turret_camera_update(moby, 1);
            func_L05_004DFC38(moby);
            turret_fire_guns(moby);
            func_L05_004DECF8(moby);
            follow(vehicle, moby, vars);
            vehicle->f2D8 |= 0x800;
        }
        break;
    case 6: {
        void *enemy;
        Target *target;
        Link *link;
        s32 reacting;
        s32 dead;

        if (vehicle->f2B0->f67 == 10) {
            break;
        }
        enemy = vars->f144;
        target = func_0047BBD8(enemy);
        link = func_0045D090(enemy);
        reacting = func_00476660(enemy)->f60 != 0;
        dead = func_00488A58(enemy) == 0.0f;
        if (target != 0) {
            if (target->f10 != 0) {
                f32 speed = func_L01_0064EEA8(1.2500001f);

                target->f0 = projectile_lead_target(moby, target->f10, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), speed, 0.0f);
            }
            switch (moby->f69) {
            case 1:
                vars->f130 = vu0_add_xyz(moby->f10.all, vu0_scale_lit(moby->fC0[0], 5.0f));
                if (func_L01_005A2F40(enemy, target) && !dead) {
                    moby->f69 = 2;
                    moby->f6A = 0;
                }
                break;
            case 2:
                vars->f130 = target->f0;
                if (moby->f6A > 90 && target->f3F != 0) {
                    if (link == 0 || link->f0 == 0 || func_L01_0056CCC8(link->f0, enemy, 0)) {
                        moby->f69 = 3;
                        moby->f6A = 0;
                    }
                }
                if (!func_L01_005A2F40(enemy, target) || dead) {
                    moby->f69 = 1;
                    moby->f6A = 0;
                }
                break;
            case 3:
                vars->f130 = target->f0;
                if (target->f3F == 0 || moby->f6A > 120 || func_00483368(enemy) || dead) {
                    moby->f69 = 2;
                    moby->f6A = 0;
                    func_L01_0056CDB0(moby);
                    func_0047BC80(enemy);
                }
                break;
            }
            func_L05_004DFD60(moby);
            func_L05_004DF9A0(moby, moby->f69 == 3, reacting);
            func_L05_004DF018(moby);
            follow(vehicle, moby, vars);
            vehicle->f2D8 |= 0x800;
        }
        break;
    }
    case 8:
    case 9:
        break;
    }
    joint_layer_update(moby, vars->f150, 0, 1.0f, 0.0f);
    joint_layer_update(moby, vars->f1D0, 1, 1.0f, 0.0f);
    vehicle_spawn_damage_smoke(vehicle, moby);
}
