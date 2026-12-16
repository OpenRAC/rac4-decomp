/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004E4E78 (L39); names from relocations vs retail. */
#include "common.h"


extern s32 (*D_L39_0046D32C)(void *) __attribute__((section(".data")));

typedef struct V_004E4E78 {
    s32 hi;
    u32 lo;
    u32 ns;
} V_004E4E78;

typedef struct T_004E4E78 {
    s32 f0;
    s32 f4;
    V_004E4E78 v;
} T_004E4E78;

extern s32 func_L00_0052C878(T_004E4E78 *out, s32 type, u8 *data, u32 len);

s32 func_L00_00520C78(u8 *data, u32 len, s32 type, V_004E4E78 *out) {
    T_004E4E78 t;
    s32 ret;

    if (out == 0) {
        return 0x2721;
    }
    ret = func_L00_0052C878(&t, type, data, len);
    *out = t.v;
    return ret;
}
