#include "common.h"
#include "names/game.h"

extern s32 alpha_mods_remove_all(s32, s32, s32);
extern s32 omega_mod_remove(s32, s32, s32);
extern s32 special_mod_remove(s32, s32, s32);

// Loop 0x13 times calling three functions
s32 inventory_remove_all_mods(s32 arg0, s32 arg1) {
    s32 counter;

    for (counter = 1; counter < 0x14; counter++) {
        alpha_mods_remove_all(arg0, counter, arg1);
        omega_mod_remove(arg0, counter, arg1);
        special_mod_remove(arg0, counter, arg1);
    }

    return 1;
}
