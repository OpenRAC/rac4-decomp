#include "common.h"
#include "vu0.h"

typedef struct Player Player;

typedef struct {
    u8 pad00[0x3C];
    s32 (*f3C)(Player *, s32, s32, s32, s32);
} PlayerMethods;

typedef struct {
    u8 pad000[0x1A4];
    s32 buttons;
} Pad;

typedef struct {
    u8 pad00[0x23];
    u8 f23;
} Body;

struct Player {
    u8 pad0000[0x14];
    PlayerMethods *methods;
    u8 pad0018[0xA0 - 0x18];
    vu0_q position;
    u8 pad00B0[0x3BA - 0xB0];
    s16 f3BA;
    u8 pad03BC[0x2662 - 0x3BC];
    u8 f2662;
    u8 pad2663[0x2EF0 - 0x2663];
    Body *f2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    Pad *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 index;
};

typedef struct {
    s32 first;
    s32 second;
    u8 f08;
    u8 level;
    u8 f0A;
    u8 f0B;
    s32 area;
    f32 swing;
    f32 swing_speed;
    u8 pad18[0x20 - 0x18];
    f32 height;
    s32 made;
    s8 f28;
    s8 f29;
    s8 f2A;
    u8 f2B;
    s32 timer;
    Player *player;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x31 - 0x21];
    u8 shown;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x60 - 0x36];
    s32 color;
    u8 pad64[0xAC - 0x64];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    f32 angles[4];
} Moby;

typedef struct {
    s32 (*make)(s32, s32, s32, s32, s32, s32);
    s32 (*update)(s32);
} Hook;

typedef struct {
    s32 mode;
    s32 f04;
    u8 pad08[0x14];
} Slot;

typedef struct {
    vu0_q position;
    vu0_q rotation;
    u8 pad20[0x60];
} View;

extern s32 func_L01_00516CE8(Moby *);
extern void func_L00_0061E888(Moby *, s32, s32);
extern s32 func_00452D98(void *, vu0_q *, f32, f32);
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern void func_L01_00517EC8(Moby *);
extern void func_L01_00517048(Moby *);
extern void func_L01_00517990(Moby *);
extern void func_0051FDC0(Player *, void *, void *, s32, s32, s32, s32, s32);
extern s32 func_0047B7F8(s32, s32, s32);
extern void func_L01_005D72F8(s32, s32);
extern void func_L01_00520A98(s32, vu0_q, vu0_q *, s32, s32, s32);
extern void func_L01_00520938(s32, vu0_q);
extern void func_L01_005209A0(s32, void *);
extern s32 func_0044B080(f32);
extern s32 func_L01_0054D320(f32);
extern void func_004209C0(s32, s32);
extern s32 func_L01_005B6C08(void *, s32, s32, s32, s32, s32);
extern void func_L01_005DB060(void);
extern void func_L01_005D73D0(s32, s32);
extern s32 func_004534D0(s32 *);
extern s32 func_L01_00626740(s32, void *);
extern s32 func_004E1F90(s32, s32, Moby *);
extern s32 func_0046AC80(void);
extern void func_L00_0061E5D0(void *, s32, s32);
extern s32 func_00472518(void *, s32, s32);
extern void func_0048A498(void *, f32);
extern s32 func_0048A120(void *, s32, s32, s32, s32);
extern void func_L00_005EE7E8(Moby *, f32 *, f32 *, f32, f32, f32);
extern Hook *func_0046D428(s32, s32, s32);
extern void func_004E1A58(Moby *, s32);
extern void func_0045CA60(s32, s32, s32);
extern void func_00473A88(Moby *, s32, s32);

extern u32 D_00171C08[];
extern s16 D_001DFC4A[];
extern s32 D_0021DDB4;
extern f32 D_0021DE04;
extern s32 D_0021DE10;
extern s32 D_0021E814;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern u8 D_0021EB10;
extern s32 D_00222A70[2];
extern s32 D_00222A9C;
extern s32 D_00222B28;
extern s32 D_00222DF8;
extern s16 D_00223DE4;
extern View D_00230280[];
extern vu0_q D_0023F630[4];
extern s32 D_00269940[];
extern Player *D_003660F8[];
extern Slot D_003B6F78[];
extern s16 D_003BAB60[];

/* Whether an item has been taken. */
static __inline__ s32 is_taken(u32 id) {
    return D_00171C08[id >> 5] & (1 << (id & 0x1F));
}

/* Shows the object. */
static __inline__ void show(Moby *moby) {
    moby->shown = 1;
    moby->flags &= ~1;
}

/* Hides the object. */
static __inline__ void hide(Moby *moby) {
    moby->shown = 0;
    moby->flags |= 1;
}

