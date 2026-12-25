#include "common.h"

typedef struct Vt {
    u8 pad0[0x24];
    void (*f24)(void *, s32, s32);
    u8 pad28[0x44 - 0x28];
    s32 (*f44)(void *);
    u8 pad48[0x8C - 0x48];
    s32 (*f8C)(void *);
    s32 (*f90)(void *);
    s32 (*f94)(void *);
    u8 pad98[0xA4 - 0x98];
    void (*fA4)(void *, s32);
    s32 (*fA8)(void *);
    u8 padAC[0xB4 - 0xAC];
    char *(*fB4)(void *);
} Vt;

typedef struct {
    u8 pad0[0x58];
    Vt *vt;
} Elem;

typedef struct {
    u8 pad0[0xB0];
    Elem *fB0[4];
    Elem *fC0;
    u8 padC4[0x104 - 0xC4];
    Elem *f104;
    u8 pad108[0x230 - 0x108];
    s32 f230;
    u8 pad234[0x240 - 0x234];
    s32 f240;
    u8 pad244[0x268 - 0x244];
    s32 f268[1];
} Obj;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Entry;

typedef struct {
    u8 pad0[0x1C];
    s32 x1C;
} Member;

typedef struct {
    s32 x0;
    s32 x4;
    Member **x8;
} Team;

typedef struct {
    u8 x0;
    s32 x4;
    u8 pad8[0x28];
    Team x30[1];
} Teams;

typedef struct {
    u8 x0;
    s32 x4;
    u8 pad8[0x20];
    Team x28[1];
} Friends;

typedef struct {
    u8 pad0[0x34];
    s32 *f34;
    Friends *f38;
    u8 pad3C[0x10];
    Teams *f4C;
    u8 pad50[0xC];
    void *f5C;
} Session;

typedef struct {
    u8 pad0[0xD8];
    void *fD8;
    u8 padDC[0x118 - 0xDC];
    s32 f118;
    s32 f11C;
} Menu;

extern Session *D_002233A4;
extern Menu *D_00220D14;
extern char D_00221190[];

extern void func_0011D920(char *, const char *, ...);
extern s32 func_0011AB04(char *);
extern const char *func_0045E038(s32);
extern void func_L00_0073F330(Obj *);
extern void func_L00_0073F5E8(Obj *);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_0071BA48(Obj *, u32);
extern s32 func_L00_0071B550(Obj *, s32);
extern s32 func_L00_00719A28(void *, const char *, const char *, s32, s32, s32, s32, f32);
extern s32 func_L00_00719B80(void *, const char *, char *, s32, s32, s32, s32, s32, s32);
extern void func_L00_00750918(void *, s32, u8);
extern s32 func_L00_007647B0(s32);
extern Entry *func_L00_00776D08(void *, char *);
extern s32 func_L00_00771528(Teams *, s32);
extern void func_L00_00766C20(Friends *, s32);
extern s32 func_L00_007716D8(Teams *, s32);

/* Returns the current team of teams, or 0 when there is none. */
static inline Team *current_team(Teams *teams) {
    Team *team = 0;

    if (teams->x0 != 0 && teams->x4 >= 0) {
        team = &teams->x30[teams->x4];
    }
    return team;
}

/* Returns the current group of friends, or 0 when there is none. */
static inline Team *current_group(Friends *friends) {
    Team *team = 0;

    if (friends->x0 != 0 && friends->x4 >= 0) {
        team = &friends->x28[friends->x4];
    }
    return team;
}

