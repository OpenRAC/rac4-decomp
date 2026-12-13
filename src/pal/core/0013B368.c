/* cflags: @ee29 -O2 -G0 */
#include "common.h"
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
extern s32 func_0012A718(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
extern void func_0013B320(void *, void *);

extern s32 D_00167CA0;
extern s32 D_00167CA4;
extern u8 D_001AF040[];
extern Type2 D_001AF090[];
typedef struct {
    s32 size, pad[2], result;
    void *status;
    s32 value, rest[26];
} Request;
extern Request D_001AF280;

s32 func_0013B368__pal(void) {
    s32 i;
    s32 r;
    Request *req;

    for (i = 0; i < 4; i++) {
        D_001AF090[0].s[i].f10 = 0;
        D_001AF090[0].s[i].f18 = 0;
        D_001AF090[0].s[i].f14 = 0;
        D_001AF090[1].s[i].f10 = 0;
        D_001AF090[1].s[i].f18 = 0;
        D_001AF090[1].s[i].f14 = 0;
    }
    req = &D_001AF280;
    req->status = 0;
    req->size = 0x10;
    req->value = D_00167CA4;
    if (func_0012A718(D_001AF040, 1, 0, req, 0x80, req, 0x80, 0, 0) < 0) {
        return 0;
    }
    D_00167CA0 = 0;
    r = func_0012D420();
    func_00129918(0x80000019, func_0013B320, 0);
    if (r == 1) {
        func_0012D470();
    }
    return req->result;
}
