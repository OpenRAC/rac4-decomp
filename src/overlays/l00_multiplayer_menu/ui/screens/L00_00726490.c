#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Vt {
    u8 pad0[0x44];
    s32 (*f44)(void *);
    u8 pad48[0x8C - 0x48];
    s32 (*f8C)(void *);
    s32 (*f90)(void *);
    s32 (*f94)(void *);
    u8 pad98[0xA8 - 0x98];
    s32 (*fA8)(void *);
    u8 padAC[0xB4 - 0xAC];
    s32 (*fB4)(void *);
} Vt;

typedef struct {
    u8 pad0[0x58];
    Vt *vt;
} Elem;

typedef struct {
    u8 pad0[0xB0];
    Elem *fB0[4];
    Elem *sent_list;
    Elem *candidate_list;
    u8 padC8[0x230 - 0xC8];
    s32 f230;
    u8 pad234[0x240 - 0x234];
    s32 f240;
    u8 pad244[0x26C - 0x244];
    s32 invited_ids[0x42];
    s32 candidate_ids[1];
} Obj;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Entry;

typedef struct {
    u8 pad0[0x5C];
    void *f5C;
} Glob;

extern Glob *mp_session;
extern void *mp_menu_manager;
extern char D_00220EC0[];

extern void libc_sprintf(char *, char *, ...);
extern s32 libc_strlen(char *);
extern char *text_get(s32);
extern void func_L00_00726B18(void);
extern void func_L00_00726DD8(Obj *);
extern void func_L00_00764958(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3);
extern s32 func_L00_00726AA8(Obj *);
extern s32 func_L00_00726890(Obj *, s32);
extern s32 func_L00_0071B550(Obj *, s32);
extern s32 mp_menu_show_message_box(void *, char *, char *, s32, s32, s32, s32, f32);
extern s32 func_L00_00719B80(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern void func_L00_007274E0(Obj *, s32);
extern s32 func_L00_007647B0(s32);
extern Entry *func_L00_00776D08(void *, char *);
extern void func_L00_00727220(Obj *, s32);
extern void func_L00_0071BA48(Obj *, u32);

/* Handles the invitation screen: in the sent list a confirmed entry is canceled, and in the
   player list the chosen player is invited, where the first row asks for a name to search.
   Returns 1 when the input is consumed. */
s32 func_L00_00726490(Obj *screen, s32 input) {
    char name[0x10];
    char msg[0xF0];
    void *players;
    Elem *e;
    s32 a;
    s32 b;
    s32 c;
    s32 fl;
    s32 i;
    s32 id;
    s32 id5;
    char *fmt;
    Entry *p;
    s32 ok;
    char *nm;
    char *ms;
    void *w;

    players = mp_session->f5C;
    func_L00_00726B18();
    func_L00_00726DD8(screen);
    {
        s32 a1;
        s32 b1;
        s32 c1;
        s32 fl1;
        e = screen->candidate_list;
        a1 = e->vt->f90(e);
        e = screen->candidate_list;
        b1 = e->vt->f8C(e);
        e = screen->candidate_list;
        c1 = e->vt->f94(e);
        fl1 = screen->f240;
        func_L00_00764958(a1, b1, c1, fl1 | 0xA, fl1 | 0xB, fl1 | 0x9, fl1 | 0x8, fl1 | 0x6);
    }
    {
        s32 a2;
        s32 b2;
        s32 c2;
        s32 fl2;
        e = screen->sent_list;
        a2 = e->vt->f90(e);
        e = screen->sent_list;
        b2 = e->vt->f8C(e);
        e = screen->sent_list;
        c2 = e->vt->f94(e);
        fl2 = screen->f240;
        func_L00_00764958(a2, b2, c2, fl2 | 0x1B, fl2 | 0x1C, fl2 | 0x1A, fl2 | 0x19, fl2 | 0x17);
    }
    if (func_L00_00726AA8(screen) != 0) {
        return 1;
    }
    if (func_L00_00726890(screen, input) != 0) {
        return 1;
    }
    if (func_L00_0071B550(screen, input) != 0) {
        return 1;
    }
    if (input != 7) {
        goto tail;
    }
    {
        switch (screen->f230) {
        case 4:
            e = screen->sent_list;
            i = e->vt->fA8(e);
            if (i >= 0) {
                id = screen->invited_ids[i];
                if (id >= 0) {
                    fmt = text_get(0x1B76);
                    e = screen->sent_list;
                    libc_sprintf(name, fmt, e->vt->fB4(e));
                    if (mp_menu_show_message_box(mp_menu_manager, name, D_00220EC0, 3, 0, 0, 0, 0.6f) == 1) {
                        func_L00_007274E0(screen, id);
                    }
                }
            }
            break;
        case 5:
            func_L00_007647B0(0xAD);
            e = screen->candidate_list;
            i = e->vt->fA8(e);
            if (i >= 0) {
                if (i == 0) {
                    void *d = mp_menu_manager;
                    name[0] = 0;
                    if (func_L00_00719B80(d, D_00220EC0, name, 0, 0xF, 0, 0, 0, 1) != 2) {
                        if (libc_strlen(name) != 0) {
                            nm = name;
                            p = func_L00_00776D08(players, nm);
                            if (p != 0) {
                                id5 = p->f18;
                            }
                            ok = 0;
                            if (p != 0) {
                                ok = p->f18 >= 0;
                            }
                            if ((u8)ok) {
                                func_L00_00727220(screen, id5);
                            } else {
                                ms = msg;
                                libc_sprintf(ms, text_get(0x1175), nm);
                                w = mp_menu_manager;
                                mp_menu_show_message_box(w, text_get(0xFDE), ms, 4, 0, 0, 0, 0.6f);
                            }
                        }
                    }
                } else {
                    s32 k = screen->candidate_ids[i];
                    if (k >= 0) {
                        func_L00_00727220(screen, k);
                    }
                }
            }
            break;
        default:
            goto tail;
        }
        return 1;
    }
tail:
    i = screen->f230;
    if (i != -1) {
        e = screen->fB0[i];
        func_L00_0071BA48(screen, e->vt->f44(e));
    } else {
        func_L00_0071BA48(screen, -1);
    }
    return 0;
}
