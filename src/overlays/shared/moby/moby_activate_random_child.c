#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E60D0(s32, s32);
extern void func_L00_0066CCE8(void *, s32);
extern s32 func_L00_0066D220(s32, s32, void *);
extern s32 moby_activate_child_by_index(u8 *arg0, s32 arg1);

// Counts set flag bits, picks the Nth one and clears it, then notifies.
void moby_activate_random_child(u8 *moby) {
    s32 set_count;
    s32 *vars;
    s32 i;
    s32 j;
    s32 pick;
    s32 sel;
    s32 n;
    s32 v;

    if (moby[0x20] < 8) {
        vars = *(s32 **)(moby + 0xAC);
        set_count = 0;
        for (i = 0; i < 6; i++) {
            set_count += (vars[3] >> i) & 1;
        }
        if (((set_count - 1) & 1) == 0) {
            func_L00_0066CCE8(moby, 1);
            v = 3 - set_count / 2;
            vars[0x340 / 4] = v;
            func_L00_0066D220(v, 4, moby);
        }
        pick = func_L00_005E60D0(0, set_count);
        n = 0;
        sel = 0;
        for (j = 0; j < 6; j++) {
            if ((vars[3] >> j) & 1) {
                if (n == pick) {
                    vars[3] &= ~(1 << j);
                    sel = j;
                    break;
                }
                n++;
            }
        }
        moby_activate_child_by_index(moby, sel);
    }
}
