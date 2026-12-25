/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004E4160 (src/levels/39_multiplayer_menu/L39_004E3B68.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* declared by functions of L39_004DF158.c, which this file was cut from */

typedef struct N_004E3B68 {
    s32 f[8];
} N_004E3B68;

typedef struct V_004E3B68 {
    s32 _p0[3];
    s32 (*fC)(s32, s32 *, s32, s32, s32, s32);
} V_004E3B68;

typedef struct K_004E3B68 {
    s32 f0;
    s32 f4[21];
    V_004E3B68 *f58;
} K_004E3B68;

typedef struct S_004E3B68 {
    s32 _p0[2];
    K_004E3B68 *f8;
} S_004E3B68;

typedef struct B_004E3CB8 {
    u8 _p0[0x10C];
    s32 f10C;
} B_004E3CB8;

typedef struct V_004E3CB8 {
    s32 _p0[2];
    s32 (*f8)(s32, u8 *, s32, s32, u32, s32);
} V_004E3CB8;

typedef struct K_004E3CB8 {
    s32 f0;
    s32 f4[17];
    s32 f48;
    s32 f4C;
    s32 _p50;
    s32 f54;
    V_004E3CB8 *f58;
} K_004E3CB8;

typedef struct S_004E3CB8 {
    s32 _p0[2];
    K_004E3CB8 *f8;
} S_004E3CB8;

typedef struct V_004E3FC0 {
    s32 _p0;
    s32 (*f4)(u8 *, u32 *, u8 *, s32, s32, s32);
} V_004E3FC0;

typedef struct K_004E3FC0 {
    s32 f0;
    s32 f4[17];
    s32 f48;
    s32 f4C;
    s32 _p50;
    s32 f54;
    V_004E3FC0 *f58;
} K_004E3FC0;

typedef struct S_004E3FC0 {
    s32 _p0[2];
    K_004E3FC0 *f8;
} S_004E3FC0;

extern void libc_memset(void *, s32, s32);

/* Writes a type 1 padded block: 0, 1, 0xFF bytes, 0, then the data. Returns 1 if the block is
   too small. */
s32 rsa_pad_type_one(void *ctx, u8 *block, s32 block_len, u8 *data, s32 data_len) {
    s32 i;
    s32 j;
    u8 *p;

    if (block_len < data_len + 11) {
        return 1;
    }
    p = block + block_len - data_len;
    for (i = data_len - 1; i >= 0; i--) {
        p[i] = data[i];
    }
    p = block;
    j = block_len - 3 - data_len;
    *p++ = 0;
    *p++ = 1;
    libc_memset(p, 0xFF, j);
    p[j] = 0;
    return 0;
}
