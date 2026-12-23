/* Not matching yet: BYTES 34/4696 (tools/try_func.py func_L00_0073BA08 --diff). Not part of the build. */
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
s32 D_00221100 = 0;
s32 D_00221104 = 0;
u8 D_00221108 = 0;
u8 D_00221109 = 0;

extern Ctx *D_00220D14;
extern Glob *D_002233A4;
extern Net *D_0021DFE8;
extern Prof D_172160;
extern s32 D_00223400;
extern s32 D_003B1738[];
extern char D_00221118[];
extern Ids D_00221130;
extern char D_00221140[];
extern Str33 D_004BD118;

extern void *func_0011A518(void *, s32, s32);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_0015B670(char *arg0);
extern void func_0015E718(void);
extern void func_0069D318(void *, void *);
extern s32 func_0070C410(s32);
extern void func_0070C990(void *, void *);
extern s32 func_00771528(Room4C *, s32);
extern void func_007716D8(Room4C *, s32);
extern s32 func_01EC9730(s32 arg0, s32 arg1);
extern void func_L00_005C87D0(s32, s32, s32);
extern s32 func_L00_005C9F50(s32 arg0);
extern void func_L00_00708FC0(void);
extern s32 func_L00_00709AC8(Request *request);
extern void func_L00_0070BBE0(s32, s32, s32, s32);
extern s32 func_L00_0070C328(s32 arg0);
extern int *func_L00_0070C368(int *arg0);
extern void func_L00_0070C3E0(int *arg0, int arg1);
extern s32 func_L00_0070C538(s32 *a0, s32 a1);
extern void func_L00_0070C8C0(s32 object, s32 source);
extern void func_L00_0070E588(void);
extern s32 func_L00_0070E9C8(void);
extern s32 func_L00_0070F288(void);
extern s32 func_L00_0070F878(s32 send_request);
extern s32 func_L00_00719A28(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern s32 func_L00_00719C68(void *arg0, s32 arg1, const u32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 func_L00_00719EE8(void);
extern s32 func_L00_0071B550(Self *arg0, s32 arg1);
extern void func_L00_0071BA48(Self *arg0, u32 arg1);
extern void func_L00_0072EED0(s32 *arg0);
extern void func_L00_0073B970(s32 value, s32 *items);
extern s32 func_L00_0073B9D8(s32 *arg0);
extern s32 func_L00_007647B0(s32);
extern s32 func_L00_00766A78(Room38 *, s32);
extern s32 func_L00_00766C20(u8 *arg0, s32 arg1);
extern void func_L00_0076F280(void *);
extern void func_L00_00772480(s32 arg0, s32 arg1, Blk *arg2);
extern s32 func_L00_00772630(s32 arg0, s32 id, s32 which, Blk *buf);
extern s32 func_L00_00778CF8(u8 *arg0, s32 *arg1);

static inline Group *Cur38(Room38 *p) {
    Group *g = 0;
    if (p->f0 != 0 && p->f4 >= 0) {
        g = &p->groups[p->f4];
    }
    return g;
}

static inline Group *Cur4C(Room4C *p) {
    Group *g = 0;
    if (p->f0 != 0 && p->f4 >= 0) {
        g = &p->groups[p->f4];
    }
    return g;
}

static inline Group *Cur3C(Room3C *p) {
    Group *g = 0;
    if (p->f3D0 != 0 && p->f3D4 >= 0) {
        g = &p->groups[p->f3D4];
    }
    return g;
}

static inline s32 NeedsStats(Room3C *p) {
    u8 r = 0;
    Group *g = Cur3C(p);
    if (g != 0 && p->f3D8 == 0) {
        r++;
    }
    return r;
}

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

static inline u8 IsHost(s32 none) {
    Flag r;
    s32 v = D_002233A4->f34->f0;
    r.v = 0;
    if (v != none) {
        r.v = v == D_003B1738[0];
    }
    return r.v;
}

/* Lobby menu message handler. */
s32 func_L00_0073BA08(Self *s, s32 msg) {
    s32 buf[0x470 / 4];
    Ctx *ctx;
    Who *g34;
    Room38 *g38;
    void *g48;
    Room4C *g4C;
    Obj60 *g60;
    s32 ret;
    s32 flag;
    s32 f688;
    s32 f68C;
    Flag okf;
    s32 state;
    s32 called;
    Prof *prof;
    Glob *g;

    ctx = D_00220D14;
    g = D_002233A4;
    g34 = g->f34;
    ret = 0;
    g38 = g->f38;
    g48 = g->f48;
    g4C = g->f4C;
    g60 = g->f60;
    func_L00_0070C368(buf);
    prof = &D_172160;
    if (prof->f251 != 0) {
        func_0015B670(prof->f2E0);
        prof->f251 = 0;
        func_L00_0070C8C0((s32)buf, (s32)prof->f2E0);
    } else {
        func_0070C990(buf, prof->f490);
    }
    f688 = 0;
    f68C = 0;
    flag = func_L00_0070C538(buf, func_0070C410(0x3A)) != 0;

    if (D_172160.fB8 != 0 && D_172160.fFD != 0 && s->f3C0 == 0) {
        s32 net;
        Room3C *room;

        room = D_002233A4->f3C;
        net = (s32)D_002233A4->f50;
        if ((u8)NeedsStats(room)) {
            Group *ent = 0;

            s->f3C0 = 1;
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

                func_0011A518(top0, 0, 0x10);
                func_0011A518(top1, 0, 0x10);
                func_0011A518(top2, 0, 0x10);
                func_0011A518(top3, 0, 0x10);
                func_0011A518(top4, 0, 0x10);
                func_0011A518(top5, 0, 0x10);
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
                    q0 = func_L00_0073B9D8(top0) / num;
                    q1 = func_L00_0073B9D8(top1) / num;
                    q2 = func_L00_0073B9D8(top2) / num;
                    q3 = func_L00_0073B9D8(top3) / num;
                    q4 = func_L00_0073B9D8(top4) / num;
                    q5 = func_L00_0073B9D8(top5) / num;
                    a0 = sum0 / count;
                    a1 = sum1 / count;
                    a2 = sum2 / count;
                    a3 = sum3 / count;
                    a4 = sum4 / count;
                    a5 = sum5 / count;
                    if (func_L00_00772630(net, D_172160.fD8, 1, &blk)) {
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

    if (~D_003B1738[0] != 0) {
        if (IsHost(none) && D_0021DFE8 != 0) {
            s32 pid;
            s32 idx;
            s32 i;

            func_01EC9730((s32)&pid, D_172160.f8);
            idx = -1;
            for (i = 0; i < 10; i++) {
                if (pid == D_0021DFE8->f104[i]) {
                    idx = i;
                    break;
                }
            }
            if (idx != -1) {
                s32 who = D_0021DFE8->f174[idx];
                s32 id;

                if (who == -1) {
                    id = D_003B1738[0];
                } else {
                    id = func_L00_0070C328(who);
                }
                okf.v = ~id != 0;
            }
        }
    } else {
        okf.v = D_172160.f250;
    }
    }

    if (flag) {
        if (okf.v == 0) {
            s->items[6]->vt->f28(s->items[6], func_L00_005C9F50(0xF8C));
        } else {
            s->items[6]->vt->f28(s->items[6], func_L00_005C9F50(0x1297));
        }
        s->items[6]->vt->f20(s->items[6], 3, 0);
    } else if (D_00221100 >= 0 && D_00221104 >= 0) {
        f688 = 1;
        s->items[6]->vt->f28(s->items[6], func_L00_005C9F50(0xF8C));
        s->items[6]->vt->f20(s->items[6], 4, 0);
    } else if (okf.v == 0) {
        s->items[6]->vt->f28(s->items[6], func_L00_005C9F50(0xF8C));
        s->items[6]->vt->f20(s->items[6], 3, 0);
    } else if (D_00221109 == 0) {
        f68C = 1;
        s->items[6]->vt->f28(s->items[6], func_L00_005C9F50(0x1297));
        s->items[6]->vt->f20(s->items[6], 4, 0);
    } else {
        s->items[6]->vt->f28(s->items[6], func_L00_005C9F50(0xF8C));
        s->items[6]->vt->f20(s->items[6], 3, 0);
    }

    if ((u32)(s->f230 - 7) < 10) {
        s32 id = s->f300[s->f328[s->f230 - 7]];

        if (id != -1 && id != g34->f0 && (Cur38(g38) != 0 || Cur4C(g4C) != 0)) {
            func_0069D318((void *)(s->f240 | 0x2B), (void *)func_L00_005C9F50(0x23C6));
        } else {
            func_0069D318((void *)(s->f240 | 0x2B), D_00221118);
        }
    } else {
        func_0069D318((void *)(s->f240 | 0x2B), (void *)func_L00_005C9F50(0x23C6));
    }

    if (s->f230 != -1) {
        func_L00_0071BA48(s, s->items[s->f230]->vt->f44(s->items[s->f230]));
    } else {
        func_L00_0071BA48(s, -1);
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

        if (~D_003B1738[0] != 0) {
            func_0015E718();
            called = 1;
            func_L00_0076F280(g48);
            if (IsHost(none)) {
                if (func_L00_0070E9C8() == 0) {
                    state = 0x1B;
                    func_L00_00719A28(ctx, func_L00_005C9F50(0x3105), func_L00_005C9F50(0x3639), 4, (s32)func_L00_00719EE8, 0, 0, 0.6f);
                    func_L00_0070E588();
                } else {
                    state = 0x1C;
                }
            } else if (func_L00_0070F288() != 0) {
                state = 0x1C;
            } else {
                if (func_L00_00719A28(ctx, func_L00_005C9F50(0x30FD), func_L00_005C9F50(0x30FE), 3, 0, 0, 0, 0.6f) == 1) {
                    func_L00_0070F878(1);
                    state = 0x1B;
                }
            }
        } else {
            state = 0x1B;
        }
        ret = 1;
    } else if (msg == 7 && D_172160.f258 == 0) {
        if (s->f230 == 6) {
            if (D_172160.f25C != 0) {
                func_L00_005C87D0(D_0021DFE8->f1A4, 0, -1);
            } else if (f688) {
                func_0015E718();
                func_L00_0076F280(g48);
                func_L00_0070BBE0(D_00221100, D_00221104, (s32)D_172160.f1DC, 0);
            } else if (f68C) {
                Request req;
                s32 r;

                func_L00_0072EED0(ctx->f94);
                req.f0 = D_00223400;
                req.f4 = 0;
                {
                    *(Str33 *)req.name = D_004BD118;
                }
                {
                    u8 yes = 1;

                    do {
                        r = func_L00_00709AC8(&req);
                        if (r == 0) {
                            Ctx *c = D_00220D14;

                            s32 x = func_L00_00719A28(c, func_L00_005C9F50(0x2ED6), func_L00_005C9F50(0x3426), 0x18, 0, 0, 0, 0.6f);

                            if (x == 0x10) {
                                r = 1;
                            } else {
                                r = 0;
                            }
                        } else {
                            D_00221109 = yes;
                            D_002210FC = 0x1E;
                        }
                    } while (r == 0);
                }
            }
            ret = 1;
        } else if ((u32)(s->f230 - 7) < 10) {
            s32 n = 0;
            Ids labels;
            s32 list[4];
            Ids types;
            char name[0x10];
            char text[0x40];
            s32 id;

            {
                Ids tmp;

                tmp.s[0] = func_L00_005C9F50(0x3427);
                tmp.s[1] = func_L00_005C9F50(0x3428);
                tmp.s[2] = func_L00_005C9F50(0x3429);
                tmp.s[3] = func_L00_005C9F50(0x342A);
                labels = tmp;
            }
            func_0011A518(list, 0, 0x10);
            types = D_00221130;
            id = s->f300[s->f328[s->f230 - 7]];
            if (id != -1 && id != g34->f0) {
                s32 has38 = 0;
                s32 has4C = 0;

                if (Cur38(g38) != 0) {
                    if (Has38(g38, id)) {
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
                if (Cur4C(g4C) != 0) {
                    if (Has4C(g4C, id)) {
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
                    Ctx *c = D_00220D14;
                    s32 r = func_L00_00719C68(c, func_L00_005C9F50(0x342B), (u32 *)list, n, 0, 0, 1);

                    if (r != -1) {
                        switch (types.s[r]) {
                        case 0: {
                            Room4C *r4C = D_002233A4->f4C;

                            if (has4C) {
                                func_007716D8(r4C, id);
                            }
                            if (func_L00_00766A78(g38, id)) {
                                func_0011D920((s8 *)name, (s8 *)D_00221140, func_L00_005C9F50(0xF98));
                            } else {
                                func_0011D920((s8 *)name, (s8 *)D_00221140, func_L00_005C9F50(0xF99));
                            }
                            func_L00_00719A28(D_00220D14, (s32)name, (s32)D_00221118, 4, 0, 0, 0, 0.6f);
                            break;
                        }
                        case 2: {
                            Ctx *c;

                            func_0011AFC8(name, s->items[s->f230]->f18, 0xE);
                            name[0xE] = 0;
                            func_0011D920((s8 *)text, (s8 *)func_L00_005C9F50(0x1034), name);
                            c = D_00220D14;
                            if (func_L00_00719A28(c, (s32)text, func_L00_005C9F50(0x1031), 3, 0, 0, 0, 0.6f) == 1) {
                                func_L00_00766C20((u8 *)D_002233A4->f38, id);
                            }
                            break;
                        }
                        case 1: {
                            if (has38) {
                                func_L00_00766C20((u8 *)g38, id);
                            }
                            if (func_00771528(g4C, id)) {
                                func_0011D920((s8 *)name, (s8 *)D_00221140, func_L00_005C9F50(0xF9E));
                            } else {
                                func_0011D920((s8 *)name, (s8 *)D_00221140, func_L00_005C9F50(0xF9F));
                            }
                            func_L00_00719A28(D_00220D14, (s32)name, (s32)D_00221118, 4, 0, 0, 0, 0.6f);
                            break;
                        }
                        case 3: {
                            Ctx *c;

                            func_0011AFC8(name, s->items[s->f230]->f18, 0xE);
                            name[0xE] = 0;
                            func_0011D920((s8 *)text, (s8 *)func_L00_005C9F50(0x1034), name);
                            c = D_00220D14;
                            if (func_L00_00719A28(c, (s32)text, func_L00_005C9F50(0x1031), 3, 0, 0, 0, 0.6f) == 1) {
                                func_007716D8(D_002233A4->f4C, id);
                            }
                            break;
                        }
                        }
                    }
                }
            }
            ret = 1;
        }
    }

    if (D_00221108 != 0) {
        Pop *pop = ctx->f108;
        Pop *act = 0;

        if (pop != 0 && pop->fA8 == 1) {
            act = pop;
        }
        if (act == 0) {
            D_00221108 = 0;
            ret = 1;
            func_L00_00719A28(ctx, (s32)D_00221118, func_L00_005C9F50(0x173A), 4, 0, 0, 0, 0.6f);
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
                if (func_L00_00778CF8((u8 *)g60, 0) == 0) {
                    if (func_L00_00719A28(ctx, func_L00_005C9F50(0x2ED6), func_L00_005C9F50(0x3633), 0x28, 0, 0, 0, 0.6f) == 0x20) {
                        func_L00_00708FC0();
                        state = 0xE;
                        done = 1;
                    }
                } else {
                    done = 1;
                }
            } while (done == 0);
        }
        ret = 1;
        func_L00_007647B0(0x2C);
        ctx->f118 = state;
    }

    if (ret == 0) {
        ret = func_L00_0071B550(s, msg);
    }
    if ((u32)(s->f230 - 6) < 0xB) {
        s->items[s->f230]->vt->f20(s->items[s->f230], 5, 0);
    }
    func_L00_0070C3E0(buf, 2);
    return ret;
}
