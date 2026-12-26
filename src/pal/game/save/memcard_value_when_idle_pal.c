#include "pal/card_state_001719C8.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern void mem_clear_even_range(s32 *, s32);

/* Reads a handle after optional synchronization while ready. */
s32 memcard_value_when_idle_pal(s32 *a)
{
    if (memcard_state_pal[0].f1C4 < 3) {
        if (memcard_state_pal[0].f1CC < 0) {
            if (memcard_state_pal[0].f1D4)
                mem_clear_even_range(a, 64);
            return *a;
        }
        return -1;
    }
    return -1;
}
