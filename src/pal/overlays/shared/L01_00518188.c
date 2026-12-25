#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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

extern s32 func_L01_00518F20(Moby *);
extern void func_L01_005DC070(Moby *, s32, s32);
extern s32 func_004535C0(void *, vu0_q *, f32, f32);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern void func_L01_0051A100(Moby *);
extern void func_L01_00519280(Moby *);
extern void func_L01_00519BC8(Moby *);
extern void hero_teleport(Player *, void *, void *, s32, s32, s32, s32, s32);
extern s32 func_0047C138(s32, s32, s32);
extern void water_start_ripple_patch(s32, s32);
extern void func_L01_00522D40(s32, vu0_q, vu0_q *, s32, s32, s32);
extern void func_L01_00522BE0(s32, vu0_q);
extern void func_L01_00522C48(s32, void *);
extern s32 func_0044B728(f32);
extern s32 func_L01_0054FCC0(f32);
extern void func_00420B10(s32, s32);
extern s32 func_L01_005BB1E0(void *, s32, s32, s32, s32, s32);
extern void func_L01_005DFBD8(void);
extern void func_L01_005DBE80(s32, s32);
extern s32 func_00453CE8(s32 *);
extern s32 func_L01_0062B6C0(s32, void *);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern s32 challenge_pick_next(void);
extern void func_L01_005AC970(void *, s32, s32);
extern s32 func_00472DF8(void *, s32, s32);
extern void sound_stream_update_all(void *, f32);
extern s32 func_0048ABD8(void *, s32, s32, s32, s32);
extern void func_L00_005F11F8(Moby *, f32 *, f32 *, f32, f32, f32);
extern Hook *func_0046DD08(s32, s32, s32);
extern void func_004E29B8(Moby *, s32);
extern void func_0045D258(s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);

extern u32 tip_seen_bits[];
extern s16 D_001DFCCA[];
extern s32 D_0021DE3C;
extern f32 D_0021DE8C;
extern s32 current_level;
extern s32 D_0021E724;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern u8 D_L01_0021EB90;
extern s32 D_L01_00222B70[2];
extern s32 draw_callbacks;
extern s32 D_00221388;
extern s32 D_002215D0;
extern s16 D_L01_00223EE4;
extern View cameras[];
extern vu0_q D_L01_0023F730[4];
extern s32 D_00266580[];
extern Player *D_003367B8[];
extern Slot D_003D7DC8[];
extern s16 D_003BAD20[];

/* Whether an item has been taken. */
static __inline__ s32 is_taken(u32 id) {
    return tip_seen_bits[id >> 5] & (1 << (id & 0x1F));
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
    return D_003BAD20[D_0021EE54 == 0 && D_0021EE58 == 1 ? current_level - 20 : current_level];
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
    D_L01_0021EB90 = 1;
    euler_matrix(D_L01_0023F730, moby->angles);
    vu0_store_axis(&D_L01_0023F730[3]);
    D_L01_0023F730[3] = moby->position;
}

