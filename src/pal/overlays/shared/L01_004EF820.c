/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct Moby Moby;

typedef struct {
    s32 held;
} Buttons;

typedef struct {
    u8 pad0[0x2D8];
    s32 f2D8;
    u8 pad2DC[0x338 - 0x2DC];
    f32 f338;
} Rider;

typedef struct {
    vu0_q (*way)(Moby *);
    s32 (*buttons)(Moby *);
} Control;

typedef struct {
    s32 f0;
    Rider *(*hero)(Moby *);
    Rider *(*rider)(Moby *);
    Moby *(*driver)(Moby *);
    Control *(*control)(Moby *);
    void (*mark)(Moby *, s32);
} Methods;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x20 - 0x1C];
    s32 f20;
    u8 pad24[0x3B - 0x24];
    u8 f3B;
    u8 pad3C[0x42 - 0x3C];
    u8 f42;
    u8 f43;
    u8 pad44[0x4C - 0x44];
    Methods *methods;
    s32 wheel[2];
    u8 pad58[0x68 - 0x58];
    f32 f68[2];
    u8 pad70[0xD0 - 0x70];
    Moby *parts[4];
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *owner;
    s16 kind;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
    u8 padF0[0x100 - 0xF0];
};

typedef struct {
    vu0_q direction;
    void *source;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 kind;
    f32 damage;
    s32 f20;
} Damage;

typedef struct {
    f32 f0;
    s32 f4;
    u8 pad8[0x18 - 8];
    s32 f18;
    u8 pad1C[0x24 - 0x1C];
    s16 f24;
    u8 pad26[0x2A - 0x26];
    s16 f2A;
} Health;

typedef struct {
    u32 id;
} Guber;

extern s32 D_0021DE40;
extern s32 D_0021DE98;
extern u8 D_0021DEBE;
extern s32 D_0021EE54;
extern u32 D_00220C20;
extern u32 D_00220C28;
extern Moby *D_002214F4;
extern Moby *D_L01_00247900[];
extern f32 D_L01_003BACA0[];

extern s32 func_00453D80(void *);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern void func_00474368(Moby *, s32, s32);
extern void func_00474B88(Damage *, Moby *, s32, vu0_q, f32);
extern void func_00474D60(Moby *, Damage *);
extern Health *func_00476F70(Moby *);
extern vu0_q func_004FF098(vu0_q, f32);
extern Guber *func_005123A0(Moby *);
extern Rider *func_0053E038(Moby *);
extern s32 func_L00_005A81B0(vu0_q *, s32, Moby *, void *, f32);
extern s32 func_L01_004EFFB0(Moby *, Vars *);
extern void func_L01_004F0078(Moby *, Vars *, Rider *, vu0_q *, s32 *);
extern void func_L01_004F04E8(Moby *, Vars *);
extern s32 func_L01_004F1C30(Moby *);
extern s32 func_L01_004F1F30(f32, Moby *, Vars *, f32, f32);
extern void func_L01_004F1FA8(Moby *, Vars *);
extern void func_L01_004F3238(Moby *, Vars *, vu0_q *, s32);
extern void func_L01_004F49C0(Moby *, Vars *, s32);
extern void func_L01_004F7940(Moby *, Vars *);
extern void func_L01_004F7980(Moby *, Vars *);
extern void func_L01_004F7A00(Moby *, Vars *);
extern void func_L01_0058CDE8(Moby *);
extern s32 func_L01_00595A80(Moby *);
extern void func_L01_006B8778(Moby *);
extern void func_L01_006B8838(Moby *);

/* The square of the distance between two points. */
static __inline__ f32 square_distance(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q gap = vu0_sub_xyz(a, b);

    gap = vu0_sum_lo_xyz(vu0_square(gap), vu0_ones());
    saved[0] = gap;
    return vu0_read_x(gap);
}

/* The player that an object belongs to, 0 for none. */
static __inline__ Guber *player_of(Moby *moby) {
    Guber *object = func_005123A0(moby);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->id & D_00220C28) >> D_00220C20) == 0 ? object : 0;
    }
    return player;
}

