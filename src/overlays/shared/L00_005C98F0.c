#include "common.h"

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
} Type1;

typedef struct {
    s32 f0;
    Type1 e[256];
} Type2;

extern Type2 D_1F1400;
extern u32 D_0021DA70;
extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);

/* Start the indexed effect unless it ran too long ago. */
s32 func_L00_005C98F0(s16 arg0, s16 arg1, u32 arg2, s32 arg3) {
    u32 start = D_1F1400.e[arg1].f0;
    u32 now = D_0021DA70;

    if (start == 0 || arg2 < now - start) {
        if (start < now) {
            D_1F1400.e[arg1].f0 = now;
        }
        func_L00_005C9638(arg0, arg1, (s16)arg3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    } else {
        return 0;
    }
}
