#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct Class {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Class;

typedef struct Moby {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[3];
    Class *f24;
    struct Moby *f28;
    u8 pad2C[8];
    u16 mode_bits;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    void *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[0x100 - 0xBE];
} Moby;

/* Handlers registered for a class of object. */
typedef struct Handler {
    void (*f0)(Moby *, s32);
    void (*f4)(Moby *);
    void (*f8)(Moby *, s32);
} Handler;

typedef struct Lamp {
    u8 pad00[0xC];
    f32 progress;
    s16 team;
    s16 other_team;
} Lamp;

typedef struct Capture {
    f32 progress;
    s32 team;
    s32 other_team;
    s32 fC;
} Capture;

typedef struct Vehicle {
    u8 pad00[0x54];
    s32 f54;
    u8 f58;
    u8 f59;
    u8 f5A;
    u8 pad5B[0x21C - 0x5B];
    s32 team;
    s32 f220;
} Vehicle;

typedef struct Turret {
    u8 pad00[0x50];
    f32 f50;
    s32 max_health;
    u8 pad58[0x31C - 0x58];
    s32 team;
    u8 pad320[0x34];
    s32 f354;
} Turret;

typedef struct Door {
    u8 pad00[0x44];
    s32 f44;
    u8 pad48[0x134 - 0x48];
    s32 f134;
} Door;

typedef struct Vars {
    u8 pad00[0xC];
    Moby *capture_point;
    u8 pad10[0x10];
    Moby *lamp;
    Moby *f24;
    Moby *f28;
    Moby *f2C;
    u8 pad30[0x2B8 - 0x30];
    s32 f2B8;
    s32 f2BC;
    Moby *f2C0;
    Moby *f2C4;
    u8 pad2C8[8];
    s32 f2D0;
    s32 f2D4;
    s32 f2D8;
    u8 f2DC;
    u8 pad2DD[7];
    u8 team;
    u8 other_team;
    u8 previous_team;
    u8 f2E7;
    u8 pad2E8[4];
    s32 f2EC;
    s32 f2F0;
    s32 f2F4;
    s32 f2F8;
} Vars;

typedef struct Opts {
    u8 pad00[0xA];
    s8 f0A;
    u8 pad0B[2];
    s8 f0D;
    u8 pad0E[0x15];
    s8 f23;
} Opts;

typedef struct Tbl {
    u8 pad00[0x594];
    u8 a594[0x14];
    u8 a5A8[0x14];
} Tbl;

Handler *D_00222014 = 0;
Handler *D_00222018 = 0;
Handler *D_0022201C = 0;

extern Opts *match_rules;
extern Moby *moby_array;
extern Moby *D_00222D34;
extern Tbl D_0038EAC0;
extern s32 game_frame_count;

extern Handler *class_vtable_get(s32, s32, s32);
extern s32 func_L00_005C8380(void *);
extern s32 func_L01_004CE418(Moby *, Moby *);
extern void func_L01_004CF6B0(void *);
extern void func_L01_004CF868(void *);
extern void func_L01_004CFDA0(void *);
extern void func_L01_004D2D00(void *);

/* Shows an object that was hidden. */
static __inline__ void show(Moby *m) {
    m->mode_bits &= 0xFFBE;
    m->mode_bits |= m->f24->f44 & 0x1000;
    m->f98 = m->f24->f10;
}

/* Whether an object is one of the turrets that a team of this kind gets. */
static __inline__ s32 is_turret(Vars *vars, Moby *p) {
    u8 none = 10;

    if (vars->team != none && D_0038EAC0.a594[vars->team] == 2) {
        return p->class_id == 0x2556;
    }
    return p->class_id == 0x1A63 || p->class_id == 0x2555 || p->class_id == 0x2556;
}

