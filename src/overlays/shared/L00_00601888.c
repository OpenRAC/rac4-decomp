#include "common.h"

typedef struct { u16 f0, f2, f4, f6, f8, fA, fC; s16 fE; } Type1;
typedef struct { u16 f0; s16 f2; } Type2;
typedef struct { u16 f0; union { u16 flags; u8 lo; } f2; u16 f4; s16 f6; u16 f8; u16 fA; u8 padC[0x14]; } Type3;
typedef struct { u16 f0, f2, f4, f6, f8, fA; } Type4;
typedef struct { u16 f0, f2, f4, f6; } Type5;
typedef struct { u16 f0; u8 lo, hi; u16 f4, f6; } Type6;
typedef struct { u16 f0, f2, f4, f6, f8, fA; } Type7;

typedef struct {
    Type1 f0000[0x300];
    s32 f3000;
    Type2 *f3004;
    Type2 *f3008;
    s32 f300C;
    Type4 *f3010;
    s32 f3014;
    Type3 *f3018;
    s32 f301C;
    Type5 *f3020;
    s32 f3024;
    Type6 *f3028;
    s32 f302C;
    s32 f3030;
    s32 f3034;
    s32 f3038;
    s32 f303C;
    Type7 *f3040;
    s32 f3044;
    Type5 *f3048;
    s32 f304C;
    s32 f3050;
    s32 f3054;
    s32 f3058;
} Type8;

/* The stores written as *(u16 *) casts must stay that way: a member store does not make
   the compiler reload D_00222550, and retail reloads it after them. */
extern Type8 *D_00222550;
extern void func_L00_006017A8(void);
s32 D_0021EC20 = 0;

static inline s32 nodeOff(Type3 *n) {
    return !(n->f2.lo & 1);
}

static inline s32 markOff(Type6 *m) {
    return !(m->lo & 1);
}

static inline Type2 *cell(Type8 *g, s32 gi, s32 x, s32 y) {
    return &g->f3008[g->f3010[gi].f4 + (x - g->f3010[gi].f0) * g->f3010[gi].f2 + (y - g->f3010[gi].f0)];
}

static inline s32 sat16(s32 a, s32 b) {
    s32 v = a + b;
    if (v > 0xFFFF) {
        v = 0xFFFF;
    }
    return v;
}

static inline Type2 *pairCell(Type8 *g, s32 a, s32 b) {
    return &g->f3004[a * g->f300C + b];
}

static inline Type5 *newLink(s32 gi, s32 x, s32 y) {
    Type8 *g = D_00222550;
    Type2 *c = cell(g, gi, x, y);
    s32 pos;
    s32 i;

    if (g->f3050) {
        Type5 *r = g->f3048 + c->f0;
        Type5 *end = r + c->f2;
        for (; r != end; r++) {
            if (r->f0 == 0xFFFF) {
                return r;
            }
        }
        return 0;
    }
    if (c->f2 == 0) {
        c->f0 = g->f3044;
        c->f2 = 1;
        g->f3044++;
        return g->f3048 + c->f0;
    }
    pos = c->f0 + c->f2;
    for (i = g->f3044; i > pos; i--) {
        g->f3048[i] = g->f3048[i - 1];
    }
    for (i = 0; i < g->f300C; i++) {
        Type4 *gr = &g->f3010[i];
        s32 a;
        s32 b;
        for (a = gr->f0; a < gr->f0 + gr->f2; a++) {
            for (b = gr->f0; b < gr->f0 + gr->f2; b++) {
                Type2 *t = cell(g, i, a, b);
                if (t->f2 != 0 && t->f0 >= pos) {
                    t->f0++;
                }
            }
        }
    }
    c->f2++;
    g->f3044++;
    return g->f3048 + pos;
}

static inline Type7 *newRoute(s32 ga, s32 gb) {
    Type8 *g = D_00222550;
    Type2 *c = pairCell(g, ga, gb);
    s32 pos;
    s32 i;
    s32 j;

    if (g->f3050) {
        Type7 *r = g->f3040 + c->f0;
        Type7 *end = r + c->f2;
        for (; r != end; r++) {
            if (r->f4 == 0xFFFF) {
                return r;
            }
        }
        return 0;
    }
    if (c->f2 == 0) {
        c->f0 = g->f303C;
        c->f2 = 1;
        g->f303C++;
        return g->f3040 + c->f0;
    }
    pos = c->f0 + c->f2;
    for (i = g->f303C; i > pos; i--) {
        g->f3040[i] = g->f3040[i - 1];
    }
    for (i = 0; i < g->f300C; i++) {
        for (j = 0; j < g->f300C; j++) {
            Type2 *t = &g->f3004[i * g->f300C + j];
            if (t->f2 != 0 && t->f0 >= pos) {
                t->f0++;
            }
        }
    }
    c->f2++;
    g->f303C++;
    return g->f3040 + pos;
}

