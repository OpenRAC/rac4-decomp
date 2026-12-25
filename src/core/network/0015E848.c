#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Rec10 {
    s32 a;
    s32 b;
    s32 c;
    u8 d;
} Rec10;

extern void func_0015E7A8(void);
extern s32 dme_register_app_handler(void *arg0, void *arg1);
extern s32 func_01EC9238(void);
extern s32 func_01EC9340(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, Rec10 *arg5);
extern s32 func_01EC95D0(void *arg0, void *arg1, s32 arg2);
extern s32 func_01EC9640(s32 a0, void *a1, void *a2, void *a3);
extern void net_session_on_create(void);
extern void net_session_on_update(void);
extern void func_0015F098(void);
extern void func_0015F110(void);
extern void func_0015F1D0(void);
extern void func_0015F228(void);
extern void func_0015FE10(void);
extern void func_0015FE78(void);
extern void func_00160068(void);
extern void func_00160788(void);
extern void func_00160AC0(void);
extern char D_001A4D30[];
extern char D_0021DFF8[];
extern s32 match_setup;
extern s32 D_2124A0[];
extern s32 D_21DBD0;
extern s32 D_21DBD4;
extern s32 D_21DBD8;
extern s32 D_21DBDC;
extern s32 D_21DBE0;
extern s32 D_21DBE4;
extern s32 D_21DBF0;

#define OFS(s, o) ((s32)&(s)[o] - (s32)(s))

/* Registers the two field layouts (0xC0 and 0x1C4 bytes) and the five handlers. */
s32 func_0015E848(void) {
    u8 t1[0xC0];
    Rec10 ra;
    Rec10 rb;
    u8 t2[0x1C4];
    s32 n;

    ra.a = 0x7530;
    ra.b = 2;
    n = 0;
    ra.c = 0;
    ra.d = 0x40;
    rb.a = 0x32;
    rb.b = 2;
    rb.c = 0;
    rb.d = 0x50;
    func_0015E7A8();
    match_setup = 0;
    func_01EC9238();
    func_01EC9340(&n, OFS(t1, 0), 0x10, 6, 4, &ra);
    D_2124A0[0] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x10), 0xC, 0xD, 1, &ra);
    D_2124A0[1] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x1C), 4, 4, 1, &ra);
    D_2124A0[2] = 1 << n;
    n++;
    D_2124A0[3] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x34), 4, 4, 1, &rb);
    D_2124A0[4] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x38), 4, 5, 1, &rb);
    D_2124A0[5] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x3C), 4, 4, 1, &rb);
    D_2124A0[6] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x40), 4, 4, 1, &rb);
    D_2124A0[7] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x44), 4, 6, 1, &rb);
    D_2124A0[8] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x48), 4, 4, 1, &rb);
    D_2124A0[9] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x4C), 4, 4, 1, &rb);
    D_2124A0[10] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0xB8), 2, 3, 1, &rb);
    D_2124A0[13] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x50), 4, 4, 1, &rb);
    D_2124A0[14] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x54), 4, 4, 1, &rb);
    D_2124A0[15] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x58), 4, 4, 3, &rb);
    D_2124A0[16] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x64), 4, 4, 3, &rb);
    D_2124A0[17] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0x70), 4, 4, 3, &rb);
    D_2124A0[18] = 1 << n;
    func_01EC9340(&n, OFS(t1, 0xBA), 2, 3, 1, &rb);
    D_2124A0[19] = 1 << n;
    func_01EC95D0(&D_21DBD4, D_0021DFF8, 0xC0);
    func_01EC9640(D_21DBD4, func_0015F110, func_0015F1D0, func_0015F228);
    n = 0;
    func_01EC9238();
    func_01EC9340(&n, OFS(t2, 0xF0), 1, 1, 0xA, &rb);
    func_01EC9340(&n, OFS(t2, 0xFA), 1, 1, 0xA, &rb);
    func_01EC9340(&n, OFS(t2, 0x104), 1, 1, 0xA, &rb);
    func_01EC9340(&n, OFS(t2, 0x10E), 1, 1, 0xA, &rb);
    func_01EC9340(&n, OFS(t2, 0x1A6), 1, 1, 1, &rb);
    func_01EC9340(&n, OFS(t2, 0x19C), 4, 4, 1, &rb);
    func_01EC9340(&n, OFS(t2, 0x1A0), 4, 4, 1, &rb);
    func_01EC9340(&n, OFS(t2, 0x1A4), 2, 2, 1, &rb);
    func_01EC9340(&n, OFS(t2, 0x1A7), 1, 1, 1, &rb);
    func_01EC9340(&n, OFS(t2, 0x1A8), 1, 1, 1, &rb);
    func_01EC9340(&n, OFS(t2, 0x1A9), 1, 1, 1, &rb);
    func_01EC9340(&n, OFS(t2, 0x1AA), 1, 1, 1, &rb);
    func_01EC9340(&n, OFS(t2, 0x1AC), 2, 3, 1, &rb);
    func_01EC9340(&n, OFS(t2, 0x1AE), 1, 1, 1, &rb);
    func_01EC9340(&n, OFS(t2, 0x1AF), 1, 1, 0xA, &rb);
    func_01EC9340(&n, OFS(t2, 0x1BC), 4, 5, 1, &rb);
    func_01EC9340(&n, OFS(t2, 0x174), 4, 4, 0xA, &rb);
    func_01EC9340(&n, OFS(t2, 0x124), 4, 6, 0xA, &rb);
    func_01EC9340(&n, OFS(t2, 0x14C), 4, 6, 0xA, &rb);
    func_01EC95D0(&D_21DBD0, D_001A4D30, 0x1C4);
    func_01EC9640(D_21DBD0, net_session_on_create, net_session_on_update, func_0015F098);
    dme_register_app_handler(&D_21DBE0, func_00160068);
    dme_register_app_handler(&D_21DBD8, func_0015FE78);
    dme_register_app_handler(&D_21DBE4, func_00160788);
    dme_register_app_handler(&D_21DBDC, func_0015FE10);
    dme_register_app_handler(&D_21DBF0, func_00160AC0);
    return 0;
}