/* Takes the owner of a node from its capture point, and gives the node's vehicles, turrets, doors and lamps that owner. */
void func_L01_004CE518(Moby *node) {
    Vars *vars = node->pvars;
    Moby *other;
    f32 progress;
    s32 i;

    vars->previous_team = vars->team;
    if (vars->capture_point == NULL) {
        for (other = D_00222D34; other != NULL; other = other->f28) {
            if (other->class_id == 0x253A || other->class_id == 0x1A27) {
                Capture *capture = other->pvars;

                if (capture->fC == func_L00_005C8380(node)) {
                    vars->capture_point = other;
                    if (match_rules->f23 != 0) {
                        func_L01_004CF6B0(node);
                    }
                    if (match_rules->f0A != 0) {
                        if (vars->capture_point->f20 != 0) {
                            func_L01_004CF868(node);
                        } else {
                            vars->capture_point = NULL;
                        }
                    }
                }
            }
        }
    }
    if (vars->capture_point != NULL) {
        Capture *capture = vars->capture_point->pvars;

        if ((u8)match_rules->f0A == 0 || vars->f2E7 == 0 || capture->team != 10) {
            vars->team = capture->team;
            vars->other_team = capture->other_team;
        }
        progress = capture->progress;
        if (vars->team != 10) {
            progress = (progress + 1.0f) * 0.5f;
            if (vars->other_team < vars->team) {
                progress = 1.0f - progress;
            }
        } else {
            if (progress < 0.0f) {
                progress = -progress;
            }
        }
    } else {
        if ((u8)match_rules->f0A == 0 || vars->f2E7 == 0) {
            vars->other_team = vars->team = 10;
        }
        progress = 0.0f;
    }
    {
        Lamp *lamp = vars->lamp->pvars;

        lamp->team = vars->team;
        lamp->other_team = vars->other_team;
        lamp->progress = progress;
    }
    if (vars->f28 != NULL) {
        if (vars->f28->class_id == 0x1A63 || vars->f28->class_id == 0x2555 || vars->f28->class_id == 0x2556) {
            ((Turret *)vars->f28->pvars)->team = vars->team;
            ((Turret *)vars->f2C->pvars)->team = vars->team;
        } else if (vars->f28->class_id == 0x20C7 || vars->f28->class_id == 0x2107 || vars->f28->class_id == 0x2557) {
            ((Vehicle *)vars->f28->pvars)->team = vars->team;
            ((Vehicle *)vars->f2C->pvars)->team = vars->team;
        }
    } else {
        for (other = D_00222D34; other != NULL; other = other->f28) {
            u8 none = 10;
            u8 land = 1;
            u8 both = 2;

            if (vars->team != none && D_0038EAC0.a5A8[vars->team] == land) {
                if ((vars->f2DC & 4) && (other->class_id == 0x20C7 || other->class_id == 0x2107 || other->class_id == 0x2557)) {
                    Vehicle *v = other->pvars;
                    f32 health = 50.0f;
                    s32 time = 20;

                    if (D_0038EAC0.a594[vars->team] == both) {
                        health = 70.0f;
                        time = 30;
                    }
                    if (v->f220 == func_L00_005C8380(node) && vars->f28 == NULL) {
                        vars->f28 = other;
                        v->f54 = health + health;
                        v->f5A = v->f59 = v->f58 = time;
                        func_L01_004CFDA0(vars->f28);
                        v->team = vars->team;
                    } else if (v->f220 == func_L00_005C8380(node) && vars->f2C == NULL) {
                        vars->f2C = other;
                        v->f54 = health + health;
                        v->f5A = v->f59 = v->f58 = time;
                        func_L01_004CFDA0(vars->f2C);
                        v->team = vars->team;
                    }
                }
            } else if (is_turret(vars, other)) {
                Turret *t = other->pvars;

                if (t->f354 == func_L00_005C8380(node) && !func_L01_004CE418(node, other) && vars->f28 == NULL &&
                    other != vars->f2C0 && other != vars->f2C4) {
                    vars->f28 = other;
                    t->max_health = 40;
                    func_L01_004D2D00(vars->f28);
                    t->team = vars->team;
                } else if (t->f354 == func_L00_005C8380(node) && !func_L01_004CE418(node, other) && vars->f2C == NULL &&
                           other != vars->f2C0 && other != vars->f2C4) {
                    vars->f2C = other;
                    t->max_health = 40;
                    func_L01_004D2D00(vars->f2C);
                    t->team = vars->team;
                }
            }
        }
    }
    if (vars->f2C0 != NULL && vars->f2C4 != NULL) {
        if (vars->f2C0->class_id == 0x1A63 || vars->f2C0->class_id == 0x2555 || vars->f2C0->class_id == 0x2556) {
            ((Turret *)vars->f2C0->pvars)->team = vars->team;
            ((Turret *)vars->f2C4->pvars)->team = vars->team;
        }
    } else if (vars->f2DC & 1) {
        Moby *q;

        for (q = D_00222D34; q != NULL; q = q->f28) {
            if (q->class_id == 0x1A63 || q->class_id == 0x2555 || q->class_id == 0x2556) {
                Turret *t = q->pvars;

                if (t->f354 == func_L00_005C8380(node) && func_L01_004CE418(node, q) && vars->f2C0 == NULL &&
                    q != vars->f28 && q != vars->f2C) {
                    vars->f2C0 = q;
                    t->max_health = 70;
                    t->f50 = 70.0f;
                } else if (t->f354 == func_L00_005C8380(node) && func_L01_004CE418(node, q) && vars->f2C4 == NULL &&
                           q != vars->f28 && q != vars->f2C) {
                    vars->f2C4 = q;
                    t->max_health = 70;
                    t->f50 = 70.0f;
                } else {
                    continue;
                }
                t->team = vars->team;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        s32 idx = i == 0 ? vars->f2B8 : vars->f2F8;

        if (idx != -1 && match_rules->f0D != 0) {
            Moby *q = moby_array + idx;
            Handler *handler = class_vtable_get(q->class_id, 7, 12);

            if (handler != NULL) {
                handler->f0(q, vars->team);
                if (match_rules->f0A != 0 && match_rules->f0D != 0 && vars->f2E7 == 0 && vars->team != 10) {
                    handler->f4(q);
                    show(q);
                }
            }
        }
    }
    if ((game_frame_count & 3) == (((s32)node >> 8) & 3)) {
        if (vars->f2D4 != -1) {
            Moby *q = moby_array + vars->f2D4;

            if (q != NULL && q->class_id == 0x1388 && D_00222014 != NULL && D_00222014->f0 != NULL) {
                D_00222014->f0(q, vars->team);
            }
        }
        if (vars->f2D0 != -1) {
            Moby *q = moby_array + vars->f2D0;

            if (q != NULL && q->class_id == 0x15EE && D_00222018 != NULL && D_00222018->f0 != NULL) {
                D_00222018->f0(q, vars->team);
            }
        }
        if (vars->f2BC != -1) {
            Moby *q = moby_array + vars->f2BC;

            if (q != NULL && q->class_id == 0x10C2) {
                ((Door *)q->pvars)->f134 = vars->team;
            }
        }
        if (vars->f2EC != -1) {
            Moby *q = moby_array + vars->f2EC;

            if (q != NULL && q->class_id == 0x10C3) {
                ((Door *)q->pvars)->f44 = vars->team;
            }
        }
        if (vars->f2F4 != -1) {
            Moby *q = moby_array + vars->f2F4;

            if (q != NULL && q->class_id == 0x261E && D_0022201C != NULL && D_0022201C->f8 != NULL) {
                D_0022201C->f8(q, vars->team);
            }
        }
    }
}
