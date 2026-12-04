/* PAL SCES_532.85 near miss.
 * SIZE 240/252. One roster base replaces the three addresses retail keeps live.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0074A4B0 nonmatching/pal/l00_multiplayer_menu/func_L00_0074A4B0.c --diff
 */
#include "pal/l00_roster_001E0DF8.h"

extern void func_0011A518(void *, s32, s32);
extern s32 D_003D3C08[10];

// Sum the fractional parts of each roster slot's named entries into D_003D3C08.
void func_L00_0074A4B0(void) {
    f32 acc[10];
    s32 i;

    func_0011A518(acc, 0, 0x28);
    for (i = 0; i < 10; i++) {
        if (D_001E0DF8.slots[i].count > 0) {
            s32 n;
            s32 *ids;
            u8 *names;
            f32 *part;

            n = D_001E0DF8.slots[i].count;
            ids = D_001E0DF8.slots[i].ids;
            names = &D_001E0DF8.names[0][0];
            part = (f32 *)(names + 0x348);
            do {
                s32 id;
                f32 v;

                id = *ids;
                if (names[id * 16] != 0) {
                    v = part[id];
                    acc[i] += v - (f32)(s32)v;
                }
                ids += 1;
                n -= 1;
            } while (n != 0);
        }
        D_003D3C08[i] = (s32)acc[i];
    }
}
