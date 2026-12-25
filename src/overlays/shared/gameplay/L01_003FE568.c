#include "common.h"
#include "names/levels.h"

extern void func_L01_00400E28(void *);
extern void crate_set_broken(void *, s32);
extern s32 D_0021E824;
extern s32 D_0021E828;

/* Resets a crate to state 0 and clears its broken flag, setting it up again when the second
   argument's byte at +0x17D is 0 or 3; if the saved record lists code 9 it is marked broken at
   once. */
void func_L01_003FE568(u8 *crate, u8 *settings, u8 *record) {
    u8 *pvars;
    u8 *codes;
    s32 i;

    crate[0x20] = 0;
    pvars = *(u8 **)(crate + 0xAC);
    if (settings[0x17D] == 0 || settings[0x17D] == 3) {
        func_L01_00400E28(crate);
    }
    *(s32 *)(pvars + 0x224) = 0;
    if (record != 0 && (D_0021E824 != 0 || D_0021E828 != 1)) {
        codes = record + 0x1D;
        if (D_0021E824 != 1) {
            for (i = 0; i < 6; i++) {
                if (codes[i] == 9) {
                    crate_set_broken(crate, 0);
                    i = 6;
                }
            }
        }
    }
}
