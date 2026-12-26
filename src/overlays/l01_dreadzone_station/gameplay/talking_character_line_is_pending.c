#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 func_L00_005C9710(s32);
extern u8 talking_character_lines[];

// Look up a 16-byte table entry by the index at (obj->0xAC)->0xC; return whether its id is set and func_L00_005C9710 accepts it.
s64 talking_character_line_is_pending(u8 *obj) {
    u8 *entry = talking_character_lines + (*(s32 *)(*(u8 **)(obj + 0xAC) + 0xC) << 4);
    s64 result = 0;
    if (*(s32 *)entry != -1) {
        s32 accepted = func_L00_005C9710(*(s16 *)entry) != 0;
        do { result = accepted; } while (0);
    }
    return result;
}
