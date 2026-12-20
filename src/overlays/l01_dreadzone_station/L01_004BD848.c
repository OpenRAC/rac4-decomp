#include "common.h"

extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 func_L00_005E60A0(s32);
extern s32 func_L00_00702698(s32, s32 *);

typedef union {
    s32 words[23 * 6];
    struct {
        s32 e[3];
        s32 id;
        s32 key;
        s32 pad;
    } rows[23];
} Table;

extern Table D_003AAED8;
extern u8 D_1F87F0[];
s32 D_00221F30 = 0;
s32 D_00221F34 = 0;

/* Picks an eligible table row and applies its entries to the object. */
void func_L01_004BD848(u8 *a0, s32 a1)
{
    u8 *fAC = *(u8 **)(a0 + 0xAC);
    s32 indices[23];
    s32 out;
    s32 i;
    s32 selected;
    s32 bit;
    s32 *keys;
    s32 *ids;
    s32 period;

    if (*(s32 *)(fAC + 0x37C))
        return;
    out = 0;
    keys = &D_003AAED8.words[4];
    ids = keys - 1;
    i = 0;
    period = 20;
    do {
        if (((a1 != 0 ? D_00221F34 : D_00221F30) & (1 << i)) == 0 && keys[i * 6] == a1) {
            if (ids[i * 6] != 0) {
                s32 n = -1;
                s32 j = func_L00_00702698(ids[i * 6], &n);
                s32 m = (n - 1) % period;
                if (D_1F87F0[j * 12 + m * 0x304 + 9] == 0)
                    continue;
            }
            indices[out++] = i;
        }
    } while (++i < 23);
    if (out <= 0)
        return;

    selected = func_L00_005E60A0(out);
    for (i = 0; i < 3; i++) {
        if (D_003AAED8.rows[indices[selected]].e[i] != -1)
            func_L00_005C9638(*(s16 *)&D_003AAED8.rows[indices[selected]].e[i], -1, 3, a0, 0.0f, 2.0f, 0.0f, 32.0f);
    }
    bit = 1 << *(s32 *)(fAC + 0x380);
    if (a1 == 0)
        D_00221F30 |= bit;
    else
        D_00221F34 |= bit;
    *(s32 *)(fAC + 0x380) = indices[selected];
}
