#include "common.h"

#include "common.h"
#include "names/game.h"

extern s64 pif_texture_register(void);

// Stores the 64-bit result of `pif_texture_register` through the second pointer argument.
void func_004F3440(s32 arg0, s64 *arg1) {
    *arg1 = pif_texture_register();
}
