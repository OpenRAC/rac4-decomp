/* cflags: -mvu0-use-vf0-vf3 */
/* PAL near miss. BYTES 129/2444 (49 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_003C9288 nonmatching/pal/shared/func_L01_003C9288.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[8];
    u8 flags;
    u8 done;
    u8 pad0A[2];
} Score;

typedef struct {
    Score scores[64];
    s32 tail;
} Progress;

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x6C];
    u32 mission;
    u8 pad70;
    u8 repeat;
    s8 clear;
    u8 pad73;
    s32 volume;
    s32 nextIndex;
    u8 always;
    u8 keepTime;
    u8 started;
    u8 enabled;
    u8 talked;
    u8 pad81[3];
    Moby *next;
    s32 goal;
} Vars;

struct Moby {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 oclass;
    u8 seen;
    u8 padBF[0x100 - 0xBF];
};

typedef struct {
    u8 pad00[0x23];
    u8 alpha;
} Model;

typedef struct {
    u8 pad0000[0x3D0];
    s16 locked;
    u8 pad03D2[0x433 - 0x3D2];
    u8 alive;
    u8 pad0434[0x25CC - 0x434];
    s32 state;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Model *model;
} Player;

typedef struct {
    vu0_q pad00;
    vu0_q side;
    vu0_q pad20;
    vu0_q position;
    vu0_q pad40[3];
    vu0_q angle;
} Volume;

typedef struct {
    s32 id;
    s32 f4;
    s32 moby;
} Slot;

typedef struct {
    s32 id;
    s32 (*fn)(Moby *);
} Hook;

typedef struct {
    u8 pad00[0xA];
    s16 fA;
} Rules;

extern s32 *D_0021DE2C;
extern s32 D_0021DE3C;
extern s32 D_0021DE40;
extern s32 D_0021DE98;
extern s32 D_0021E894;
extern s32 D_0021E89C;
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern s32 D_0021EC58;
extern f32 D_00222B50;
extern s32 D_00222B70;
extern s32 D_00222B74;
extern s32 D_00222CC8;
extern Moby *D_00222E14;
extern Volume *D_00222EA0;
extern s32 D_00223BE8;
extern s32 D_00171C88[];
extern Rules D_001DFCC0;
extern Progress D_001F8878[];
extern s32 D_00243500[];
extern Player *D_003660F8[10];

extern s32 func_L01_0058A000(void *);
extern s32 func_L01_003C9C18(Moby *);
extern s32 func_00540958(void *);
extern s32 func_0045D048(void *, s32);
extern s32 func_0045D188(void *);
extern s32 func_L01_005A5040(s32, s32);
extern void func_0047C138(s32, s32, s32);
extern void func_L01_005DBDA8(s32, s32);
extern void func_L01_00636C58(void);
extern void func_00474368(void *, s32, s32);
extern s32 func_L01_00636CA0(void);
extern s32 func_L01_006585C8(void);
extern void func_00520F80(void *, void *, void *, s32, s32, s32, s32, s32);
extern Slot *func_L01_00588328(s32);
extern Hook *func_0046DD08(s32, s32, s32);
extern void func_L01_0053AB18(s32, f32);
extern void func_L00_005B3E80(void);
extern s32 func_00469B80(s32, s32);
extern void func_00524BC0(Player *);
extern s32 func_L01_00589E70(void *);

static __inline__ s32 first_time(Moby *moby) {
    s32 seen = moby->seen;

    if ((seen ^ 1) & 1) {
        moby->seen = seen | 1;
        return 1;
    }
    return 0;
}

static __inline__ s32 players_busy(void) {
    s32 busy = 0;
    Player *player;
    s32 i;

    for (i = 0, player = D_003660F8[0]; i < 10; player = D_003660F8[++i]) {
        if (player != 0 &&
            (player->health <= 0.0f || player->state == 0x39 || player->state == 0x68 || player->state == 0x6A ||
             player->state == 0x76 || player->state == 0x7A || player->state == 0x7B || player->state == 0x7E ||
             player->state == 0x7F || player->state == 0x94 || player->state == 0x99 || func_00540958(player) != 0 ||
             player->alive != 0)) {
            busy = 1;
        }
    }
    return busy;
}

static __inline__ Moby *next_talker(Vars *vars) {
    if (vars->next != 0) {
        return vars->next;
    }
    if (vars->nextIndex != -1) {
        return &D_00222E14[vars->nextIndex];
    }
    return 0;
}

static __inline__ s32 test_bit(s32 *bits, u32 index) {
    s32 bit = 1 << (index & 0x1F);

    return (bits[index >> 5] & bit) != 0;
}

static __inline__ Score *score_of(void) {
    return &D_001F8878[(D_0021DE98 - 1) % 20].scores[D_0021EC58];
}

static __inline__ void lock_players(void) {
    Player *player;
    s32 i;

    for (i = 0, player = D_003660F8[0]; i < 10; player = D_003660F8[++i]) {
        if (player != 0) {
            func_L01_005DBDA8(i, 2);
            player->locked = 2;
        }
    }
}

static __inline__ void clear_keys(void) {
    s32 i;

    for (i = 0; i < *D_0021DE2C; i++) {
        func_L01_005A5040(i, 1);
        func_L01_005A5040(i, 2);
        func_L01_005A5040(i, 0xF);
        func_L01_005A5040(i, 0xC);
        func_L01_005A5040(i, 0xB);
    }
}

static __inline__ void show_players(void) {
    Player *player;
    s32 i;

    for (i = 0, player = D_003660F8[0]; i < 10; player = D_003660F8[++i]) {
        if (player != 0) {
            player->locked = 0;
            func_00524BC0(player);
            player->model->alpha = 0x80;
        }
    }
}

static __inline__ s32 talk_waits(Moby *moby) {
    Hook *a = func_0046DD08(moby->oclass, 0x13, 0xC);
    Hook *b = func_0046DD08(moby->oclass, 0x14, 8);

    if (a != 0 && a->fn != 0 && b != 0 && b->fn != 0 && b->fn(moby) == 0) {
        Hook *c = 0;

        if (moby->oclass == 0xF6E) {
            c = func_0046DD08(0xF6E, 0, 8);
        }
        if (c == 0 || c->fn == 0 || c->fn(moby) != 0) {
            return 1;
        }
    }
    return 0;
}

static __inline__ Score *score_at(s32 level, s32 index) {
    return (Score *)(index * 12 + (level - 1) % 20 * 0x304 + (u8 *)D_001F8878);
}

static __inline__ s32 score_flag(Score *score, s32 flag) {
    return (score->flags >> flag) & 1;
}

/* Mission talk: waits until all players are free, plays the lines, then puts the players in place and starts the mission. */
void func_L01_003C9288(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i;

    if (vars->goal != -1 && func_L01_0058A000(moby) != 0) {
        return;
    }
    if (func_L01_003C9C18(moby) != 0) {
        return;
    }
    switch (moby->state) {
    case 1:
        if (D_0021DE40 < 5 && (vars->mission == 0x84 || vars->mission == 0x7F)) {
            break;
        }
        if (vars->enabled == 0 || D_0021DE3C != 0 || D_0021E894 != -2) {
            break;
        }
        if (players_busy()) {
            break;
        }
        if (test_bit(D_00171C88, vars->mission) && vars->repeat == 0 &&
            (vars->always == 0 || score_at(D_0021DE98, D_0021EC58)->done == 0)) {
            break;
        }
        if (vars->talked == 0) {
            Moby *talker = moby;

            vars->talked = 1;
            while (talker != 0) {
                Vars *other = talker->vars;

                if (func_0045D048(D_00243500, other->mission) == 0) {
                    if (talker == moby) {
                        vars->talked = 0;
                    }
                    break;
                }
                talker = next_talker(other);
            }
        }
        if (func_0045D188(D_00243500) == 0) {
            break;
        }
        clear_keys();
        func_0047C138(0, 5, 0);
        lock_players();
        vars->started = 1;
        if (D_00222B50 >= 0.83f) {
            D_00222B50 = 1.0f;
            func_L01_00636C58();
            func_00474368(moby, 2, -1);
        } else {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (first_time(moby)) {
            if (vars->mission == 0x84 || vars->mission == 0x7F) {
                D_00222B70 = 1;
                D_00222B74 = 0x34;
            }
            if (vars->keepTime != 0) {
                D_00223BE8 = D_00222CC8;
                D_00222CC8 = 0;
            }
        }
        if (D_0021DE3C != 2 && D_0021E894 != 2 && D_0021DE3C != 1 && D_0021E894 != 1 && D_0021DE40 < 300 && D_00222B50 > 0.7f) {
            D_00222B50 = 1.0f;
        }
        lock_players();
        clear_keys();
        func_0047C138(0, 5, 0);
        if (func_L01_00636CA0() != 0) {
            break;
        }
        if (D_0021DE3C == 2 || D_0021E894 == 2 || D_0021DE3C == 1 || D_0021E894 == 1) {
            break;
        }
        if (vars->goal == -1 || func_L01_006585C8() != vars->goal) {
            Player *player;

            for (i = 0, player = D_003660F8[0]; i < 10; player = D_003660F8[++i]) {
                if (player != 0) {
                    if (vars->volume != -1) {
                        Volume *volume = &D_00222EA0[vars->volume];
                        vu0_q position[1];
                        vu0_q offset = vu0_scale_lit(volume->side, 2.0f);

                        vu0_offset_xyz(position, &volume->position, &offset, vu0_bits((f32)i));
                        func_00520F80(player, position, &volume->angle, 0, 1, 1, 0, 1);
                    }
                    {
                        s32 open;

                        if (D_001DFCC0.fA == 0) {
                            open = 1;
                        } else {
                            s32 level = D_0021DE98;
                            s32 index = D_0021EC58;

                            if (score_flag(score_at(level, index), 2)) {
                                open = 1;
                            } else if ((level == 1 || level == 0x15) && index == 1) {
                                open = 1;
                            } else {
                                Slot *slot;

                                open = 1;
                                slot = func_L01_00588328(index);
                                if (slot != 0) {
                                    if (slot->f4 != -1) {
                                        open = 0;
                                    } else if (slot->moby != -1) {
                                        Moby *target = &D_00222E14[slot->moby];

                                        Hook *a = func_0046DD08(target->oclass, 0x13, 0xC);
                                        Hook *b = func_0046DD08(target->oclass, 0x14, 8);

                                        if (a != 0 && a->fn != 0 && b != 0 && b->fn != 0 && b->fn(target) == 0) {
                                            Hook *c = 0;

                                            if (target->oclass == 0xF6E) {
                                                c = func_0046DD08(0xF6E, 0, 8);
                                            }
                                            if (c == 0 || c->fn == 0 || c->fn(target) != 0) {
                                                open = 0;
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        if ((vars->goal == -1 || func_L01_006585C8() != vars->goal) && open) {
                            func_L01_0053AB18(i, 15.0f);
                        } else {
                            func_L00_005B3E80();
                        }
                    }
                }
            }
        }
        if (D_0021E8A4 == 0 && D_0021E8A8 == 1) {
            D_0021E89C = 1;
        }
        if (vars->keepTime != 0) {
            D_00222CC8 = D_00223BE8;
        }
        if (vars->clear != 0 && vars->started != 0) {
            func_00469B80(0, -1);
        }
        if (vars->next != 0 || vars->nextIndex != -1) {
            Moby *talker = vars->next != 0 ? vars->next : &D_00222E14[vars->nextIndex];

            while (talker != 0) {
                Vars *other = talker->vars;

                func_00474368(talker, 3, -1);
                talker = next_talker(other);
            }
        }
        show_players();
        func_00474368(moby, 3, -1);
        break;
    }
    if (vars->goal == -1) {
        return;
    }
    if (func_L01_006585C8() == vars->goal && func_L01_00589E70(moby) != 0) {
        func_L00_005B3E80();
    }
}
