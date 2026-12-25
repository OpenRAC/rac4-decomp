/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x60];
    void *f60;
    u8 pad064[0xF8 - 0x64];
    u8 fF8;
    u8 pad0F9[0x288 - 0xF9];
    s32 f288;
    s32 f28C;
    u8 f290;
    u8 pad291[3];
    s32 f294;
    f32 f298;
    f32 f29C;
    f32 f2A0;
    f32 f2A4;
    s32 f2A8;
    s32 f2AC;
    s32 f2B0;
    s32 f2B4;
    f32 f2B8;
    f32 turn;
    Moby *f2C0;
    u8 f2C4;
    u8 f2C5;
    u8 f2C6;
    u8 pad2C7[0x2E0 - 0x2C7];
    vu0_q aim;
    u8 pad2F0[0x354 - 0x2F0];
    f32 f354;
} Vars;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x10];
    f32 scale;
} Class;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x54 - 0x36];
    u8 motion;
    u8 f55;
    u8 pad56[0x67 - 0x56];
    u8 mode;
    u8 pad68[8];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 entered;
    u8 padBF[0xF8 - 0xBF];
    f32 angle;
};

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 rotation[0x10];
} Player;

extern s32 D_L01_0021DE98;
extern s32 D_0021F218;
extern Player *D_003367B8[];

