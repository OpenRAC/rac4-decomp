#include "common.h"
#include "names/game.h"
typedef struct Choice {
    u8 unknown0[8];
    u8 group;
} Choice;
extern Choice *special_mod_def_get(s32);

static inline u32 address(u32 base, u32 offset)
{
    return base + offset;
}

/* Returns 1 if the special mod (1 to 6) is in one of the two owned slots of its weapon. */
s32 special_mod_is_owned(void *inventory, s32 mod)
{
    u8 *entry;
    s32 i;
    if (((u32)mod - 1U) >= 6)
        return 0;
    entry = (u8 *)address((u32)special_mod_def_get(mod)->group * 0x44, (u32)inventory + 0xA6C);
    for (i = 0; i < 2; i++, entry += 4) {
        if (*entry == mod)
            return 1;
    }
    return 0;
}
