/* Not matching yet: SIZE ours 764 / disc 784 (tools/try_func.py func_L01_004BC818 --diff). Not part of the build. */
#include "common.h"

typedef struct {
    s32 effect;
    s32 bank;
    s32 item;
    s32 kind;
} Choice;

typedef struct {
    u8 pad0[0x300];
    u8 f300_0 : 2;
    u8 ready : 1;
    u8 pad301[3];
} Page;

extern s32 D_0024AD20[];
extern s16 D_0024AD4C[];
extern Choice D_003AADF8[];
extern u8 D_001F87F0[];
extern u8 D_0021DE1A[16];
s32 D_00221F18 = 0;

extern s32 func_0054AB98(s32 id, s32 *row);
extern s32 func_00472560(s32);
extern s32 func_0045D7B0(s16 effect, s16 a, s16 b, s32 c, f32 x, f32 y, f32 z, f32 w);

static __inline__ s32 ready_004BC818(s32 page)
{
    return ((Page *)D_001F87F0)[page].ready;
}

static __inline__ s32 owned_004BC818(s32 item)
{
    s32 n = -1;
    s32 j = func_0054AB98(item, &n);

    return D_001F87F0[j * 12 + (n - 1) % 20 * 0x304 + 9];
}

static __inline__ s32 used_004BC818(s32 i)
{
    return !((D_0021DE1A[0] >> i) & 1);
}

/* Picks an unused entry of the choice table that the player qualifies for, plays its effect and marks it used. */
s32 func_L01_004BC818(u8 *arg0)
{
    u8 *info = *(u8 **)(arg0 + 0xAC);
    s32 list[14];
    s32 count;
    s32 i;

    if (D_0024AD20[0] != 1) {
        if (D_0024AD4C[0] > 0)
            return 0;
        for (i = 0; i < 14; i++) {
            if (D_003AADF8[i].kind != 1)
                continue;
            if (D_003AADF8[i].item != 0) {
                if (!owned_004BC818(D_003AADF8[i].item))
                    continue;
            }
            if (used_004BC818(i)) {
            func_0045D7B0(D_003AADF8[i].effect, D_003AADF8[i].bank, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            D_0021DE1A[0] |= 1 << i;
            *(s32 *)(info + 0xC) = i;
            return 1;
            }
        }
    }
    count = 0;
    for (i = 0; i < 14; i++) {
        if (D_00221F18 & (1 << i))
            continue;
        if (D_003AADF8[i].kind == 2 && !ready_004BC818(5) && !ready_004BC818(7))
            continue;
        if (D_003AADF8[i].item != 0) {
            if (!owned_004BC818(D_003AADF8[i].item))
                continue;
        }
        list[count++] = i;
    }
    if (count <= 0)
        return 0;
    {
        s32 pick = func_00472560(count);
        s32 chosen;

        if (D_003AADF8[list[pick]].effect != -1)
            func_0045D7B0(D_003AADF8[list[pick]].effect, D_003AADF8[list[pick]].bank, 3, (s32)arg0, 0.0f, 2.0f, 0.0f, 32.0f);
        chosen = list[pick];
        *(s32 *)(info + 0xC) = chosen;
        D_00221F18 |= 1 << chosen;
        return 1;
    }
}
