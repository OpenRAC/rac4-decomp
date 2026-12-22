/* cflags: -G16 */
#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 x[10];
    u8 y[10];
    u8 z[10];
    u8 a[10];
    u8 b[10];
    u8 c[10];
    s32 next[2];
    s32 last[2];
    u8 pad54[0x6C - 0x54];
    s32 held[2];
} Data;
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[3];
    u16 f34;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Data *data;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Object;
typedef struct {
    u8 pad0[0xC];
    s32 count;
    u8 pad10[0x68 - 0x10];
    s32 f68;
    u8 pad6C[0x80 - 0x6C];
    s32 team[2];
    u8 pad88[0x580 - 0x88];
    s16 f580[10];
    u8 f594[3][10];
    u8 pad5B2[2];
    f32 time[2];
    u8 pad5BC[0x5F0 - 0x5BC];
    u8 f5F0[10];
} Board;
typedef struct {
    u8 pad0[9];
    s8 f9;
    u8 fA;
    u8 padB[3];
    s8 fE;
    u8 padF[0x23 - 0xF];
    u8 f23;
    u8 pad24[2];
    u8 f26;
    u8 f27;
    s8 f28;
    s8 f29;
    u8 f2A;
} Sys;
typedef struct {
    u8 pad0[0x1A9];
    u8 f1A9;
} Mode;
typedef struct {
    u8 pad0[0x14];
    s32 count;
    u8 pad18[0x218 - 0x18];
    s32 now;
} Game;
typedef struct {
    s32 f0;
    u8 pad4[0x2F10 - 4];
    s32 slot;
    s32 side;
    u8 pad2F18[0x2FEA - 0x2F18];
    u8 id;
    u8 pad2FEB[0x31F0 - 0x2FEB];
} Player;
typedef struct {
    s32 f0;
    s32 item;
    u8 pad8[0x10];
} Entry;
typedef struct {
    u8 pad0[0x48B0];
    s32 f48B0;
    u8 pad48B4[0x48C8 - 0x48B4];
    s32 f48C8;
} Save;

extern Sys *D_0021DFF0;
extern Mode *D_0021DFE8;
extern s32 D_0021DDB8;
extern s32 D_0021DE10;
extern s32 *D_0021DDA4;
typedef struct { s32 f0; u8 f4; u8 f5; u8 f6; u8 pad[0xC4 - 7]; } Options;
extern Options D_00171D38;
extern Board D_L41_0036D600;
extern u8 D_L41_0036DB94[];
extern u8 D_L41_0036DB9E[];
extern s32 D_L41_00381520[];
extern Player D_L41_00347AA0[];
extern char D_L41_00375750[][128];
extern Entry D_L41_00375B50[][4];
extern Save D_001F1400;
extern Game D_00172160;

extern void func_004E1A58(Object *, s32);
extern s32 func_00505B20(void);
extern void func_00505AD8(s32);
extern void func_0046BDD0(Object *);
extern void func_L41_0040E2C0(s32);
extern void func_L01_006B3D48(Object *, s32, s32);
extern void func_00473A88(Object *, s32, s32);
extern void func_L00_00623208(s32);
extern void func_L00_00622220(s32, s32);
extern void func_L00_006295A0(s32, s32);
extern void func_L00_00654088(s32, f32);
extern f32 func_L41_0040F390(Object *, s32);
extern s32 func_L41_0040E0E0(u8);
extern void func_00497980(s32);
extern char *func_0045E038(s32);
extern char *func_0011A9EC(char *, const char *);
extern void func_0011A5D0(char *, char *);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_0045D888(s32);
extern void func_L01_0056FC88(s32, s32);
extern s32 func_L00_0061E770(u8);
extern void func_L00_0061E610(u8, char *, s32);
extern s32 func_L41_0040F778(Object *, s32);
extern s32 func_L41_0040F578(Object *, s32);
extern s32 func_L41_0040DE98(u8);
extern void func_00496CB0(u8, s32);
extern void func_004A52C0(u8, f32);
extern void func_L41_0040E548(u8);
extern void func_L41_0040E680(u8, s32);
extern void func_L41_0040EA88(u8);
extern void func_L41_0040EB60(u8);
extern void func_L41_0040DF30(u8);
extern void func_004E1F90(s32, s32, Object *);
extern void func_0045D950(s32, s32, s32);
extern s32 func_L41_0040F128(Player *);
extern void func_L41_0040F4E0(Object *, s32, s32, s32);
extern s32 func_L41_0040ED70(u8);
extern void func_L41_0040E010(u8);
extern void func_L41_0040EDE0(u8);
extern void func_L41_0040EBC8(u8);
extern void func_L41_0040DD68(u8);

