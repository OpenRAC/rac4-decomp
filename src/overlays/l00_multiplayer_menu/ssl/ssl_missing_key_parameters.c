/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004CC018 (src/levels/39_multiplayer_menu/L39_004CBF70.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/levels.h"

extern s32 evp_pkey_missing_parameters(void *);

/* Returns whether a public key is missing its parameters, or 0 if the algorithm setup call
   reports nothing. */
s32 ssl_missing_key_parameters(void *pkey) {
    if (ssl_test_algorithms(2) != 0) {
        return evp_pkey_missing_parameters(pkey);
    }
    return 0;
}