/* Whether the object is shown. */
static __inline__ s32 is_visible(Moby *moby) {
    return ((u8)moby->flags ^ 1) & 1;
}

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The number of the level's first item. */
static __inline__ s16 first_item(void) {
    return D_003BAB60[D_0021E824 == 0 && D_0021E828 == 1 ? D_0021DE10 - 20 : D_0021DE10];
}

/* The quadword of two pairs of floats. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* One row of a matrix. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The rotation matrix of three angles. */
static __inline__ void euler_matrix(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Records where the object stands and how it is turned. */
static __inline__ void record_place(Moby *moby) {
    D_0021EB10 = 1;
    euler_matrix(D_0023F630, moby->angles);
    vu0_store_axis(&D_0023F630[3]);
    D_0023F630[3] = moby->position;
}

/* Makes the item with the given number and starts state 1. */
static __inline__ void make_item(Moby *moby, Vars *vars, s32 id) {
    s32 item = first_item() + id;
    Hook *hook = func_0046D428(0xF6E, 0, 8);

    if (hook != 0 && hook->make != 0)
        vars->made = hook->make(item, 1, 0, 0, 0, -1);
    func_004E1A58(moby, 1);
}

/* Sets a place. */
static __inline__ void set_place(vu0_q *place, vu0_q xy, vu0_q zw) {
    *place = pcpyld_asm(zw, xy);
}

/* Sets a rotation. */
static __inline__ void set_turn(f32 *turn, f32 x, f32 y, f32 z) {
    turn[0] = x;
    turn[1] = y;
    turn[2] = z;
    turn[3] = 0.0f;
}

/* The waiting state: the view of the player that uses the object, its prompts and the button. */
static __inline__ void wait(Moby *moby, Vars *vars) {
    f32 turn[4];
    vu0_q place;

    if (is_visible(moby) && (D_0021DE10 == 1 || D_0021DE10 == 0x15))
        func_L00_0061E888(moby, 14, -1);
    moby->color = -1;
    if (is_visible(moby) && func_00452D98(&D_00222B28, &moby->position, 128.0f, 10.0f) != -1) {
        if (D_0021DE10 == 1 || D_0021DE10 == 0x15)
            func_004493E8(&D_00222A9C, func_L01_00517990, moby);
        func_L01_00517EC8(moby);
    }
    if (vars->timer > 0) {
        set_turn(turn, 0.0f, 0.0f, 1.07f);
        set_place(&place, vu0_xy_const(0x435B7333, 0x43BD170A), vu0_z_const(0x42FBF0A4));
        if (vars->timer >= 0x92)
            func_0051FDC0(vars->player, &place, turn, -1, 1, 1, 0, 1);
        {
            s32 i;
            Player *player;

            for (i = 0, player = D_003660F8[0]; i < 10; player = D_003660F8[++i]) {
                if (player != 0) {
                    func_0047B7F8(player->index, 2, 0);
                    player->f3BA = 15;
                    func_L01_005D72F8(player->index, 15);
                }
            }
        }
        if (vars->player != 0) {
            if (vars->timer == 0x91) {
                f32 turn2[4];
                vu0_q place2;
                View *view = D_00230280;

                place2 = join(vu0_xy_const(0x435D8000, 0x43C2CCCD), vu0_z_const(0x43088000));
                set_turn(turn2, 0.0f, 0.51f, -1.7f);
                func_L01_00520A98(vars->player->index, view->position, &view->rotation, 4, 0, 0);
                func_L01_00520938(vars->player->index, place2);
                func_L01_005209A0(vars->player->index, turn2);
            }
            if (vars->timer >= 0x91)
                func_0044B080(0.2f);
            else if (vars->timer >= 0x8C)
                func_L01_0054D320(0.2f);
            if (vars->timer == 1) {
                if (func_0044B080(0.1f)) {
                    func_004209C0(vars->player->index, 0);
                    D_00223DE4 = 1;
                    {
                        s32 i;
                        Player *player;

                        for (i = 0, player = D_003660F8[0]; i < 10; player = D_003660F8[++i]) {
                            if (player != 0)
                                player->methods->f3C(player, 0, 1, 0, 1);
                        }
                    }
                    func_L01_005B6C08(&D_00222DF8, 6, 0, 300, 0, 0);
                    func_L01_005DB060();
                    func_L01_005D73D0(vars->player->index, 3);
                    func_L01_005DB060();
                    func_004534D0(&vars->timer);
                }
            } else {
                func_004534D0(&vars->timer);
            }
        }
        func_004493E8(&D_00222A9C, func_L01_00517048, moby);
    } else {
        if (D_00223DE4 == 1) {
            if (func_L01_0054D320(0.1f))
                D_00223DE4 = 0;
            {
                s32 i;
                Player *player;

                for (i = 0, player = D_003660F8[0]; i < 10; player = D_003660F8[++i]) {
                    if (player != 0) {
                        vars->player->f2EF0->f23 = 0x80;
                        vars->player->f2662 = 0;
                    }
                }
            }
        }
        vars->timer = -0x50;
        func_004493E8(&D_00222A9C, func_L01_00517048, moby);
    }
    if (state_begins(moby))
        show(moby);
    if (is_visible(moby) && !func_L01_00626740(1, moby))
        func_004E1F90(1, 4, moby);
    if (is_visible(moby) && !func_L01_00626740(0, moby))
        func_004E1F90(0, 4, moby);
    if (vars->area != -1 && vars->timer <= 0) {
        if (func_0046AC80() == -1)
            func_L00_0061E5D0(moby, 0x11, -1);
        {
            s32 i;
            Player *player;

            for (i = 0, player = D_003660F8[0]; i < 10; player = D_003660F8[++i]) {
                if (player != 0 && func_00472518(&player->position, vars->area, 0) && D_0021DDB4 != 2 && D_0021E814 != 2 &&
                    D_0021DDB4 != 1 && D_0021E814 != 1) {
                    func_0047B7F8(i, 2, 0x855);
                    if (D_003B6F78[i].mode == 2 && (player->pad->buttons & 0x10) && player->f3BA == 0) {
                        s32 j;
                        Player *other;

                        for (j = 0, other = D_003660F8[0]; j < 10; other = D_003660F8[++j]) {
                            if (other != 0) {
                                other->f3BA = 15;
                                func_L01_005D72F8(other->index, 15);
                                other->methods->f3C(other, 0x71, 1, 0, 1);
                                D_003B6F78[other->index].f04 = 0;
                            }
                        }
                        vars->timer = 0xA5;
                        func_L01_005B6C08(&D_00222DF8, 6, 0, 300, 0, 0);
                        func_0048A498(&D_00222DF8, D_0021DE04);
                        func_0048A120(&D_00222DF8, 8, 6, 0, 0);
                        vars->player = player;
                    }
                }
            }
        }
    }
    func_L00_005EE7E8(moby, &vars->swing, &vars->swing_speed, 0.05f, 0.043633234f, vars->height);
}

/* Update of the object that hands out a level's two items: waits for a player at it, makes the first and then the second
 * item, and hides itself once both are taken. */
void func_L01_00515F50(Moby *moby) {
    Vars *vars = moby->vars;
    Hook *hook;

    if (func_L01_00516CE8(moby))
        return;
    if (vars->f0B == 0 || is_taken(vars->first) || is_taken(vars->second)) {
        if (D_0021DDB4 == 2)
            hide(moby);
        else
            show(moby);
    }
    switch (moby->state) {
    case 1:
        wait(moby, vars);
        break;
    case 2:
        if (state_begins(moby)) {
            if (vars->first == -1) {
                func_00473A88(moby, 1, -1);
            } else if (vars->level != D_00269940[0]) {
                D_001DFC4A[0] = 0;
                func_00473A88(moby, 1, -1);
            } else {
                make_item(moby, vars, vars->first);
            }
        } else {
            if (D_0021DDB4 == 2) {
                D_00222A70[0] = 0;
                D_00222A70[1] = 0;
                hide(moby);
            }
            if (vars->f2B == 0)
                record_place(moby);
            hook = func_0046D428(0xF6E, 0x14, 8);
            if (hook != 0 && hook->update != 0 && hook->update(vars->made) == 0)
                break;
            D_001DFC4A[0] = 0;
            func_00473A88(moby, 1, -1);
        }
        break;
    case 3:
        if (state_begins(moby)) {
            if (vars->second == -1) {
                func_00473A88(moby, 4, -1);
            } else if (vars->level != D_00269940[0]) {
                if (vars->f28 != -1) {
                    func_0045CA60(vars->f28, vars->f2A != 0, vars->f29);
                    D_001DFC4A[0] = 1;
                }
                func_00473A88(moby, 4, -1);
            } else {
                make_item(moby, vars, vars->second);
            }
        } else {
            if (D_0021DDB4 == 2) {
                D_00222A70[0] = 0;
                D_00222A70[1] = 0;
                hide(moby);
            }
            if (vars->f2B == 0)
                record_place(moby);
            hook = func_0046D428(0xF6E, 0x14, 8);
            if (hook != 0 && hook->update != 0 && hook->update(vars->made) == 0)
                break;
            if (vars->f28 != -1) {
                func_0045CA60(vars->f28, vars->f2A != 0, vars->f29);
                D_001DFC4A[0] = 1;
            }
            func_00473A88(moby, 4, -1);
        }
        break;
    case 4:
        if (state_begins(moby)) {
            func_004E1A58(moby, 1);
            hide(moby);
        }
        break;
    }
}
