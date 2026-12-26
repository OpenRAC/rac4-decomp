/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004CC0A8 (src/levels/39_multiplayer_menu/L39_004CBF70.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern void evp_pkey_free(void);

/* Run the registered key type cleanup hook. */
void evp_pkey_free_forward(void) {
    evp_pkey_free();
}
