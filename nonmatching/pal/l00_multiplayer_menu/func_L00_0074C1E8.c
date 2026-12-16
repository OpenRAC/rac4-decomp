/* PAL SCES_532.85 near miss. BYTES 34/352 (11 words differ).
 * First differing words at +0xD8, +0xDC, +0xE0, +0xE4.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0074C1E8 nonmatching/pal/l00_multiplayer_menu/func_L00_0074C1E8.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad[0x264];
    s32 slots[4], first[4], second[4];
} Menu;
typedef struct {
    u8 pad[0x19c];
    s32 state;
    u8 rest[8];
    s32 flags;
    u8 tail[0x414];
} Player;
extern Player D_001EE680[];
extern s32 D_0022134C;
extern s32 func_L00_0074C410(Menu *, s32);
extern void func_L00_0071BB10(s32, s32, s32, f32, f32, f32);

void func_L00_0074C1E8(Menu *menu) {
    u32 i;
    if (~menu->slots[0] == 0 && D_001EE680[0].state == 6) {
        menu->slots[0] = 0;
    }
    for (i = 1; i < 4; i++) {
        if (~menu->slots[i] == 0) {
            s32 j;
            for (j = 1; j < 8; j++) {
                if (func_L00_0074C410(menu, j) == 0 && (D_001EE680[j].flags & 0x80) != 0) {
                    vu0_q position;
                    s32 a, b;
                    menu->slots[i] = j;
                    a = menu->first[i];
                    b = menu->second[i];
                    position = ((vu0_q *)D_0022134C)[i];
                    func_L00_0071BB10(i, a, b, vec_x(position), vec_y(position), vec_z(position));
                }
            }
        }
    }
}
