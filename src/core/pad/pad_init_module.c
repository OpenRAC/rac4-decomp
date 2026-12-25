/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} Type1;

typedef struct {
    Type1 s[4];
} Type2;

extern void func_00129918(u32, void (*)(void *, void *), void *);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern void func_0013B320(void *, void *);

extern s32 D_00167C20;
extern s32 D_00167C24;
extern u8 D_001AEFC0[];
extern Type2 D_001AF010[];
typedef struct {
    s32 size, pad[2], result;
    void *status;
    s32 value, rest[26];
} PadRequest;
extern PadRequest D_001AF200;

/* Clears the per-port pad state, sends the init request to the IOP and registers the pad command
   handler. Returns the server's result. */
s32 pad_init_module(void) {
    s32 i;
    s32 r;
    PadRequest *req;

    for (i = 0; i < 4; i++) {
        D_001AF010[0].s[i].f10 = 0;
        D_001AF010[0].s[i].f18 = 0;
        D_001AF010[0].s[i].f14 = 0;
        D_001AF010[1].s[i].f10 = 0;
        D_001AF010[1].s[i].f18 = 0;
        D_001AF010[1].s[i].f14 = 0;
    }
    req = &D_001AF200;
    req->status = 0;
    req->size = 0x10;
    req->value = D_00167C24;
    if (sce_sif_call_rpc(D_001AEFC0, 1, 0, req, 0x80, req, 0x80, 0, 0) < 0) {
        return 0;
    }
    D_00167C20 = 0;
    r = disable_interrupts();
    func_00129918(0x80000019, func_0013B320, 0);
    if (r == 1) {
        enable_interrupts();
    }
    return req->result;
}