static inline s32 first_time(Object *obj)
{
    s32 v = obj->fBE;

    if ((v ^ 1) & 1) {
        obj->fBE = v | 1;
        return 1;
    }
    return 0;
}

void func_L41_004109B8(Object *obj)
{
    Data *d;
    s32 saved;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    obj->f98 = 0;
    obj->f34 = (obj->f34 | 0x41) & 0xEFFF;
    d = obj->data;
    func_004E1A58(obj, 1);
    saved = func_00505B20();
    func_00505AD8(0);

    switch (obj->state) {
    case 0:
        if (D_0021DFE8->f1A9) {
            func_00505AD8(saved);
            func_0046BDD0(obj);
            return;
        }
        if (D_0021DFF0->f2A == 1) {
            D_L41_00381520[0] = 0x758D;
        } else {
            D_L41_00381520[0] = 0x758C;
        }
        obj->f30 = 0xFF;
        for (j = 0; j < 10; j++) {
            d->x[j] = 0;
            d->y[j] = 0;
            d->z[j] = 0;
        }
        for (j = 0; j < 2; j++) {
            d->a[j] = 0;
            d->b[j] = 0;
            d->c[j] = 0;
        }
        for (k = 0; k < D_00172160.count; k++) {
            func_L41_0040E2C0(k);
        }
        if (d->f4 <= 0) {
            d->f4 = D_0021DFF0->f29;
        }
        d->f4 *= 1000;
        func_L01_006B3D48(obj, -1, 1);
        func_00473A88(obj, 1, -1);
        break;
    case 1:
        if (first_time(obj) && D_0021DFF0->f9) {
            func_L00_00623208(D_L41_0036D600.f68);
        }
        if ((D_0021DDB8 & 3) == (((s32)obj >> 8) & 3)) {
            for (n = 0; n < D_L41_0036D600.count; n++) {
                if (D_0021DFF0->f23) {
                    func_L00_00622220(n, D_L41_0036D600.f5F0[n]);
                } else {
                    func_L00_00622220(n, D_L41_0036D600.f580[n]);
                }
                if (D_0021DFF0->f9) {
                    func_L00_006295A0(n, D_L41_0036D600.f5F0[n]);
                }
            }
        }
        if (D_0021DFF0->f9 && D_0021DFF0->fE && !D_0021DFF0->fA) {
            Player *p;

            for (i = 0; p = &D_L41_00347AA0[i], i < *D_0021DDA4; i++) {
                s32 team = D_L41_0036D600.team[p->side];
                s32 mine = 1;

                if (D_0021DFF0->f27 == 1 && p->f0 != team) {
                    mine = 0;
                }
                if (mine) {
                    f32 t = D_L41_0036D600.time[p->side];
                    s32 side = p->side;

                    if (t < 60.0f) {
                        f32 left = 60.0f - t;

                        if (t == 0.0f) left = 0.0f;
                        t = left;
                        func_L00_00654088(side, t);
                    } else {
                        if (D_0021DFF0->f28) {
                            if (60.0f <= t && d->held[p->side] > 0) {
                                s32 gone = D_00172160.now - d->held[p->side];
                                s32 total = D_0021DFF0->f26 * 1000;
                                f32 r;

                                total = (f32)total * func_L41_0040F390(obj, p->side);
                                r = (f32)(total - gone) / 1000.0f;
                                r += 1.0f;
                                if (r < 0.0f) r = 0.0f;
                                func_L00_00654088(p->side, r);
                            }
                        }
                        if (D_0021DFF0->f27 != 3 && func_L41_0040E0E0(p->id)) {
                            f32 r = (f32)(d->f4 - (D_00172160.now - d->next[p->side])) / 1000.0f;
                            s32 kind;
                            s32 secs;
                            char buf[0x80];

                            r += 1.0f;
                            if (r < 0.0f) r = 0.0f;
                            if (d->last[p->side] && D_00172160.now >= d->last[p->side]) {
                                func_00497980(0x1C);
                                d->last[p->side] += 1000;
                            }
                            kind = 1;
                            if (D_L41_0036DB94[p->side]) kind = 2;
                            if (D_L41_0036DB9E[p->side]) kind = 3;
                            secs = r;
                            func_0011A9EC(buf, func_0045E038(0x25F7));
                            func_0011A5D0(buf, ": %2d");
                            func_0011D920(D_L41_00375750[p->id], buf, kind, secs);
                            if (D_00171D38.f5) {
                                if (func_0045D888(0x2E9D)) {
                                    func_L01_0056FC88(0x2E9D, 1);
                                    D_001F1400.f48B0 |= 1 << ((D_0021DE10 - 1) % 20);
                                }
                                if (func_0045D888(0x2E9F)) {
                                    func_L01_0056FC88(0x2E9F, 1);
                                    D_001F1400.f48C8 |= 1 << ((D_0021DE10 - 1) % 20);
                                }
                            }
                            if (!func_L00_0061E770(p->id)) {
                                func_L00_0061E610(p->id, D_L41_00375750[p->id], 2);
                            }
                        }
                    }
                }
                if (D_0021DFF0->f27 != 3) {
                    if (60.0f <= D_L41_0036D600.time[p->side] && d->held[p->side] == 0
                        && !func_L41_0040F778(obj, p->side) && !func_L41_0040F578(obj, p->side)
                        && !func_L41_0040DE98(p->id)) {
                        s32 kind = 1;
                        s32 have;

                        if (D_L41_0036DB94[p->side]) kind = 2;
                        if (D_L41_0036DB9E[p->side]) kind = 3;
                        have = 0;
                        switch (kind) {
                        case 1:
                            if (d->x[p->slot]) {
                                have = 1;
                            } else {
                                have = 0;
                            }
                            break;
                        case 2:
                            if (d->y[p->slot]) {
                                have = 1;
                            } else {
                                have = 0;
                            }
                            break;
                        case 3:
                            if (d->z[p->slot]) {
                                have = 1;
                            } else {
                                have = 0;
                            }
                            break;
                        }
                        if (!func_L41_0040E0E0(p->id) && !have) {
                            u8 id;

                            func_00496CB0(p->id, 0x2320);
                            func_004A52C0(p->id, 2.0f);
                            id = p->id;
                            func_L41_0040E548(id);
                            func_L41_0040E680(id, kind);
                            func_L41_0040EA88(id);
                            func_L41_0040EB60(id);
                            func_L41_0040DF30(id);
                            func_004E1F90(0, 0x10, obj);
                            func_0045D950(0x2F5B, 0x63C, 2);
                        } else if (func_L41_0040E0E0(p->id) && !have) {
                            s32 idx;

                            func_00496CB0(p->id, 0x2320);
                            func_004A52C0(p->id, 2.0f);
                            func_0045D950(0x2F5B, 0x63C, 2);
                            idx = func_L41_0040F128(p);
                            if (idx >= 0) {
                                func_004E1F90(1, 0x10, obj);
                                func_L41_0040F4E0(obj, p->slot, kind, D_L41_00375B50[p->id][idx].item);
                                switch (kind) {
                                case 1:
                                    d->x[p->slot] = D_L41_00375B50[p->id][idx].item;
                                    break;
                                case 2:
                                    d->y[p->slot] = D_L41_00375B50[p->id][idx].item;
                                    break;
                                case 3:
                                    d->z[p->slot] = D_L41_00375B50[p->id][idx].item;
                                    break;
                                }
                            }
                        } else if (func_L41_0040E0E0(p->id) && have) {
                            u8 id = p->id;

                            if (func_L41_0040ED70(id)) {
                                func_L41_0040E548(id);
                                func_L41_0040E010(id);
                            }
                        }
                        func_L41_0040EDE0(p->id);
                        func_L41_0040EBC8(p->id);
                        func_L41_0040DD68(p->id);
                    } else if (func_L41_0040E0E0(p->id)) {
                        if (func_L41_0040ED70(p->id)) {
                            u8 id = p->id;

                            func_L41_0040E548(id);
                            func_L41_0040E010(id);
                        }
                        func_L41_0040EDE0(p->id);
                        func_L41_0040EBC8(p->id);
                        func_L41_0040DD68(p->id);
                    }
                }
            }
        }
        break;
    }
    func_00505AD8(saved);
}