/* Returns 1 when id is a member of the current team. */
static inline u8 is_in_team(Teams *list, s32 id) {
    s32 found = 0;
    Team *team = current_team(list);
    s32 i;

    if (team != 0) {
        for (i = 0; i < team->x4; i++) {
            if (team->x8[i]->x1C == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Returns 1 when id is a member of the current group of friends. */
static inline u8 is_in_group(Friends *list, s32 id) {
    s32 found = 0;
    Team *team = current_group(list);
    s32 i;

    if (team != 0) {
        for (i = 0; i < team->x4; i++) {
            if (team->x8[i]->x1C == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Handles the input of the ignore list screen: adds, shows and removes ignored players. */
s32 func_L00_0073EC10(Obj *o, s32 key) {
    char name[0x10];
    char msg[0x70];
    Session *session = D_002233A4;
    s32 *self = session->f34;
    Friends *friends = session->f38;
    Teams *teams = session->f4C;
    void *list = session->f5C;
    Menu *menu = D_00220D14;
    s32 i;
    s32 id;
    Entry *p;

    func_L00_0073F330(o);
    {
        s32 a;
        s32 b;
        s32 c;
        s32 fl;

        a = o->fC0->vt->f90(o->fC0);
        b = o->fC0->vt->f8C(o->fC0);
        c = o->fC0->vt->f94(o->fC0);
        fl = o->f240;
        func_L00_00764958(a, b, c, fl | 0x23, fl | 0x24, fl | 0x22, fl | 0x21, fl | 0x1F);
    }
    if (o->fC0->vt->f94(o->fC0) > 0) {
        o->fC0->vt->f24(o->fC0, 4, 0);
        i = o->f230;
        if (i != -1) {
            func_L00_0071BA48(o, o->fB0[i]->vt->f44(o->fB0[i]));
        } else {
            func_L00_0071BA48(o, -1);
        }
        func_L00_0073F5E8(o);
    } else {
        o->fC0->vt->f24(o->fC0, 3, 0);
    }
    if (func_L00_0071B550(o, key) == 1) {
        return 1;
    }
    if (o->f230 == 4) {
        o->f104->vt->f24(o->f104, 2, 0);
    } else {
        o->f104->vt->f24(o->f104, 1, 0);
    }
    if (key == 7) {
        switch (o->f230) {
        case 4:
            i = o->fC0->vt->fA8(o->fC0);
            if (i != -1) {
                func_L00_00750918(menu->fD8, o->f268[i], 1);
                func_L00_007647B0(0x45);
                menu->f118 = 0x1D;
                return 1;
            }
            break;
        case 5:
            {
                Team *team = current_team(teams);

                if (team->x4 >= 26) {
                    func_L00_00719A28(menu, func_0045E038(0x18D3), "", 4, 0, 0, 0, 0.6f);
                    return 1;
                }
            }
            name[0] = 0;
            if (func_L00_00719B80(menu, func_0045E038(0xF90), name, 0, 0xF, 1, 0, 0, 1) == 2) {
                break;
            }
            if (func_0011AB04(name) == 0) {
                break;
            }
            p = func_L00_00776D08(list, name);
            if (p != 0 && p->f18 >= 0) {
                if (p->f18 != *self) {
                    if (!is_in_team(teams, p->f18)) {
                        s32 id = p->f18;

                        if (is_in_group(friends, id)) {
                            func_L00_00766C20(friends, id);
                        }
                        if (func_L00_00771528(teams, p->f18) != 0) {
                            func_0011D920(msg, D_00221190, func_0045E038(0xF9E));
                        } else {
                            func_0011D920(msg, D_00221190, func_0045E038(0xF9F));
                        }
                        func_L00_00719A28(menu, "", msg, 4, 0, 0, 0, 0.6f);
                    } else {
                        func_L00_00719A28(menu, "", func_0045E038(0x128F), 4, 0, 0, 0, 0.6f);
                    }
                } else {
                    func_L00_00719A28(menu, "", func_0045E038(0x3771), 4, 0, 0, 0, 0.6f);
                }
            } else {
                func_0011D920(msg, func_0045E038(0x1175), name);
                func_L00_00719A28(menu, "", msg, 4, 0, 0, 0, 0.6f);
            }
            return 1;
        case 6:
            func_L00_007647B0(0x42);
            menu->f11C = 3;
            return 1;
        case 7:
            func_L00_007647B0(0x43);
            menu->f11C = 0x20;
            return 1;
        }
    }
    if (key == 8 && o->f230 == 4) {
        i = o->fC0->vt->fA8(o->fC0);
        if (i != -1) {
            id = o->f268[i];
            if (id >= 0) {
                const char *format = func_0045E038(0x1034);

                func_0011D920(name, format, o->fC0->vt->fB4(o->fC0));
                if (func_L00_00719A28(menu, name, func_0045E038(0x1031), 3, 0, 0, 0, 0.6f) == 1) {
                    if (func_L00_007716D8(D_002233A4->f4C, id) != 0) {
                        o->fC0->vt->fA4(o->fC0, 0);
                    }
                }
            }
        }
        return 1;
    }
    i = o->f230;
    if (i != -1) {
        func_L00_0071BA48(o, o->fB0[i]->vt->f44(o->fB0[i]));
    } else {
        func_L00_0071BA48(o, -1);
    }
    return 0;
}
