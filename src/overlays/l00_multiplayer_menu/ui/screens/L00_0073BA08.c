#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Item Item;
typedef struct ItemVt {
    u8 _p0[0x20];
    void (*f20)(Item *, s32, s32);
    u8 _p24[4];
    void (*f28)(Item *, s32);
    u8 _p2C[0x44 - 0x2C];
    s32 (*f44)(Item *);
} ItemVt;
struct Item {
    u8 _p0[0x18];
    char f18[0x40];
    ItemVt *vt;
};

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x60];
    s32 f230;
    u8 _p234[0x240 - 0x234];
    s32 f240;
    u8 _p244[0x300 - 0x244];
    s32 f300[10];
    s32 f328[10];
    u8 _p350[0x3C0 - 0x350];
    u8 f3C0;
} Self;

typedef struct Ent {
    u8 _p0[0x1C];
    s32 f1C;
} Ent;

typedef struct Group {
    s32 f0;
    s32 count;
    Ent **list;
} Group;

typedef struct Room38 {
    u8 f0;
    s32 f4;
    u8 _p8[0x28 - 8];
    Group groups[1];
} Room38;

typedef struct Room4C {
    u8 f0;
    s32 f4;
    u8 _p8[0x30 - 8];
    Group groups[1];
} Room4C;

typedef struct Room3C {
    u8 _p0[0x3D0];
    u8 f3D0;
    s32 f3D4;
    u8 f3D8;
    u8 _p3D9[0x3E8 - 0x3D9];
    Group groups[1];
} Room3C;

typedef struct Who {
    s32 f0;
} Who;

typedef struct Obj60 {
    u8 _p0[0x168];
    u8 f168;
} Obj60;

typedef struct Glob {
    u8 _p0[0x34];
    Who *f34;
    Room38 *f38;
    Room3C *f3C;
    u8 _p40[0x48 - 0x40];
    void *f48;
    Room4C *f4C;
    void *f50;
    u8 _p54[0x60 - 0x54];
    Obj60 *f60;
} Glob;

typedef struct Pop {
    u8 _p0[0xA8];
    u8 fA8;
} Pop;

typedef struct Ctx {
    u8 _p0[0x94];
    s32 *f94;
    u8 _p98[0x108 - 0x98];
    Pop *f108;
    u8 _p10C[0x118 - 0x10C];
    s32 f118;
} Ctx;

typedef struct Net {
    u8 _p0[0x104];
    u8 f104[10];
    u8 _p10E[0x174 - 0x10E];
    s32 f174[12];
    s16 f1A4;
} Net;

typedef struct Prof {
    u8 _p0[8];
    s32 f8;
    u8 _pC[0xB8 - 0xC];
    u8 fB8;
    u8 _pB9[0xD8 - 0xB9];
    s32 fD8;
    u8 _pDC[0xFD - 0xDC];
    u8 fFD;
    u8 _pFE[0x1DC - 0xFE];
    u8 f1DC[0x250 - 0x1DC];
    u8 f250;
    u8 f251;
    u8 _p252[0x258 - 0x252];
    s32 f258;
    s32 f25C;
    u8 _p260[0x2E0 - 0x260];
    char f2E0[0x490 - 0x2E0];
    u8 f490[8];
} Prof;

typedef struct Request {
    s32 f0;
    s32 f4;
    s32 f8;
    char pad[0xF];
    char name[0x1A0 - 0x1B];
} Request;

typedef struct Str33 {
    char s[0x21];
} Str33;

typedef struct Ids {
    s32 s[4];
} Ids;

typedef struct Blk {
    s32 w[100];
} Blk;

s32 D_002210FC = 0;
s32 D_00221100 = -1;
s32 D_00221104 = -1;
u8 D_00221108 = 0;
u8 D_00221109 = 0;

extern Ctx *mp_menu_manager;
extern Glob *mp_session;
extern Net *match_setup;
extern Prof online_session_state;
extern s32 D_00223400;
extern s32 mp_lobby_slots[];
extern char D_00221118[];
extern Ids D_00221130;
extern char D_00221140[];
extern Str33 D_004BD118;

