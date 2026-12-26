/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BEDB0 (src/levels/39_multiplayer_menu/L39_004BECF0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 (*D_L39_0046481C)(s32 *, s32, s32, char *, s32) __attribute__((section(".data")));

extern s32 libc_glue_getpid(void);
extern s64 (*crypto_id_callback)(void) __attribute__((section(".data")));

/* Returns the thread id from the installed callback, or from the platform default. */
s64 crypto_thread_id(void) {
    s64 thread_id;

    if (crypto_id_callback == 0) {
        thread_id = libc_glue_getpid();
    } else {
        thread_id = crypto_id_callback();
    }
    return thread_id;
}