/* Updates a vehicle: its engine, the way its driver steers, and what its wheels run over. */
void func_L01_004EF820(Moby *moby) {
    Vars *vars;
    Moby *owner;
    Methods *methods;
    Rider *hero, *rider;
    vu0_q before;
    s32 ok, i;

    if (moby->state == 0) {
        func_00474368(moby, 1, -1);
        func_L01_0058CDE8(moby);
        return;
    }
    vars = moby->vars;
    owner = moby->owner;
    methods = vars->methods;
    hero = methods->hero(owner);
    func_L01_004F7940(moby, vars);
    func_L01_004F7980(moby, vars);
    rider = methods->rider(owner);
    if (rider != 0 && (rider->f2D8 & 8)) {
        return;
    }
    before = moby->pos;
    vars->f3B = 0;
    func_00453D80(&vars->f43);
    if (owner->state == 2) {
        return;
    }
    if (owner->state == 5) {
        if (moby->state != 3) {
            ok = func_L01_004F1F30(0.3f, moby, vars, 0.018000001f, 0.00043200003f);
        } else {
            ok = func_L01_004F1F30(1.5f, moby, vars, 0.048f, 0.0010800001f);
        }
    } else if (moby->state != 3 && vars->f42 != 0) {
        if (D_0021EE54 == 1 && vars->f43 != 0) {
            if (vars->f43 >= 10) {
                ok = func_L01_004F1F30(0.75f, moby, vars, 0.120000005f, 0.072000004f);
            } else {
                ok = func_L01_004F1F30(1.5f, moby, vars, 0.060000002f, 0.036000002f);
            }
        } else if (vars->f42 < 8) {
            ok = func_L01_004F1F30(0.5f, moby, vars, 0.120000005f, 0.072000004f);
        } else {
            ok = 1;
            vars->f20 = 0;
            vars->f18 = 1.5f;
        }
    } else {
        ok = func_L01_004F1F30(1.5f, moby, vars, 0.048f, 0.0010800001f);
    }
    methods->mark(moby->owner, 0);
    if (func_L01_004EFFB0(moby, vars)) {
        vu0_q way;
        Buttons buttons;
        Moby *driver;

        func_L01_004F04E8(moby, vars);
        qzero_r(&way);
        buttons.held = 0;
        driver = methods->driver(moby->owner);
        if (driver != 0) {
            Control *control = methods->control(moby->owner);

            if (control->way != 0) {
                way = control->way(driver);
                way = func_004FF098(way, 1.0f);
            }
            if (control->buttons != 0) {
                buttons.held = control->buttons(driver);
            }
        } else if (hero != 0) {
            func_L01_004F0078(moby, vars, hero, &way, &buttons.held);
        }
        func_L01_004F1FA8(moby, vars);
        func_L01_004F3238(moby, vars, &way, buttons.held);
    } else if (func_L01_004F1C30(moby)) {
        vu0_q way;
        qzero_r(&way);

        if (vars->f43 == 0) {
            vars->f42 = 0;
        }
        func_L01_004F3238(moby, vars, &way, 0);
    } else if (ok) {
        if (vars->f43 == 0) {
            vars->f42 = 0;
        }
        func_L01_006B8778(moby->owner);
        func_L01_004F49C0(moby, vars, 1);
        func_L01_006B8838(moby->owner);
    }
    if (moby->state == 3 || square_distance(moby->pos, before) > 0.0001f) {
        vars->f3B = 1;
    }
    if ((D_0021DE40 + (moby - D_002214F4)) & 1) {
        f32 damage = 10.0f;
        s32 flags;

        if (moby->owner->kind == 0x2038) {
            damage *= func_0053E038(moby->owner)->f338;
        } else {
            damage *= D_L01_003BACA0[(D_0021DE98 - 1) % 20];
        }
        flags = 0x800;
        if (D_0021EE54 != 1 && D_0021DEBE != 0) {
            flags = 0xC00;
        }
        for (i = 0; i < 2; i++) {
            if (vars->wheel[i] != -1) {
                Moby *part = vars->parts[vars->wheel[i]];
                vu0_q place;
                s32 falling = 0;
                s32 count;

                func_0046D258(part, 2, &place);
                if (methods->driver(moby->owner) != 0 && vars->f68[i] < -0.010000001f) {
                    falling = 1;
                }
                count = func_L00_005A81B0(&place, 0x800, part, 0, 0.75f);
                if (count != 0) {
                    vu0_q way = vu0_add_xyz(vu0_resize_at(&part->basis[0], 0.25f), part->basis[0]);

                    way = vu0_set_w(way, vu0_w_bits(0x45AFDF66));
                    {
                        Damage hit;

                        func_00474B88(&hit, part, flags, way, damage);
                        hit.f18 = 0;
                        hit.f19 = 2;
                        hit.kind = part->kind;
                        if (count > 0) {
                            Moby **found = D_L01_00247900;

                            do {
                                Moby *target = *found;

                                if (target->kind == 0x2073 || func_L01_00595A80(target)) {
                                    Health *health = func_00476F70(target);

                                    if (health != 0) {
                                        hit.damage = (f32)health->f4 + 1.0f;
                                        health->f2A = 0;
                                        health->f18 = 0;
                                        health->f24 = 0;
                                    } else {
                                        hit.damage = 9999.9f;
                                    }
                                    func_00474D60(target, &hit);
                                } else if (player_of(target) != 0) {
                                    if (falling) {
                                        hit.damage = 100.0f;
                                        hit.flags = 8;
                                        func_00474D60(target, &hit);
                                        hit.damage = damage;
                                        hit.flags = flags;
                                    }
                                } else {
                                    hit.damage = damage;
                                    func_00474D60(target, &hit);
                                }
                                found++;
                            } while (--count != 0);
                        }
                    }
                }
            }
        }
    }
    methods->mark(moby->owner, 1);
    func_L01_004F7A00(moby, vars);
}