static inline Type4 *groupOf(Type8 *g, s32 i) {
    return &g->f3010[i];
}

static inline s32 visit(Type1 *e) {
    Type3 *n4 = &D_00222550->f3018[e->f4];
    Type3 *n0;
    Type3 *n2;
    Type5 *q;
    Type5 *qend;
    Type6 *m;

    if (nodeOff(n4)) {
        return 1;
    }
    if (n4->f2.flags & 0x1000) {
        return 1;
    }
    n0 = &D_00222550->f3018[e->f0];
    if (groupOf(D_00222550, n4->f8)->f8 != groupOf(D_00222550, n0->f8)->f8) {
        return 1;
    }
    m = D_00222550->f3028 + e->f6;
    if (markOff(m)) {
        return 1;
    }
    q = D_00222550->f3020 + n4->f4;
    qend = q + n4->f6;
    for (; q != qend; q++) {
        if (q->f0 == e->f2 && q->f2 == e->f6) {
            if (q->f6 == 0) {
                return 1;
            }
            break;
        }
    }
    n2 = &D_00222550->f3018[e->f2];
    *(u16 *)((u8 *)e + 0xA) |= q->f6 | n2->fA;
    if (n4->f8 == n0->f8) {
        Type2 *c;
        Type5 *r;
        Type5 *end;

        *(u16 *)((u8 *)e + 0xC) = 0;
        c = cell(D_00222550, n0->f8, e->f4, e->f0);
        r = D_00222550->f3048 + c->f0;
        end = r + c->f2;
        for (; r != end; r++) {
            if (r->f0 != 0xFFFF && r->f6 == e->fA) {
                if (e->f8 > r->f4) {
                    return 1;
                }
                break;
            }
        }
        if (r == end) {
            r = newLink(n0->f8, e->f4, e->f0);
        }
        r->f0 = q->f0;
        r->f2 = q->f2;
        r->f4 = e->f8;
        r->f6 = e->fA;
    } else {
        Type2 *pc = pairCell(D_00222550, n4->f8, n0->f8);
        Type7 *c = D_00222550->f3040 + pc->f0;
        Type7 *cend = c + pc->f2;

        for (; c < cend; c++) {
            if (c->f4 == 0xFFFF) {
                continue;
            }
            if (e->f4 == c->f0) {
                if (e->f0 == c->f2) {
                    s32 cost = c->f8;
                    s32 mask = c->fA;
                    if (e->f8 >= cost && mask == e->fA) {
                        return 1;
                    }
                } else {
                    Type2 *s = cell(D_00222550, n0->f8, c->f2, e->f0);
                    Type5 *r = D_00222550->f3048 + s->f0;
                    Type5 *end = r + s->f2;
                    for (; r < end; r++) {
                        if (r->f0 != 0xFFFF) {
                            s32 cost = c->f8 + r->f4;
                            s32 mask;
                            if (cost > 0xFFFF) {
                                cost = 0xFFFF;
                            }
                            mask = c->fA | r->f6;
                            if (e->f8 >= cost && mask == e->fA) {
                                return 1;
                            }
                        }
                    }
                }
            } else {
                Type2 *s = cell(D_00222550, n4->f8, e->f4, c->f0);
                Type5 *r = D_00222550->f3048 + s->f0;
                Type5 *end = r + s->f2;
                for (; r < end; r++) {
                    if (r->f0 == 0xFFFF) {
                        continue;
                    }
                    if (e->f0 == c->f2) {
                        s32 cost = r->f4 + c->f8;
                        s32 mask;
                        if (cost > 0xFFFF) {
                            cost = 0xFFFF;
                        }
                        mask = r->f6 | c->fA;
                        if (e->f8 >= cost && mask == e->fA) {
                            return 1;
                        }
                    } else {
                        Type2 *s2 = cell(D_00222550, n0->f8, c->f2, e->f0);
                        Type5 *r2 = D_00222550->f3048 + s2->f0;
                        Type5 *end2 = r2 + s2->f2;
                        for (; r2 < end2; r2++) {
                            if (r2->f0 != 0xFFFF) {
                                s32 cost = r->f4 + c->f8 + r2->f4;
                                s32 mask = r2->f6 | (r->f6 | c->fA);
                                if (cost > 0xFFFF) {
                                    cost = 0xFFFF;
                                }
                                if (e->f8 >= cost && mask == e->fA) {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (e->fC != 0 && n4->f8 != n2->f8) {
            Type4 *gr = &D_00222550->f3010[n4->f8];
            Type3 *first = D_00222550->f3018 + gr->f0;
            Type3 *last = first + gr->f2;
            s32 flags = 0;
            for (; first != last; first++) {
                flags |= first->f2.flags;
            }
            if (!(flags & 0x1000)) {
                s32 ok = 1;
                Type2 *ps = pairCell(D_00222550, n4->f8, n0->f8);
                Type7 *r = D_00222550->f3040 + ps->f0;
                Type7 *rend = r + ps->f2;
                for (; r != rend; r++) {
                    if (r->f0 == e->f4 && r->f4 != 0xFFFF && r->f2 == e->f0 && r->fA == e->fA) {
                        if (e->f8 > r->f8) {
                            ok = 0;
                        }
                        break;
                    }
                }
                if (ok) {
                    if (r == rend) {
                        r = newRoute(n4->f8, n0->f8);
                    }
                    r->f0 = e->f4;
                    r->f2 = e->f0;
                    r->f4 = q->f0;
                    r->f6 = q->f2;
                    r->f8 = e->f8;
                    r->fA = e->fA;
                }
            }
        }
    }
    *(u16 *)((u8 *)n4 + 2) |= 0x1000;
    return 0;
}

/* Depth-first walk over a stack of entries that fills the two range tables, stopping at D_0021EC20 steps when f304C is set. */
void func_L00_00601888(void) {
    s32 count = 0;
    Type8 *g;

    if (D_00222550->f3058 == 0) {
        if (D_00222550->f3014 > 0) {
            func_L00_006017A8();
        }
    }
    while ((D_00222550->f3058 < D_00222550->f3014 || D_00222550->f3054 > 0) &&
           (count++, D_00222550->f304C == 0 || count < D_0021EC20)) {
        g = D_00222550;
        if (g->f3054 == 0) {
            Type3 *n = &g->f3018[g->f3058];
            if (n->f2.flags & 1) {
                g->f0000[0].f0 = g->f3058;
                g->f0000[0].f2 = g->f3058;
                g->f0000[0].f4 = g->f3058;
                g->f0000[0].f6 = 0;
                g->f0000[0].f8 = 0;
                g->f0000[0].fA = 0;
                g->f0000[0].fC = 1;
                g->f0000[0].fE = 0;
                *(u16 *)((u8 *)n + 2) |= 0x1000;
                D_00222550->f3054++;
            }
            D_00222550->f3058++;
        } else {
            Type1 *e = &g->f0000[g->f3054 - 1];
            if (e->fE < 0) {
                if (visit(e) == 0) {
                    *(u16 *)((u8 *)e + 0xE) += 1;
                } else {
                    D_00222550->f3054--;
                }
            } else {
                Type3 *n = &g->f3018[e->f4];
                if (e->fE >= n->f6) {
                    *(u16 *)((u8 *)n + 2) &= 0xEFFF;
                    D_00222550->f3054--;
                } else {
                    Type5 *l = &g->f3020[n->f4] + e->fE;
                    Type1 *next = e + 1;
                    *(u16 *)((u8 *)next + 0) = e->f0;
                    *(u16 *)((u8 *)next + 2) = e->f4;
                    *(u16 *)((u8 *)next + 4) = l->f0;
                    *(u16 *)((u8 *)next + 6) = l->f2;
                    *(u16 *)((u8 *)next + 8) = sat16(l->f4, e->f8);
                    *(u16 *)((u8 *)next + 10) = e->fA;
                    *(u16 *)((u8 *)next + 12) = e->fC;
                    *(s16 *)((u8 *)next + 14) = -1;
                    D_00222550->f3054++;
                    *(u16 *)((u8 *)e + 0xE) += 1;
                }
            }
        }
    }
}
