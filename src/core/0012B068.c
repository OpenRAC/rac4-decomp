/* cflags: @ee29 -O2 -G0 */
/* Sets up the IOP file RPC: registers the handlers, binds the server and reads back its status. */
#include "common.h"

typedef struct Cb {
    void (*fn)(void *);
    void *arg;
} Cb;

extern s32 func_0012D420();
extern s32 func_0012D470();
extern void func_0012A970(void);
extern s32 func_00126BE0(s32);
extern s32 func_00126BC0(s32);
extern s32 D_00164730;
extern u8 D_001A9040[];

typedef struct {
    void (*cb)(void *);
    void *data;
} RpcCb;

typedef struct {
    char b[4];
} W4;

extern RpcCb D_001A92C0;
extern char D_001A9280[];
extern char D_001A9240[];
extern char D_001A8780[];
extern char D_001A87C0[];
extern char *D_001A7B00[];
extern char D_001A9268[];
extern s32 D_00164724;
extern s32 D_00164728[];

void func_0012B020(void *data, Cb *cb);

s32 func_0012B068(void) {
    extern void func_00129D90(s32);
    extern s32 func_0012D420(void);
    extern s32 func_0012D470(void);
    extern void func_00129918();
    extern void func_0012ABD0();
    extern void func_0012B020();
    extern s32 func_0012A538();
    extern void func_0012A970(void);
    extern s32 func_0012AA70();
    s32 r, i;
    char *p;
    W4 w;

    RpcCb *rq = &D_001A92C0;
    func_00129D90(0);
    D_001A92C0.cb = 0;
    rq->data = 0;
    r = func_0012D420();
    func_00129918(0x80000011, func_0012ABD0, D_001A9280);
    func_00129918(0x80000013, func_0012B020, rq);
    if (r != 0) {
        func_0012D470();
    }
    for (;;) {
        r = func_0012A538(D_001A9240, 0x80000001, 0);
        if (r < 0) {
            return -0x16;
        }
        if (*(s32 *)(D_001A9240 + 0x24) != 0) {
            break;
        }
        for (i = 0x100000; i != -1; i--) {
        }
    }
    func_0012A970();
    func_00126BE0(D_00164730);
    for (p = (char *)D_001A9040; p < (char *)D_001A9040 + 0x200; p += 0x10) {
        *(s32 *)(p + 4) = 0;
    }
    func_00126BC0(D_00164730);
    D_001A7B00[0] = D_001A87C0;
    D_001A7B00[1] = D_001A87C0 + 0x440;
    r = func_0012AA70(D_001A9240, 0xFF, 0, D_001A7B00, 8, D_001A8780, 8, 0, 0, 0);
    if (r < 0) {
        return (s32)0xFFFEFFFF;
    }
    *(W4 *)D_001A9268 = *(W4 *)((u32)D_001A8780 | 0x20000000);
    w = *(W4 *)((u32)(D_001A8780 + 4) | 0x20000000);
    D_00164728[0] = (*(s32 *)&w == 2);
    D_00164724 = 1;
    return 0;
}
