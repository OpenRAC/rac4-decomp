#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern void (*shot_kind_handlers[])(void *, u128, s32);

/* Calls the handler for the shot's kind, if there is one, with the shot, a 16-byte position and
   an extra argument. */
void shot_dispatch_handler(u128 *position, u8 *shot, s32 target) {
    void (*handler)(void *, u128, s32) = shot_kind_handlers[*(s16 *)(shot + 0xC)];
    if (handler != 0) {
        handler(shot, *position, target);
    }
}
