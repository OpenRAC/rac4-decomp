/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. SIZE ours 364 / disc 344.
 *
 * The bounded 0x24-byte payload is cleared with the PAL byte-fill helper and
 * the response status starts at zero. An early error can reach 01EA1270
 * before the callback writes that status. The 348-byte trial initializes
 * the status alone and leaves serialized reserved bytes indeterminate.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EC90E0__pal nonmatching/pal/net/func_01EC90E0.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x400];
    void *f400;
    s32 f404;
    u8 pad408[0x58];
    s32 f460;
    s32 f464;
    s32 f468;
} RequestObject;
/* Match the complete transport types in src/net/01EA1270.c. */
typedef struct {
    char _p0[0x468];
    s32 f468;
} Obj_46c;
typedef struct {
    s32 w[11];
} Sub_2c;
typedef struct {
    Obj_46c *obj;
    u8 f4;
    char _p5[3];
    s32 f8;
    Sub_2c sub;
    s32 f38;
    s32 f3C;
} Req_40;
typedef struct {
    s32 f0;
    Sub_2c sub;
} Res_30;

extern s32 func_01EA1270(Req_40 *, Res_30 *, s32);
extern s32 func_01EA4EE0(s32);
extern void *func_0011A518(void *, s32, unsigned int);
extern u8 *D_00167F38;

typedef struct {
    u8 pad00[4];
    u16 f4, f6, f8, fA, fC, fE, f10, f12, f14, f16;
    char f18[12];
} RequestResult;
typedef struct {
    u8 f0;
    u8 pad01[7];
    u16 f8, fA, fC, fE, f10;
    u8 pad12[4];
    char f16[12];
    u8 pad22[2];
} Payload;
typedef struct {
    u8 pad00[0x48];
    RequestResult *(*f48)(RequestObject *, s32);
    u8 pad4C[0x138 - 0x4C];
    RequestObject *f138;
} RequestContext;
typedef struct {
    u8 pad00[0xC];
    u32 fC;
} Input;

extern char *func_0011AFC8(char *, const char *, s32);

s32 func_01EC90E0__pal(RequestObject *object, s32 target)
{
    Req_40 req;
    Res_30 res;
    Input *input;
    RequestResult *result = NULL;
    RequestContext *ctx;
    RequestObject *owner;
    s32 ownerState;
    u16 f4, f8, fC, f10, f14;

    if ((u32)target + 1U >= 0x101U)
        return 0x17;
    if (object == NULL)
        return 8;
    input = object->f400;
    if (input == NULL)
        return 8;
    ctx = (RequestContext *)D_00167F38;
    if (ctx != NULL)
        result = ctx->f48(object, object->f404);
    if (result == NULL)
        return 0x15;
    if (D_00167F38 != NULL && input->fC - 4U < 2U) {
        Payload msg;

        func_0011A518(&msg, 0, sizeof(msg));
        msg.f0 = func_01EA4EE0(object->f404);
        f8 = result->f8;
        fC = result->fC;
        f10 = result->f10;
        f14 = result->f14;
        f4 = result->f4;
        msg.fA = f8;
        msg.fC = fC;
        msg.fE = f10;
        msg.f8 = f4;
        msg.f10 = f14;
        func_0011AFC8(msg.f16, result->f18, 12);
        func_0011A518(&req, 0, sizeof(req));
        req.f4 = 0x50;
        req.sub.w[0] = target;
        owner = ((RequestContext *)D_00167F38)->f138;
        req.f3C = (s32)&msg;
        ownerState = owner->f460;
        req.obj = (Obj_46c *)owner;
        req.f8 = 0xF;
        req.sub.w[10] = ownerState;
        req.f38 = 0x24;
        res.f0 = 0;
        func_01EA1270(&req, &res, 0);
        return 0;
    }
    return 0x15;
}
