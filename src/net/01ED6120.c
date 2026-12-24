/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s32 D_00169D28;
extern s32 D_00169D2C;
extern s32 D_00169D30;
extern s32 D_0021D990;
extern s32 func_01E9E630(s32 *);
extern s32 func_01ED5778(void);
extern s32 func_01E9E798(void);
extern void func_01E9E8C8(void *);
extern void func_01ED5FD8(void);

/* When the awaited reply has arrived, clear the wait state and send the follow-up request;
   report any error the poll returned. */
s32 func_01ED6120(void) {
    struct {
        s32 f0;
        s32 f4;
        void (*f8)(void);
        s32 *fC;
    } msg;
    s32 t = 0;
    s32 done;
    s32 r;
    s32 e;

    func_01E9E630(&t);
    if (D_00169CD0 != 1) {
        return -0xF;
    }
    r = func_01ED5778();
    if (r != 0) {
        return r;
    }
    e = func_01E9E798();
    if (D_00169D2C == 1 && D_0021D990 == D_00169D28) {
        D_00169D2C = 0;
        D_0021D990 = 0;
        D_00169D28 = 0;
        msg.f0 = D_00169CD4;
        msg.f4 = 1;
        msg.f8 = func_01ED5FD8;
        msg.fC = &done;
        done = 0;
        func_01E9E8C8(&msg);
        D_00169CD4 = 0;
        if (e == 0) {
            return 0;
        }
        return -3;
    }
    if (e == 0) {
        return 0;
    }
    D_00169D30 = e;
    return -0xA;
}
