/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

typedef struct {
    s32 command, x04, pending;
} Request;

typedef struct {
    u8 pad0[0x10688];
    u64 flags;
    u8 pad10690[4];
    void *x10694;
    u8 pad10698[0x20];
    u32 options;
    u8 pad106BC[0xC];
    s32 semaphore;
    u8 pad106CC[0x14];
    s32 active;
    u8 pad106E4[0x1C];
    Request request;
} MenuState;

extern MenuState D_L00_004885B0;
extern s32 D_L00_004885AC;
extern s32 func_L00_00509F00(void);
extern s32 func_L00_0050A0D8(void);
extern s32 func_L00_00511BE0(void);
extern void func_L00_00511C00(void);
extern void func_L00_00511C28(void);
extern s32 func_00126BE0(s32);
extern void func_00126BC0(s32);

s32 func_L00_004EFC50(void *arg)
{
    MenuState *s = &D_L00_004885B0;
    Request *request = &s->request;
    s32 status;

    if (!arg)
        return -11;
    if (!D_L00_004885AC)
        return -8;
    status = func_L00_00509F00();
    if (status > 0) {
        status = func_L00_0050A0D8();
        if (status < 0)
            return status;
        if (!status)
            return -404;
    } else if (status < 0)
        return status;
    if (!func_L00_00511BE0())
        return -3;

    s->x10694 = arg;
    s->flags = (s->flags & ~0x3800) | 0x800;
    s->flags &= ~0x700;
    status = func_L00_00509F00();
    if (status > 0) {
        if (!(D_L00_004885B0.options & 1))
            s->flags = (s->flags & ~0xC000) | 0x8000;
        else
            s->flags &= ~0xC000;
    } else if (status != 0) {
        return status;
    } else {
        s->flags &= ~0xC000;
    }
    s->active = 1;
    func_00126BE0(D_L00_004885B0.semaphore);
    request->command = 9;
    request->pending = 1;
    func_00126BC0(D_L00_004885B0.semaphore);
    func_L00_00511C00();
    func_L00_00511C28();
    return 0;
}