extern s32 func_00453CE8(s32 *);
extern f32 func_00454208(f32, f32);
extern f32 angle_distance(f32, f32);
extern void func_0046D160(void *, s32, vu0_q *);
extern void func_0046D258(void *, s32, vu0_q *);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472F70(void);
extern void func_00474148(void *, s32, s32, f32);
extern void func_00474368(void *, s32, s32);
extern f32 func_004767E0(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void sound_stop_by_index(s32, void *);
extern void func_004E2EF0(s32, s32, void *);
extern void hero_teleport(void *, void *, void *, s32, s32, s32, s32, s32);
extern Moby *shot_1b1e_spawn(void *, vu0_q *, vu0_q *, s32, s32, f32, f32, void *, s32, s32, f32);
extern s32 func_L01_004BD528(Moby *);
extern void func_L01_004BD778(Moby *);
extern void func_L01_004BD818(Moby *);
extern s32 func_L01_004BDA78(Moby *);
extern void func_L01_004BDC58(Moby *, s32);
extern void func_L01_004BDCC8(Moby *);
extern void func_L01_00595F50(Moby *, s32);
extern s32 func_L01_0062B6C0(s32, void *);

/* Whether this is the first update since the last change of state. */
static __inline__ s32 first_of_state(Moby *moby) {
    u8 entered = moby->entered;

    if ((entered ^ 1) & 1) {
        moby->entered = entered | 1;
        return 1;
    }
    return 0;
}

/* The same for the mode of the gun. */
static __inline__ s32 first_of_mode(Moby *moby) {
    u8 entered = moby->entered;

    if (!(entered & 0x20)) {
        moby->entered = entered | 0x20;
        return 1;
    }
    return 0;
}

/* A time of 60 updates a second in the 50 of this version. */
static __inline__ s32 frames(s32 time) {
    return (time * 5 + 2) / 6;
}

/* The size of an object against that of its kind. */
static __inline__ f32 scale_of(Moby *moby) {
    return moby->scale / moby->class->scale;
}

/* The distance of two points on the ground. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The distance of two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

static __inline__ s32 is_less(f32 value, f32 limit) {
    return value < limit;
}

/* Moves a point by a vector. */
static __inline__ void push(vu0_q *v, const vu0_q *by) {
    *v = vu0_add_xyz(*v, *by);
}

/* The direction from the moby to a point. */
static __inline__ f32 heading(Moby *moby, vu0_q point) {
    vu0_q position = moby->position;

    return func_00454208(vec_x(point) - vec_x(position), vec_y(point) - vec_y(position));
}

static __inline__ vu0_q quad(f32 x, f32 y, f32 z, f32 w) {
    return pcpyld_asm(pextlw_asm(vu0_word(w), vu0_word(z)), pextlw_asm(vu0_word(y), vu0_word(x)));
}

/* Runs a gun turret: its state picks the target and the way it turns, its mode loads and fires the gun. */
void func_L01_004BC878(Moby *moby) {
    Vars *vars = moby->vars;
    s32 shown;
    s32 vf15;

    if (func_L01_004BD528(moby)) {
        return;
    }
    if (func_L01_004BDA78(moby)) {
        return;
    }
    shown = 1;
    switch (moby->state) {
    case 1:
    case 8:
        if (first_of_state(moby)) {
            vars->f2B0 = func_00472E70(12, 50);
        }
        if (moby->mode != 0 && moby->mode != 6) {
            func_L01_00595F50(moby, 6);
        }
        if (vars->f2C6 != 0 && func_00453CE8(&vars->f2B0) && moby->mode == 0) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 2:
        if (first_of_state(moby)) {
            vars->f2B0 = func_00472E70(12, 50);
            vars->f2AC = func_00472E70(250, 500);
            vars->f2A8 = func_00472E70(50, 100);
            vars->f2B8 = moby->angle;
        }
        if (moby->mode == 0) {
            func_L01_00595F50(moby, 1);
        }
        if (moby->mode == 2) {
            func_004767E0(&moby->angle, vars->f2B8, &vars->turn, 0.010053097f, 0.0050265486f, 0.18849558f, 0);
            if (func_00453CE8(&vars->f2A8)) {
                vars->f2A8 = func_00472E70(50, 100);
                vars->f2B8 = func_00472F70();
            }
            if (func_00453CE8(&vars->f2AC)) {
                func_00474368(moby, 1, -1);
            }
            if (func_00453CE8(&vars->f2B0) && vars->f2C6 != 0) {
                func_00474368(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (first_of_state(moby)) {
            vars->f2AC = func_00472E70(250, 500);
        }
        shown = 0;
        if (moby->mode == 0) {
            func_L01_00595F50(moby, 1);
        }
        if (vars->f2C6 == 0) {
            if (func_00453CE8(&vars->f2AC) && moby->mode == 2) {
                func_00474368(moby, 2, -1);
                break;
            }
        } else {
            vars->f2AC = func_00472E70(4, 12);
        }
        if (moby->mode >= 2 && moby->mode <= 4) {
            func_004767E0(&moby->angle, heading(moby, vars->aim), &vars->turn, 0.010053097f, 0.0050265486f, 0.18849558f,
                          0);
            vars->f354 = -func_00454208(flat_distance(moby->position, vars->aim),
                                        vu0_lane_z(vars->aim) - vu0_lane_z(moby->position));
            if (moby->mode == 2 && angle_distance(moby->angle, heading(moby, vars->aim)) < 0.05235988f) {
                func_L01_00595F50(moby, 3);
            }
        }
        break;
    case 5:
        if (first_of_state(moby)) {
            func_L01_004BD778(moby);
            func_00474368(moby, 5, -1);
            first_of_state(moby);
            if (vars->f2C0 != NULL) {
                moby->scale = moby->class->scale * 0.0f;
            }
        }
        if (vars->f2C0 != NULL) {
            f32 scale;

            moby->scale = moby->class->scale * (moby->scale / moby->class->scale) + 0.01f;
            scale = scale_of(vars->f2C0);
            if (scale_of(moby) >= scale) {
                moby->scale = moby->class->scale * scale;
                func_00474368(moby, 1, -1);
            }
        } else {
            func_00474368(moby, 1, -1);
        }
        break;
    case 4:
        if (first_of_state(moby)) {
            func_L01_004BD818(moby);
        }
        break;
    case 6:
    case 7:
    case 9:
        break;
    }
    if (vars->turn > 0.0034906587f && func_L01_0062B6C0(1, moby) == 0) {
        func_004E2EF0(1, 4, moby);
    } else if (vars->turn <= 0.0034906587f) {
        sound_stop_by_index(1, moby);
    }
    if (moby->state != 4 && moby->state < 7) {
        switch (moby->mode) {
        case 0:
            if (moby->motion != 0) {
                func_00474148(moby, 0, 0, 0.0f);
                moby->f55 &= 0xEF;
                moby->f34 &= 0xEFFF;
            }
            moby->f98 = 0;
            break;
        case 1:
            if (func_L01_0062B6C0(0, moby) == 0) {
                func_004E2EF0(0, 4, moby);
            }
            if (moby->motion != 1) {
                func_00474148(moby, 1, 0, 0.0f);
                moby->f55 |= 0x10;
                moby->f34 &= 0xEFFF;
            }
            moby->f98 = 0;
            if (moby->f55 & 2) {
                Player *player;
                s32 i;

                for (i = 0, player = D_003367B8[0]; i < 10; player = D_003367B8[++i]) {
                    if (player != NULL) {
                        vu0_q middle = vu0_add_z(moby->position, vu0_float_x(moby->scale / moby->class->scale * 0.5f));
                        f32 way = distance(middle, player->position);
                        f32 range = moby->scale / moby->class->scale * 0.05f;

                        if ((u8)is_less(way, range)) {
                            vu0_q place;
                            f32 pair[2];

                            vu0_sin_cos(func_00472F70(), pair, vf15);
                            place = vu0_set_xyz(place, pcpyld_asm(vu0_pair_const_q(0, 0), vu0_quad_floats(pair[1] * range, pair[0] * range)));
                            push(&place, &player->position);
                            hero_teleport(player, &place, player->rotation, -1, 1, 1, 0, 1);
                        }
                    }
                }
                sound_stop_by_index(0, moby);
                func_L01_00595F50(moby, 2);
            }
            break;
        case 2:
            if (moby->motion != 2) {
                func_00474148(moby, 2, 0, 0.0f);
                moby->f55 &= 0xEF;
                moby->f34 |= 0x1000;
            }
            moby->f98 = moby->class->f10;
            break;
        case 3:
            if (first_of_mode(moby)) {
                vars->f2B4 = frames(vars->f28C);
            }
            if (moby->motion != 2) {
                func_00474148(moby, 2, 0, 0.0f);
                moby->f55 &= 0xEF;
                moby->f34 |= 0x1000;
            }
            moby->f98 = moby->class->f10;
            if (func_00453CE8(&vars->f2B4)) {
                func_L01_00595F50(moby, 4);
            }
            break;
        case 4:
            if (first_of_mode(moby)) {
                vars->f2C4 = vars->f290;
                moby->f34 |= 0x1000;
            }
            if (moby->motion != 3 && func_00453CE8(&vars->f294)) {
                vu0_q muzzle, speed;
                vu0_q matrix[4];

                if (moby->motion != 3) {
                    func_00474148(moby, 3, 0, 0.0f);
                }
                moby->f55 &= 0xEF;
                vars->f2B4 = frames(vars->f294);
                func_0046D258(moby, vars->f2C5, &muzzle);
                func_0046D160(moby, vars->f2C5, matrix);
                speed = vu0_scale_xyz(matrix[0], vu0_float_x(vars->f29C * 0.020000001f));
                if (++vars->f2C5 >= 4) {
                    vars->f2C5 = 0;
                }
                vars->f2C4--;
                shot_1b1e_spawn(moby, &muzzle, &speed, vars->fF8, 0x808080, vars->f2A0, vars->f298 * 0.12566371f,
                                  vars->f60,
                                  (D_L01_0021DE98 == 5 || D_L01_0021DE98 == 25) && D_0021F218 == 8 ? 150 : 75, 10, 1.0f);
                func_004E2EF0(2, 0, moby);
            } else if (moby->f55 & 2) {
                if (moby->motion != 2) {
                    func_00474148(moby, 2, 0, 0.0f);
                }
            }
            moby->f98 = moby->class->f10;
            if (vars->f2C4 == 0) {
                func_L01_00595F50(moby, 5);
            }
            break;
        case 5:
            if (first_of_mode(moby)) {
                vars->f2B4 = frames(vars->f288);
                moby->f34 |= 0x1000;
            }
            if (moby->motion != 2) {
                func_00474148(moby, 2, 0, 0.0f);
                moby->f55 &= 0xEF;
            }
            moby->f98 = moby->class->f10;
            if (func_00453CE8(&vars->f2B4)) {
                func_L01_00595F50(moby, 2);
            }
            break;
        case 6:
            if (func_L01_0062B6C0(0, moby) == 0) {
                func_004E2EF0(0, 4, moby);
            }
            func_004767E0(&moby->angle, vars->f2A4, &vars->turn, 0.010053097f, 0.0050265486f, 0.18849558f, 0);
            if (angle_distance(moby->angle, vars->f2A4) < 0.05235988f) {
                if (moby->motion != 4) {
                    func_00474148(moby, 4, 0, 0.0f);
                    moby->f55 |= 0x10;
                    moby->f34 &= 0xEFFF;
                }
                moby->f98 = 0;
                if (moby->f55 & 2) {
                    sound_stop_by_index(0, moby);
                    func_L01_00595F50(moby, 0);
                }
            }
            break;
        }
    }
    func_L01_004BDC58(moby, shown);
    func_L01_004BDCC8(moby);
}
