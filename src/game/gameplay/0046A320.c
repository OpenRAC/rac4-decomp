#include "common.h"
#include "names/game_data.h"

extern s32 D_0021F190;
void *challenge_hooks = 0;

/* If the object at `challenge_hooks` has a callback at +0x10, call it with D_0021F190. */
void func_0046A320(void) {
    void *obj = challenge_hooks;
    if (obj != 0) {
        void (*fn)(s32) = *(void (**)(s32))((u8 *)obj + 0x10);
        if (fn != 0) {
            fn(D_0021F190);
        }
    }
}
