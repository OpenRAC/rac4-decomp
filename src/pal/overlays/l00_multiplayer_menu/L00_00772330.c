#include "common.h"
#include "pal/global_002234A4.h"

typedef struct Sub80 {
    s32 w[0x20];
} Sub80;

typedef struct Info {
    Sub80 a;
    s32 x80[9];
    u16 xA4;
    u16 xA6;
    u16 xA8;
    u16 xAA;
} Info;

typedef struct Req {
    s32 state;
    s32 id;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    Info info;
    void (*cb)(s32, Info *, s32, s32);
    s32 xD0;
} Req;

typedef struct Svc {
    u8 pad0[0xC];
    s32 xC;
    u8 pad10[0x30];
    void *x40;
} Svc;

typedef struct Msg2 {
    Info info;
    char name[0x18];
} Msg2;

typedef struct Msg3 {
    Info info;
    u8 xAC[0x114];
    char name[0x18];
} Msg3;

typedef struct Msg6 {
    Sub80 a;
    u32 x80;
    u32 x84;
    u32 x88;
    u32 x8C;
    u32 x90;
    u32 x94;
    char name[0x18];
} Msg6;

typedef struct Msg7 {
    Info info;
    s32 xAC;
    s32 xB0;
    char name[0x18];
} Msg7;

extern void func_0011A518(void *, s32, s32);
extern void func_0015B558(s32);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_01EDB090(u8 *, s32, s32);
extern s32 func_01EDB108(u8 *, s32, s32);
extern s32 func_01EDB198(u8 *, s32, s32);
extern s32 func_01EDB210(u8 *, s32, s32);
extern s32 func_01EDB290(u8 *, s32, s32);
extern s32 func_01EDB310(u8 *, s32, s32);
extern void func_01EDB388(void *);
extern void func_L00_007721E0(void *, Req *);
extern void func_L00_00772EB0(Req *, char *);
extern void func_L00_00773488(Req *, s32);
extern u8 D_0015D598[];
extern u8 D_0015D5C0[];
extern u8 D_0015D5E8[];
extern u8 D_0015D610[];
extern u8 D_0015D638[];
extern u8 D_0015D760[];

s32 func_L00_00772330(Req *r)
{
    Svc *svc = D_002234A4;
    void *list = svc->x40;
    s32 s;
    union {
        Msg2 m2;
        Msg6 m6;
        Msg7 m7;
    } u;
    Msg3 m3;

    switch (r->state) {
    case 0:
        break;
    case 1:
        if (r->cb != NULL) {
            r->cb(r->id, &r->info, r->x10, r->xD0);
            r->cb = NULL;
        }
        func_L00_007721E0(list, r);
        break;
    case 2: {

        func_0011A518(&u.m2, 0, sizeof(u.m2));
        u.m2.info = r->info;
        func_L00_00772EB0(r, u.m2.name);
        s = func_01EDB198((u8 *)&u.m2, (s32)D_0015D5E8, 0);
        func_0015B558(s);
        if (s != 0) {
            r->x10 = 1;
            if (r->x8 != 0) {
                func_L00_00773488(r, 2);
            }
        } else {
            func_L00_00773488(r, 8);
        }
        break;
    }
    case 3: {

        func_0011A518(&m3, 0, sizeof(m3));
        m3.info = r->info;
        func_01EDB388(m3.xAC);
        m3.info.xA8 = (m3.info.xA8 | 3) & ~4;
        m3.info.xA6 = (m3.info.xA6 | 3) & ~4;
        m3.info.xA4 = (m3.info.xA4 | 3) & ~4;
        func_L00_00772EB0(r, m3.name);
        s = func_01EDB090((u8 *)&m3, (s32)D_0015D598, 0);
        func_0015B558(s);
        if (s != 0) {
            r->x10 = 1;
            if (r->x8 != 0) {
                func_L00_00773488(r, 3);
            }
        } else {
            func_L00_00773488(r, 9);
        }
        break;
    }
    case 4: {

        func_0011A518(&u.m2, 0, sizeof(u.m2));
        u.m2.info = r->info;
        func_L00_00772EB0(r, u.m2.name);
        s = func_01EDB290((u8 *)&u.m2, (s32)D_0015D760, 0);
        func_0015B558(s);
        if (s != 0) {
            r->x10 = 1;
            if (r->x8 != 0) {
                func_L00_00773488(r, 4);
            }
        } else {
            func_L00_00773488(r, 0xA);
        }
        break;
    }
    case 5: {

        func_0011A518(&u.m2, 0, sizeof(u.m2));
        u.m2.info = r->info;
        func_L00_00772EB0(r, u.m2.name);
        s = func_01EDB210((u8 *)&u.m2, (s32)D_0015D610, 0);
        func_0015B558(s);
        if (s != 0) {
            r->x10 = 1;
            if (r->x8 != 0) {
                func_L00_00773488(r, 5);
            }
        } else {
            func_L00_00773488(r, 0xB);
        }
        break;
    }
    case 6: {

        func_0011A518(&u.m6, 0, sizeof(u.m6));
        u.m6.a = r->info.a;
        u.m6.x94 = 0x100;
        u.m6.x88 = 0xFFFFFFFF;
        u.m6.x84 = 0x0FFFFFFF;
        u.m6.x80 = 0;
        u.m6.x90 = 0;
        func_L00_00772EB0(r, u.m6.name);
        s = func_01EDB310((u8 *)&u.m6, (s32)D_0015D638, 0);
        func_0015B558(s);
        if (s != 0) {
            r->x10 = 1;
            if (r->x8 != 0) {
                func_L00_00773488(r, 6);
            }
        } else {
            func_L00_00773488(r, 0xC);
        }
        break;
    }
    case 7: {

        func_0011A518(&u.m7, 0, sizeof(u.m7));
        u.m7.info = r->info;
        u.m7.xAC = r->x14;
        u.m7.xB0 = r->x18;
        func_L00_00772EB0(r, u.m7.name);
        s = func_01EDB108((u8 *)&u.m7, (s32)D_0015D5C0, 0);
        func_0015B558(s);
        if (s != 0) {
            r->x10 = 1;
            if (r->x8 != 0) {
                func_L00_00773488(r, 7);
            }
        } else {
            func_L00_00773488(r, 0xD);
        }
        break;
    }
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        if ((s32)func_0012FEB0(func_0012E370(), 0x24000) - r->xC > svc->xC) {
            r->x10 = 2;
            if (r->x8 != 0) {
                switch (r->state) {
                case 9:
                    func_L00_00773488(r, 3);
                    break;
                case 10:
                    func_L00_00773488(r, 4);
                    break;
                case 11:
                    func_L00_00773488(r, 5);
                    break;
                case 13:
                    func_L00_00773488(r, 7);
                    break;
                case 8:
                    func_L00_00773488(r, 2);
                    break;
                }
            } else {
                func_L00_00773488(r, 1);
            }
        }
        break;
    }
    return 1;
}
