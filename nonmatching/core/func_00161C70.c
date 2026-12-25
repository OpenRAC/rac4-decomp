/* Not matching yet: BYTES 58/128 (27 words differ) (tools/try_func.py func_00161C70 --diff). Not part of the build. */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
} Request;

extern volatile Request D_00173BB8;
extern s32 D_0021E074;
extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
extern void func_001269F0(s32);
extern void func_001269B0(s32);

/* Waits until the running request is done, then stops and frees its thread. */
void func_00161C70(void) {
    if (D_0021E074 != 0) {
        func_0012D420();
        func_0012D470();
        while (D_00173BB8.f4 != 0) {
        }
        func_001269F0(D_00173BB8.f0);
        func_001269B0(D_00173BB8.f0);
        D_0021E074 = 0;
        D_00173BB8.f0 = -1;
    }
}