extern void *libc_memset(void *, s32, s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void func_0015B670(char *arg0);
extern void func_0015E718(void);
extern void gui_element_set_text_level(void *, void *);
extern s32 func_L00_0070C410(s32);
extern void func_L00_0070C990(void *, void *);
extern s32 func_L00_00771528(Room4C *, s32);
extern void func_L00_007716D8(Room4C *, s32);
extern s32 func_01EC9730(s32 arg0, s32 arg1);
extern void func_0045CA60(s32, s32, s32);
extern s32 text_get(s32 arg0);
extern void func_L00_00708FC0(void);
extern s32 func_L00_00709AC8(Request *request);
extern void mp_game_join_with_dialogs(s32, s32, s32, s32);
extern s32 mp_lobby_slot_find(s32 arg0);
extern int *func_L00_0070C368(int *arg0);
extern void func_L00_0070C3E0(int *arg0, int arg1);
extern s32 func_L00_0070C538(s32 *a0, s32 a1);
extern void func_L00_0070C8C0(s32 object, s32 source);
extern void mp_lobby_disband(void);
extern s32 mp_lobby_move_to_new_channel(void);
extern s32 mp_lobby_channel_create(void);
extern s32 func_L00_0070F878(s32 send_request);
extern s32 mp_menu_show_message_box(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 (*arg4)(void), s32 arg5, f32 arg6, s32 arg7);
extern s32 func_L00_00719C68(void *arg0, s32 arg1, const u32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 func_L00_00719EE8(void);
extern s32 func_L00_0071B550(Self *arg0, s32 arg1);
extern void func_L00_0071BA48(Self *arg0, u32 arg1);
extern void func_L00_0072EED0(s32 *arg0);
extern void func_L00_0073B970(s32 value, s32 *items);
extern s32 sum_four_ints(s32 *arg0);
extern s32 func_L00_007647B0(s32);
extern s32 mp_buddies_add(Room38 *, s32);
extern s32 mp_buddies_remove(u8 *arg0, s32 arg1);
extern void func_L00_0076F280(void *);
extern void func_L00_00772480(s32 arg0, s32 arg1, Blk *arg2);
extern s32 func_L00_00772630(s32 arg0, s32 id, s32 which, Blk *buf);
extern s32 mp_channel_join_game_chat(u8 *arg0, s32 *arg1);

/* Returns the current buddy list, or 0 when there is none. */
static inline Group *Cur38(Room38 *p) {
    Group *g = 0;
    if (p->f0 != 0 && p->f4 >= 0) {
        g = &p->groups[p->f4];
    }
    return g;
}

/* Returns the current ignore list, or 0 when there is none. */
static inline Group *Cur4C(Room4C *p) {
    Group *g = 0;
    if (p->f0 != 0 && p->f4 >= 0) {
        g = &p->groups[p->f4];
    }
    return g;
}

/* Returns the current member list of the object at +0x3C of the session, or 0 when there is
   none. */
static inline Group *Cur3C(Room3C *p) {
    Group *g = 0;
    if (p->f3D0 != 0 && p->f3D4 >= 0) {
        g = &p->groups[p->f3D4];
    }
    return g;
}

/* Returns 1 when there is a current member list and the flag at +0x3D8 is still clear. */
static inline s32 NeedsStats(Room3C *p) {
    u8 r = 0;
    Group *g = Cur3C(p);
    if (g != 0 && p->f3D8 == 0) {
        r++;
    }
    return r;
}

/* Returns 1 when the player id is in the current buddy list. */
static inline u8 Has38(Room38 *p, s32 id) {
    s32 found = 0;
    s32 i;
    Group *g = Cur38(p);
    if (g != 0) {
        for (i = 0; i < g->count; i++) {
            if (g->list[i]->f1C == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Returns 1 when the player id is in the current ignore list. */
static inline u8 Has4C(Room4C *p, s32 id) {
    s32 found = 0;
    s32 i;
    Group *g = Cur4C(p);
    if (g != 0) {
        for (i = 0; i < g->count; i++) {
            if (g->list[i]->f1C == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

typedef struct Flag {
    u8 v;
} Flag;

/* Returns 1 when the host id differs from the given none value and equals the local player's id. */
static inline u8 IsHost(s32 none) {
    Flag r;
    s32 v = mp_session->f34->f0;
    r.v = 0;
    if (v != none) {
        r.v = v == mp_lobby_slots[0];
    }
    return r.v;
}

/* Stores the flag that D_00221109 holds. */
static inline void Set(u8 v) { D_00221109 = v; }
/* Returns 1 when the id is not -1. */
static inline u8 Valid(s32 id) {
    return ~id != 0;
}

/* Handles a message for the results screen: updates the continue button, leaves or returns to
   the lobby, and on a player row offers to add or remove a buddy or ignore entry. It also
   averages member statistics and uploads them once. Returns nonzero when the message is
   consumed. */
s32 func_L00_0073BA08(Self *menu, s32 msg) {
    s32 buf[0x470 / 4];
    Ctx *manager;
    Who *local_player;
    Room38 *buddies;
    void *g48;
    Room4C *ignored;
    Obj60 *g60;
    s32 handled;
    s32 flag;
    s32 f688;
    s32 f68C;
    Flag okf;
    s32 state;
    s32 called;
    Prof *prof;
    Glob *g;

    manager = mp_menu_manager;
    g = mp_session;
    local_player = g->f34;
    handled = 0;
    buddies = g->f38;
    g48 = g->f48;
    ignored = g->f4C;
    g60 = g->f60;
    func_L00_0070C368(buf);
    prof = &online_session_state;
    if (prof->f251 != 0) {
        func_0015B670(prof->f2E0);
        prof->f251 = 0;
        func_L00_0070C8C0((s32)buf, (s32)prof->f2E0);
    } else {
        func_L00_0070C990(buf, prof->f490);
    }
    f688 = 0;
    f68C = 0;
    flag = func_L00_0070C538(buf, func_L00_0070C410(0x3A)) != 0;

    if (online_session_state.fB8 != 0 && online_session_state.fFD != 0 && menu->f3C0 == 0) {
        s32 net;
        Room3C *room;

        room = mp_session->f3C;
        net = (s32)mp_session->f50;
        if ((u8)NeedsStats(room)) {
            Group *ent = 0;

            menu->f3C0 = 1;
            ent = Cur3C(room);
            if (ent != 0) {
                s32 top0[4];
                s32 top1[4];
                s32 top2[4];
                s32 top3[4];
                s32 top4[4];
                s32 top5[4];
                s32 sum0;
                s32 sum1;
                s32 sum2;
                s32 sum3;
                s32 sum4;
                s32 sum5;
                s32 count;
                Blk blk;
                s32 i;

                libc_memset(top0, 0, 0x10);
                libc_memset(top1, 0, 0x10);
                libc_memset(top2, 0, 0x10);
                libc_memset(top3, 0, 0x10);
                libc_memset(top4, 0, 0x10);
                libc_memset(top5, 0, 0x10);
                sum0 = 0;
                sum1 = 0;
                sum2 = 0;
                sum3 = 0;
                sum4 = 0;
                sum5 = 0;
                {
                    s32 n = ent->count;

                    if (n > 0x40) {
                        count = 0x40;
                    } else {
                        count = n;
                    }
                }
                if (count > 0) {
                    s32 num;
                    s32 q0;
                    s32 q1;
                    s32 q2;
                    s32 q3;
                    s32 q4;
                    s32 q5;
                    s32 a0;
                    s32 a1;
                    s32 a2;
                    s32 a3;
                    s32 a4;
                    s32 a5;

                    for (i = 0; i < count; i++) {
                        if (func_L00_00772630(net, ent->list[i]->f1C, 0, &blk)) {
                            s32 v0 = blk.w[2];
                            s32 v1 = blk.w[17];
                            s32 v2 = blk.w[11];
                            s32 v3 = blk.w[24];
                            s32 v4 = blk.w[31];
                            s32 v5 = blk.w[38];

                            sum0 += v0;
                            sum1 += v1;
                            sum2 += v2;
                            func_L00_0073B970(v0, top0);
                            sum3 += v3;
                            func_L00_0073B970(v1, top1);
                            sum4 += v4;
                            func_L00_0073B970(v2, top2);
                            sum5 += v5;
                            func_L00_0073B970(v3, top3);
                            func_L00_0073B970(v4, top4);
                            func_L00_0073B970(v5, top5);
                        }
                    }
                    num = count < 5 ? count : 4;
                    q0 = sum_four_ints(top0) / num;
                    q1 = sum_four_ints(top1) / num;
                    q2 = sum_four_ints(top2) / num;
                    q3 = sum_four_ints(top3) / num;
                    q4 = sum_four_ints(top4) / num;
                    q5 = sum_four_ints(top5) / num;
                    a0 = sum0 / count;
                    a1 = sum1 / count;
                    a2 = sum2 / count;
                    a3 = sum3 / count;
                    a4 = sum4 / count;
                    a5 = sum5 / count;
                    if (func_L00_00772630(net, online_session_state.fD8, 1, &blk)) {
                        blk.w[4] = a0;
                        blk.w[5] = a1;
                        blk.w[6] = a2;
                        blk.w[7] = a3;
                        blk.w[8] = a4;
                        blk.w[9] = a5;
                        blk.w[10] = q0;
                        blk.w[11] = q1;
                        blk.w[12] = q2;
                        blk.w[13] = q3;
                        blk.w[14] = q4;
                        blk.w[15] = q5;
                        func_L00_00772480(net, 1, &blk);
                    }
                }
            }
        }
    }

    okf.v = 0;
    {
    s32 none = -1;

    if (Valid(mp_lobby_slots[0])) {
        if (IsHost(none) && match_setup != 0) {
            s32 pid;
            s32 idx;
            s32 i;

            func_01EC9730((s32)&pid, online_session_state.f8);
            idx = -1;
            for (i = 0; i < 10; i++) {
                if (pid == match_setup->f104[i]) {
                    idx = i;
                    break;
                }
            }
            if (idx != -1) {
                s32 who = match_setup->f174[idx];
                s32 id;

                if (who == -1) {
                    id = mp_lobby_slots[0];
                } else {
                    id = mp_lobby_slot_find(who);
                }
                okf.v = Valid(id);
            }
        }
    } else {
        okf.v = online_session_state.f250;
    }
    }

    if (flag) {
        if (okf.v == 0) {
            menu->items[6]->vt->f28(menu->items[6], text_get(0xF8C));
        } else {
            menu->items[6]->vt->f28(menu->items[6], text_get(0x1297));
        }
        menu->items[6]->vt->f20(menu->items[6], 3, 0);
    } else if (D_00221100 >= 0 && D_00221104 >= 0) {
        f688 = 1;
        menu->items[6]->vt->f28(menu->items[6], text_get(0xF8C));
        menu->items[6]->vt->f20(menu->items[6], 4, 0);
    } else if (okf.v == 0) {
        menu->items[6]->vt->f28(menu->items[6], text_get(0xF8C));
        menu->items[6]->vt->f20(menu->items[6], 3, 0);
    } else if (D_00221109 == 0) {
        f68C = 1;
        menu->items[6]->vt->f28(menu->items[6], text_get(0x1297));
        menu->items[6]->vt->f20(menu->items[6], 4, 0);
    } else {
        menu->items[6]->vt->f28(menu->items[6], text_get(0xF8C));
        menu->items[6]->vt->f20(menu->items[6], 3, 0);
    }

    if ((u32)(menu->f230 - 7) < 10) {
        s32 id = menu->f300[menu->f328[menu->f230 - 7]];

        if (id != -1 && id != local_player->f0 && (Cur38(buddies) != 0 || Cur4C(ignored) != 0)) {
            gui_element_set_text_level((void *)(menu->f240 | 0x2B), (void *)text_get(0x23C6));
        } else {
            gui_element_set_text_level((void *)(menu->f240 | 0x2B), D_00221118);
        }
    } else {
        gui_element_set_text_level((void *)(menu->f240 | 0x2B), (void *)text_get(0x23C6));
    }

    if (menu->f230 != -1) {
        func_L00_0071BA48(menu, menu->items[menu->f230]->vt->f44(menu->items[menu->f230]));
    } else {
        func_L00_0071BA48(menu, -1);
    }

    called = 0;
    state = 0x12;
    if (D_002210FC != 0) {
        D_002210FC--;
        if (D_002210FC == 0) {
            state = 0xC;
        }
    } else if (msg == 5) {
        s32 none = -1;

        if (Valid(mp_lobby_slots[0])) {
            func_0015E718();
            called = 1;
            func_L00_0076F280(g48);
            if (IsHost(none)) {
                if (mp_lobby_move_to_new_channel() == 0) {
                    mp_menu_show_message_box(manager, text_get(0x3105), text_get(0x3639), 4, func_L00_00719EE8, 0, 0.6f, 0);
                    mp_lobby_disband();
                    state = 0x1B;
                } else {
                    state = 0x1C;
                }
            } else if (mp_lobby_channel_create() != 0) {
                state = 0x1C;
            } else {
                if (mp_menu_show_message_box(manager, text_get(0x30FD), text_get(0x30FE), 3, 0, 0, 0.6f, 0) == 1) {
                    func_L00_0070F878(1);
                    state = 0x1B;
                }
            }
        } else {
            state = 0x1B;
        }
        handled = 1;
    } else if (msg == 7 && online_session_state.f258 == 0) {
        if (menu->f230 == 6) {
            if (online_session_state.f25C != 0) {
                func_0045CA60(match_setup->f1A4, 0, -1);
            } else if (f688) {
                func_0015E718();
                func_L00_0076F280(g48);
                mp_game_join_with_dialogs(D_00221100, D_00221104, (s32)online_session_state.f1DC, 0);
            } else if (f68C) {
                Request req;
                s32 r;

                func_L00_0072EED0(manager->f94);
                req.f0 = D_00223400;
                req.f4 = 0;
                {
                    *(Str33 *)req.name = D_004BD118;
                }
                {
                    s32 yes = 1;

                    do {
                        r = func_L00_00709AC8(&req);
                        if (r == 0) {
                            Ctx *c = mp_menu_manager;
                            s32 x = mp_menu_show_message_box(c, text_get(0x2ED6), text_get(0x3426), 0x18, 0, 0, 0.6f, 0);

                            if (x == 0x10) {
                                r = 1;
                            } else {
                                r = 0;
                            }
                        } else {
                            Set(yes);
                            D_002210FC = 0x1E;
                        }
                    } while (r == 0);
                }
            }
            handled = 1;
        } else if ((u32)(menu->f230 - 7) < 10) {
            s32 n = 0;
            Ids labels;
            s32 id;

            {
                Ids tmp;

                tmp.s[0] = text_get(0x3427);
                tmp.s[1] = text_get(0x3428);
                tmp.s[2] = text_get(0x3429);
                tmp.s[3] = text_get(0x342A);
                labels = tmp;
            }
            {
            s32 list[4];
            Ids types;
            char name[0x10];
            char text[0x40];

            libc_memset(list, 0, 0x10);
            types = D_00221130;
            id = menu->f300[menu->f328[menu->f230 - 7]];
            if (id != -1 && id != local_player->f0) {
                s32 has38 = 0;
                s32 has4C = 0;

                if (Cur38(buddies) != 0) {
                    if (Has38(buddies, id)) {
                        list[n] = labels.s[2];
                        types.s[n] = 2;
                        has38 = 1;
                        n++;
                    } else {
                        list[n] = labels.s[0];
                        types.s[n] = 0;
                        n++;
                    }
                }
                if (Cur4C(ignored) != 0) {
                    if (Has4C(ignored, id)) {
                        list[n] = labels.s[3];
                        types.s[n] = 3;
                        n++;
                        has4C = 1;
                    } else {
                        list[n] = labels.s[1];
                        types.s[n] = 1;
                        n++;
                    }
                }
                if (n > 0) {
                    Ctx *c = mp_menu_manager;
                    s32 r = func_L00_00719C68(c, text_get(0x342B), (u32 *)list, n, 0, 0, 1);

                    if (r != -1) {
                        switch (types.s[r]) {
                        case 0: {
                            Room4C *r4C = mp_session->f4C;

                            if (has4C) {
                                func_L00_007716D8(r4C, id);
                            }
                            if (mp_buddies_add(buddies, id)) {
                                libc_sprintf((s8 *)name, (s8 *)D_00221140, text_get(0xF98));
                            } else {
                                libc_sprintf((s8 *)name, (s8 *)D_00221140, text_get(0xF99));
                            }
                            mp_menu_show_message_box(mp_menu_manager, (s32)name, (s32)D_00221118, 4, 0, 0, 0.6f, 0);
                            break;
                        }
                        case 2: {
                            Ctx *c;

                            libc_strncpy(name, menu->items[menu->f230]->f18, 0xE);
                            name[0xE] = 0;
                            libc_sprintf((s8 *)text, (s8 *)text_get(0x1034), name);
                            c = mp_menu_manager;
                            if (mp_menu_show_message_box(c, (s32)text, text_get(0x1031), 3, 0, 0, 0.6f, 0) == 1) {
                                mp_buddies_remove((u8 *)mp_session->f38, id);
                            }
                            break;
                        }
                        case 1: {
                            if (has38) {
                                mp_buddies_remove((u8 *)buddies, id);
                            }
                            if (func_L00_00771528(ignored, id)) {
                                libc_sprintf((s8 *)name, (s8 *)D_00221140, text_get(0xF9E));
                            } else {
                                libc_sprintf((s8 *)name, (s8 *)D_00221140, text_get(0xF9F));
                            }
                            mp_menu_show_message_box(mp_menu_manager, (s32)name, (s32)D_00221118, 4, 0, 0, 0.6f, 0);
                            break;
                        }
                        case 3: {
                            Ctx *c;

                            libc_strncpy(name, menu->items[menu->f230]->f18, 0xE);
                            name[0xE] = 0;
                            libc_sprintf((s8 *)text, (s8 *)text_get(0x1034), name);
                            c = mp_menu_manager;
                            if (mp_menu_show_message_box(c, (s32)text, text_get(0x1031), 3, 0, 0, 0.6f, 0) == 1) {
                                func_L00_007716D8(mp_session->f4C, id);
                            }
                            break;
                        }
                        }
                    }
                }
            }
            }
            handled = 1;
        }
    }

    if (D_00221108 != 0) {
        Pop *pop = manager->f108;
        Pop *act = 0;

        if (pop != 0 && pop->fA8 == 1) {
            act = pop;
        }
        if (act == 0) {
            D_00221108 = 0;
            handled = 1;
            mp_menu_show_message_box(manager, (s32)D_00221118, text_get(0x173A), 4, 0, 0, 0.6f, 0);
        }
    }

    if (state != 0x12) {
        s32 done;

        if (called == 0) {
            func_0015E718();
            func_L00_0076F280(g48);
        }
        g60->f168 = 0;
        if (state != 0x1C) {
            done = 0;
            do {
                if (mp_channel_join_game_chat((u8 *)g60, 0) == 0) {
                    if (mp_menu_show_message_box(manager, text_get(0x2ED6), text_get(0x3633), 0x28, 0, 0, 0.6f, 0) == 0x20) {
                        func_L00_00708FC0();
                        state = 0xE;
                        done = 1;
                    }
                } else {
                    done = 1;
                }
            } while (done == 0);
        }
        handled = 1;
        func_L00_007647B0(0x2C);
        manager->f118 = state;
    }

    if (handled == 0) {
        handled = func_L00_0071B550(menu, msg);
    }
    if ((u32)(menu->f230 - 6) < 0xB) {
        menu->items[menu->f230]->vt->f20(menu->items[menu->f230], 5, 0);
    }
    func_L00_0070C3E0(buf, 2);
    return handled;
}
