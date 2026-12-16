/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u8 pad0[0x60];
    s32 count;
    u8 pad64[0x1400];
    u8 disabled[0x44];
    s32 selected;
} Unk7119A8;

void func_L00_007119A8(Unk7119A8 *arg0, s32 idx) {
    if (idx < arg0->count) {
        arg0->disabled[idx] = 1;
        if (arg0->selected == idx) {
            while (arg0->selected > 0) {
                arg0->selected--;
                if (!arg0->disabled[arg0->selected]) {
                    return;
                }
            }
            while (arg0->selected < arg0->count - 1) {
                arg0->selected++;
                if (!arg0->disabled[arg0->selected]) {
                    return;
                }
            }
            arg0->selected = -1;
        }
    }
}