/* Makes the item with the given number and starts state 1. */
static __inline__ void make_item(Moby *moby, Vars *vars, s32 id) {
    s32 item = first_item() + id;
    Hook *hook = func_0046DD08(0xF6E, 0, 8);

    if (hook != 0 && hook->make != 0)
        vars->made = hook->make(item, 1, 0, 0, 0, -1);
    func_004E29B8(moby, 1);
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

    if (is_visible(moby) && (current_level == 1 || current_level == 0x15))
        func_L01_005DC070(moby, 14, -1);
    moby->color = -1;
    if (is_visible(moby) && func_004535C0(&D_00221388, &moby->position, 128.0f, 10.0f) != -1) {
        if (current_level == 1 || current_level == 0x15)
            func_00449A28(&draw_callbacks, func_L01_00519BC8, moby);
        func_L01_0051A100(moby);
    }
    if (vars->timer > 0) {
        set_turn(turn, 0.0f, 0.0f, 1.07f);
        set_place(&place, vu0_xy_const(0x435B7333, 0x43BD170A), vu0_z_const(0x42FBF0A4));
        if (vars->timer >= 0x7A)
            hero_teleport(vars->player, &place, turn, -1, 1, 1, 0, 1);
        {
            s32 i;
            Player *player;

            for (i = 0, player = D_003367B8[0]; i < 10; player = D_003367B8[++i]) {
                if (player != 0) {
                    func_0047C138(player->index, 2, 0);
                    player->f3BA = 12;
                    water_start_ripple_patch(player->index, 12);
                }
            }
        }
        if (vars->player != 0) {
            if (vars->timer == 0x79) {
                f32 turn2[4];
                vu0_q place2;
                View *view = cameras;

                place2 = join(vu0_xy_const(0x435D8000, 0x43C2CCCD), vu0_z_const(0x43088000));
                set_turn(turn2, 0.0f, 0.51f, -1.7f);
                func_L01_00522D40(vars->player->index, view->position, &view->rotation, 4, 0, 0);
                func_L01_00522BE0(vars->player->index, place2);
                func_L01_00522C48(vars->player->index, turn2);
            }
            if (vars->timer >= 0x79)
                func_0044B728(0.2f);
            else if (vars->timer >= 0x75)
                func_L01_0054FCC0(0.2f);
            if (vars->timer == 1) {
                if (func_0044B728(0.1f)) {
                    func_00420B10(vars->player->index, 0);
                    D_L01_00223EE4 = 1;
                    {
                        s32 i;
                        Player *player;

                        for (i = 0, player = D_003367B8[0]; i < 10; player = D_003367B8[++i]) {
                            if (player != 0)
                                player->methods->f3C(player, 0, 1, 0, 1);
                        }
                    }
                    func_L01_005BB1E0(&D_002215D0, 6, 0, 300, 0, 0);
                    func_L01_005DFBD8();
                    func_L01_005DBE80(vars->player->index, 3);
                    func_L01_005DFBD8();
                    func_00453CE8(&vars->timer);
                }
            } else {
                func_00453CE8(&vars->timer);
            }
        }
        func_00449A28(&draw_callbacks, func_L01_00519280, moby);
    } else {
        if (D_L01_00223EE4 == 1) {
            if (func_L01_0054FCC0(0.1f))
                D_L01_00223EE4 = 0;
            {
                s32 i;
                Player *player;

                for (i = 0, player = D_003367B8[0]; i < 10; player = D_003367B8[++i]) {
                    if (player != 0) {
                        vars->player->f2EF0->f23 = 0x80;
                        vars->player->f2662 = 0;
                    }
                }
            }
        }
        vars->timer = -0x50;
        func_00449A28(&draw_callbacks, func_L01_00519280, moby);
    }
    if (state_begins(moby))
        show(moby);
    if (is_visible(moby) && !func_L01_0062B6C0(1, moby))
        func_004E2EF0(1, 4, moby);
    if (is_visible(moby) && !func_L01_0062B6C0(0, moby))
        func_004E2EF0(0, 4, moby);
    if (vars->area != -1 && vars->timer <= 0) {
        if (challenge_pick_next() == -1)
            func_L01_005AC970(moby, 0x11, -1);
        {
            s32 i;
            Player *player;

            for (i = 0, player = D_003367B8[0]; i < 10; player = D_003367B8[++i]) {
                if (player != 0 && func_00472DF8(&player->position, vars->area, 0) && D_0021DE3C != 2 && D_0021E724 != 2 &&
                    D_0021DE3C != 1 && D_0021E724 != 1) {
                    func_0047C138(i, 2, 0x855);
                    if (D_003D7DC8[i].mode == 2 && (player->pad->buttons & 0x10) && player->f3BA == 0) {
                        s32 j;
                        Player *other;

                        for (j = 0, other = D_003367B8[0]; j < 10; other = D_003367B8[++j]) {
                            if (other != 0) {
                                other->f3BA = 12;
                                water_start_ripple_patch(other->index, 12);
                                other->methods->f3C(other, 0x71, 1, 0, 1);
                                D_003D7DC8[other->index].f04 = 0;
                            }
                        }
                        vars->timer = 0x89;
                        func_L01_005BB1E0(&D_002215D0, 6, 0, 300, 0, 0);
                        sound_stream_update_all(&D_002215D0, D_0021DE8C);
                        func_0048ABD8(&D_002215D0, 8, 6, 0, 0);
                        vars->player = player;
                    }
                }
            }
        }
    }
    func_L00_005F11F8(moby, &vars->swing, &vars->swing_speed, 0.05f, 0.05235988f, vars->height);
}

/* Update of the object that hands out a level's two items: waits for a player at it, makes the first and then the second
 * item, and hides itself once both are taken. */
void func_L01_00518188(Moby *moby) {
    Vars *vars = moby->vars;
    Hook *hook;

    if (func_L01_00518F20(moby))
        return;
    if (vars->f0B == 0 || is_taken(vars->first) || is_taken(vars->second)) {
        if (D_0021DE3C == 2)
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
                func_00474368(moby, 1, -1);
            } else if (vars->level != D_00266580[0]) {
                D_001DFCCA[0] = 0;
                func_00474368(moby, 1, -1);
            } else {
                make_item(moby, vars, vars->first);
            }
        } else {
            if (D_0021DE3C == 2) {
                D_L01_00222B70[0] = 0;
                D_L01_00222B70[1] = 0;
                hide(moby);
            }
            if (vars->f2B == 0)
                record_place(moby);
            hook = func_0046DD08(0xF6E, 0x14, 8);
            if (hook != 0 && hook->update != 0 && hook->update(vars->made) == 0)
                break;
            D_001DFCCA[0] = 0;
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        if (state_begins(moby)) {
            if (vars->second == -1) {
                func_00474368(moby, 4, -1);
            } else if (vars->level != D_00266580[0]) {
                if (vars->f28 != -1) {
                    func_0045D258(vars->f28, vars->f2A != 0, vars->f29);
                    D_001DFCCA[0] = 1;
                }
                func_00474368(moby, 4, -1);
            } else {
                make_item(moby, vars, vars->second);
            }
        } else {
            if (D_0021DE3C == 2) {
                D_L01_00222B70[0] = 0;
                D_L01_00222B70[1] = 0;
                hide(moby);
            }
            if (vars->f2B == 0)
                record_place(moby);
            hook = func_0046DD08(0xF6E, 0x14, 8);
            if (hook != 0 && hook->update != 0 && hook->update(vars->made) == 0)
                break;
            if (vars->f28 != -1) {
                func_0045D258(vars->f28, vars->f2A != 0, vars->f29);
                D_001DFCCA[0] = 1;
            }
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (state_begins(moby)) {
            func_004E29B8(moby, 1);
            hide(moby);
        }
        break;
    }
}
