#include "common.h"
#include "names/core.h"

extern void *libc_memset(void *, s32, s32);
extern int func_001269A0();
extern int start_thread_clean_context();
extern void func_00161890(void);

extern s32 D_00173BB8[];
extern s32 D_212738[];
extern u8 D_2128B0[];
extern void *D_22597F;

s32 D_0021E074 = 0;

typedef struct {
    s32 f0;
    void *f4;
    void *f8;
    s32 fC;
    void *f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} Type1;

/* Initializes the worker thread and clears the table once. */
s32 func_00161BA0(void) {
    Type1 s;
    s32 tid;
    s32 i;

    if (D_0021E074 == 0) {
        libc_memset(D_2128B0, 0, 0x800);
        s.f4 = (void *)func_00161890;
        s.fC = 0x800;
        s.f8 = D_2128B0;
        s.f10 = &D_22597F;
        s.f14 = 1;
        s.f20 = 0;
        tid = func_001269A0(&s);
        D_00173BB8[0] = tid;
        if (tid == -1) {
            return 0;
        }
        start_thread_clean_context(tid, 0);
        for (i = 9; i >= 0; i--) {
            D_212738[i] = 0;
        }
        D_0021E074 = 1;
    }
    return 1;
}
