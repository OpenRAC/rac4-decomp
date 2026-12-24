#include "common.h"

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
    u16 f34;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    void *fAC;
    u8 padB0[0xC];
    s16 fBC;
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
    f32 fC;
    s16 f10;
    s16 f12;
} Lamp;

typedef struct Capture {
    f32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Capture;

typedef struct Vehicle {
    u8 pad00[0x54];
    s32 f54;
    u8 f58;
    u8 f59;
    u8 f5A;
    u8 pad5B[0x21C - 0x5B];
    s32 f21C;
    s32 f220;
} Vehicle;

typedef struct Turret {
    u8 pad00[0x50];
    f32 f50;
    s32 f54;
    u8 pad58[0x31C - 0x58];
    s32 f31C;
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
    Moby *fC;
    u8 pad10[0x10];
    Moby *f20;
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
    u8 f2E4;
    u8 f2E5;
    u8 f2E6;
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

extern Opts *D_0021DFF0;
extern Moby *D_00222D14;
extern Moby *D_00222D34;
extern Tbl D_0038EAC0;
extern s32 D_0021DDB8;

extern Handler *func_0046D428(s32, s32, s32);
extern s32 func_L00_005C8380(void *);
extern s32 func_L01_004CE418(Moby *, Moby *);
extern void func_L01_004CF6B0(void *);
extern void func_L01_004CF868(void *);
extern void func_L01_004CFDA0(void *);
extern void func_L01_004D2D00(void *);

/* Shows an object that was hidden. */
static __inline__ void show(Moby *m) {
    m->f34 &= 0xFFBE;
    m->f34 |= m->f24->f44 & 0x1000;
    m->f98 = m->f24->f10;
}

/* Whether an object is one of the turrets that a team of this kind gets. */
static __inline__ s32 is_turret(Vars *vars, Moby *p) {
    u8 none = 10;

    if (vars->f2E4 != none && D_0038EAC0.a594[vars->f2E4] == 2) {
        return p->fBC == 0x2556;
    }
    return p->fBC == 0x1A63 || p->fBC == 0x2555 || p->fBC == 0x2556;
}

/* Takes the owner of a node from its capture point, and gives the node's vehicles, turrets, doors and lamps that owner. */
void func_L01_004CE518(Moby *moby) {
    Vars *vars = moby->fAC;
    Moby *p;
    f32 level;
    s32 i;

    vars->f2E6 = vars->f2E4;
    if (vars->fC == NULL) {
        for (p = D_00222D34; p != NULL; p = p->f28) {
            if (p->fBC == 0x253A || p->fBC == 0x1A27) {
                Capture *capture = p->fAC;

                if (capture->fC == func_L00_005C8380(moby)) {
                    vars->fC = p;
                    if (D_0021DFF0->f23 != 0) {
                        func_L01_004CF6B0(moby);
                    }
                    if (D_0021DFF0->f0A != 0) {
                        if (vars->fC->f20 != 0) {
                            func_L01_004CF868(moby);
                        } else {
                            vars->fC = NULL;
                        }
                    }
                }
            }
        }
    }
    if (vars->fC != NULL) {
        Capture *capture = vars->fC->fAC;

        if ((u8)D_0021DFF0->f0A == 0 || vars->f2E7 == 0 || capture->f4 != 10) {
            vars->f2E4 = capture->f4;
            vars->f2E5 = capture->f8;
        }
        level = capture->f0;
        if (vars->f2E4 != 10) {
            level = (level + 1.0f) * 0.5f;
            if (vars->f2E5 < vars->f2E4) {
                level = 1.0f - level;
            }
        } else {
            if (level < 0.0f) {
                level = -level;
            }
        }
    } else {
        if ((u8)D_0021DFF0->f0A == 0 || vars->f2E7 == 0) {
            vars->f2E5 = vars->f2E4 = 10;
        }
        level = 0.0f;
    }
    {
        Lamp *lamp = vars->f20->fAC;

        lamp->f10 = vars->f2E4;
        lamp->f12 = vars->f2E5;
        lamp->fC = level;
    }
    if (vars->f28 != NULL) {
        if (vars->f28->fBC == 0x1A63 || vars->f28->fBC == 0x2555 || vars->f28->fBC == 0x2556) {
            ((Turret *)vars->f28->fAC)->f31C = vars->f2E4;
            ((Turret *)vars->f2C->fAC)->f31C = vars->f2E4;
        } else if (vars->f28->fBC == 0x20C7 || vars->f28->fBC == 0x2107 || vars->f28->fBC == 0x2557) {
            ((Vehicle *)vars->f28->fAC)->f21C = vars->f2E4;
            ((Vehicle *)vars->f2C->fAC)->f21C = vars->f2E4;
        }
    } else {
        for (p = D_00222D34; p != NULL; p = p->f28) {
            u8 none = 10;
            u8 land = 1;
            u8 both = 2;

            if (vars->f2E4 != none && D_0038EAC0.a5A8[vars->f2E4] == land) {
                if ((vars->f2DC & 4) && (p->fBC == 0x20C7 || p->fBC == 0x2107 || p->fBC == 0x2557)) {
                    Vehicle *v = p->fAC;
                    f32 health = 50.0f;
                    s32 time = 20;

                    if (D_0038EAC0.a594[vars->f2E4] == both) {
                        health = 70.0f;
                        time = 30;
                    }
                    if (v->f220 == func_L00_005C8380(moby) && vars->f28 == NULL) {
                        vars->f28 = p;
                        v->f54 = health + health;
                        v->f5A = v->f59 = v->f58 = time;
                        func_L01_004CFDA0(vars->f28);
                        v->f21C = vars->f2E4;
                    } else if (v->f220 == func_L00_005C8380(moby) && vars->f2C == NULL) {
                        vars->f2C = p;
                        v->f54 = health + health;
                        v->f5A = v->f59 = v->f58 = time;
                        func_L01_004CFDA0(vars->f2C);
                        v->f21C = vars->f2E4;
                    }
                }
            } else if (is_turret(vars, p)) {
                Turret *t = p->fAC;

                if (t->f354 == func_L00_005C8380(moby) && !func_L01_004CE418(moby, p) && vars->f28 == NULL &&
                    p != vars->f2C0 && p != vars->f2C4) {
                    vars->f28 = p;
                    t->f54 = 40;
                    func_L01_004D2D00(vars->f28);
                    t->f31C = vars->f2E4;
                } else if (t->f354 == func_L00_005C8380(moby) && !func_L01_004CE418(moby, p) && vars->f2C == NULL &&
                           p != vars->f2C0 && p != vars->f2C4) {
                    vars->f2C = p;
                    t->f54 = 40;
                    func_L01_004D2D00(vars->f2C);
                    t->f31C = vars->f2E4;
                }
            }
        }
    }
    if (vars->f2C0 != NULL && vars->f2C4 != NULL) {
        if (vars->f2C0->fBC == 0x1A63 || vars->f2C0->fBC == 0x2555 || vars->f2C0->fBC == 0x2556) {
            ((Turret *)vars->f2C0->fAC)->f31C = vars->f2E4;
            ((Turret *)vars->f2C4->fAC)->f31C = vars->f2E4;
        }
    } else if (vars->f2DC & 1) {
        Moby *q;

        for (q = D_00222D34; q != NULL; q = q->f28) {
            if (q->fBC == 0x1A63 || q->fBC == 0x2555 || q->fBC == 0x2556) {
                Turret *t = q->fAC;

                if (t->f354 == func_L00_005C8380(moby) && func_L01_004CE418(moby, q) && vars->f2C0 == NULL &&
                    q != vars->f28 && q != vars->f2C) {
                    vars->f2C0 = q;
                    t->f54 = 70;
                    t->f50 = 70.0f;
                } else if (t->f354 == func_L00_005C8380(moby) && func_L01_004CE418(moby, q) && vars->f2C4 == NULL &&
                           q != vars->f28 && q != vars->f2C) {
                    vars->f2C4 = q;
                    t->f54 = 70;
                    t->f50 = 70.0f;
                } else {
                    continue;
                }
                t->f31C = vars->f2E4;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        s32 idx = i == 0 ? vars->f2B8 : vars->f2F8;

        if (idx != -1 && D_0021DFF0->f0D != 0) {
            Moby *q = D_00222D14 + idx;
            Handler *handler = func_0046D428(q->fBC, 7, 12);

            if (handler != NULL) {
                handler->f0(q, vars->f2E4);
                if (D_0021DFF0->f0A != 0 && D_0021DFF0->f0D != 0 && vars->f2E7 == 0 && vars->f2E4 != 10) {
                    handler->f4(q);
                    show(q);
                }
            }
        }
    }
    if ((D_0021DDB8 & 3) == (((s32)moby >> 8) & 3)) {
        if (vars->f2D4 != -1) {
            Moby *q = D_00222D14 + vars->f2D4;

            if (q != NULL && q->fBC == 0x1388 && D_00222014 != NULL && D_00222014->f0 != NULL) {
                D_00222014->f0(q, vars->f2E4);
            }
        }
        if (vars->f2D0 != -1) {
            Moby *q = D_00222D14 + vars->f2D0;

            if (q != NULL && q->fBC == 0x15EE && D_00222018 != NULL && D_00222018->f0 != NULL) {
                D_00222018->f0(q, vars->f2E4);
            }
        }
        if (vars->f2BC != -1) {
            Moby *q = D_00222D14 + vars->f2BC;

            if (q != NULL && q->fBC == 0x10C2) {
                ((Door *)q->fAC)->f134 = vars->f2E4;
            }
        }
        if (vars->f2EC != -1) {
            Moby *q = D_00222D14 + vars->f2EC;

            if (q != NULL && q->fBC == 0x10C3) {
                ((Door *)q->fAC)->f44 = vars->f2E4;
            }
        }
        if (vars->f2F4 != -1) {
            Moby *q = D_00222D14 + vars->f2F4;

            if (q != NULL && q->fBC == 0x261E && D_0022201C != NULL && D_0022201C->f8 != NULL) {
                D_0022201C->f8(q, vars->f2E4);
            }
        }
    }
}
