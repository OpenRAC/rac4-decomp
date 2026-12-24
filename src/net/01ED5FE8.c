/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef s32 (*Callback)(s32, s32);

typedef struct {
    s32 f0;
    Callback f4;
    Callback done;
} Request;

typedef struct {
    s32 f0;
    Callback f4;
    void (*handler)(void *);
    s32 argument;
} Call;

extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern Callback D_00169D44[];
extern s32 D_00169D4C;
extern void func_01ED9358(void);
extern s32 func_01E9E8C8(Call *);
extern void func_01ED5F90(void *);

/* Starts a request whose end is told to the caller's function. */
s32 func_01ED5FE8(Request *request, s32 argument) {
    Call call;
    s32 i;

    if (request == 0) {
        return -0x15;
    }
    if (request->f0 == 0) {
        return -0x15;
    }
    if (request->done == 0) {
        return -0x15;
    }
    if (D_00169CD0 != 1) {
        return -0xF;
    }
    if (D_00169CD4 == 0) {
        return -0x10;
    }
    D_00169D44[0] = request->done;
    call.f0 = request->f0;
    call.f4 = request->f4;
    call.handler = func_01ED5F90;
    call.argument = argument;
    func_01ED9358();
    D_00169D4C = 0;
    i = func_01E9E8C8(&call);
    D_00169CD4 = 0;
    return i == 0 ? 0 : -3;
}
