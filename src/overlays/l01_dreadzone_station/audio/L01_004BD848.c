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

/* Says a random line of a group (0 or 1) that is unused and whose item, if any, the player owns:
   requests each message of the table row and marks it used. Does nothing while pvars +0x37C is
   set. */
void func_L01_004BD848(u8 *moby, s32 group)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 indices[23];
    s32 out;
    s32 i;
    s32 selected;
    s32 bit;
    s32 *groups;
    s32 *items;
    s32 period;

    if (*(s32 *)(vars + 0x37C))
        return;
    out = 0;
    groups = &D_003AAED8.words[4];
    items = groups - 1;
    i = 0;
    period = 20;
    do {
        if (((group != 0 ? D_00221F34 : D_00221F30) & (1 << i)) == 0 && groups[i * 6] == group) {
            if (items[i * 6] != 0) {
                s32 n = -1;
                s32 j = func_L00_00702698(items[i * 6], &n);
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
            func_L00_005C9638(*(s16 *)&D_003AAED8.rows[indices[selected]].e[i], -1, 3, moby, 0.0f, 2.0f, 0.0f, 32.0f);
    }
    bit = 1 << *(s32 *)(vars + 0x380);
    if (group == 0)
        D_00221F30 |= bit;
    else
        D_00221F34 |= bit;
    *(s32 *)(vars + 0x380) = indices[selected];
}
