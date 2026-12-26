/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004DDA88 (src/levels/39_multiplayer_menu/L39_004DD858.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/levels.h"

/* declared by functions of L39_004D7740.c, which this file was cut from */
extern void ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void *crypto_lib_state_get(void);

/* Runs the installed DSA destructor on a DSA object, or records an error if there is none. */
void dsa_free(void *dsa) {
    void (*fn)(void *) = *(void (**)(void *))((u8 *)crypto_lib_state_get() + 0x24);
    if (fn == 0) {
        ERR_put_error(0xA, 0x67, 0xE, 0, 0);
        return;
    }
    fn(dsa);
}
