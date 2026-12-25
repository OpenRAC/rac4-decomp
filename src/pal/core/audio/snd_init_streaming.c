#include "common.h"
#include "names/pal/core.h"

s32 D_0021DD3C = 0;
s32 D_0021DD78 = 0;
extern s32 func_00158A40(s32, s32, void *);
extern s32 func_00157FA8(void);
extern s32 func_00159498(s32);

/* Starts sound streaming (command 0x2A with four words), waiting first for any pending work.
   Returns the result, which is also stored; returns 0 if already started. */
s32 snd_init_streaming(s32 a, s32 b, s32 c, s32 d) {
    s32 buf[4];
    if (D_0021DD3C == 1) return 0;
    if (D_0021DD78 != 0) {
        while (func_00157FA8() != 0);
    }
    func_00159498(0);
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    buf[3] = d;
    return D_0021DD3C = func_00158A40(0x2A, 0x10, buf);
}

/* Start a two-word request with a completion callback. */
typedef struct {
    s32 f0;
    s32 f4;
} Request;
typedef void (*Callback)(u32, u64);

extern s32 libc_printf(const char *, ...);
extern void func_00127438(void *, void *);
extern s32 sce_sif_check_stat_rpc(void *);
extern void func_00126E20(s32);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, s32);

extern char D_001A48F8[], D_001A4928[], D_001A4870[];
extern u8 D_1C1FC0[];
extern Request D_001C2080[];
extern u32 D_0021DA40, D_0021DA44;
extern u64 D_0021DD88;
s32 D_0021DD38 = 0;
s32 D_0021DDA8 = 0;
Callback D_0021DD80 = 0;

/* Starts an asynchronous sound RPC (function 3) with arguments a and b, saving the callback and
   its argument for completion. Does nothing while one is pending or func_00159498(1) reports
   busy. From rac3-decomp's func_0013CA30. */
void func_001582B8(s32 first, s32 second, Callback callback, u64 context)
{
    D_0021DD38 = 0;
    if (D_0021DD78) {
        if (!D_0021DDA8)
            libc_printf(D_001A48F8);
        return;
    }
    if (func_00159498(1) == 1) {
        if (!D_0021DDA8)
            libc_printf(D_001A4928);
        return;
    }

    D_0021DA40 = 0xFFFFFFFF;
    func_00127438(&D_0021DA40, &D_0021DA44);
    D_0021DD80 = callback;
    D_001C2080[0].f0 = first;
    D_001C2080[0].f4 = second;
    D_0021DD88 = context;
    while (sce_sif_check_stat_rpc(D_1C1FC0)) {
        if (!D_0021DDA8)
            libc_printf(D_001A4870);
        func_00157FA8();
        func_00126E20(0);
    }
    D_0021DD78 = 1;
    sce_sif_call_rpc(D_1C1FC0, 3, 1, D_001C2080, 8, &D_0021DA40, 4, 0, 0);
}
