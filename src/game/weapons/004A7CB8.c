#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_00547AC8(s32);
extern void *weapon_def_get(s32, s32);
void func_004A8050(s32 arg0, s32 arg1);
typedef struct Type1 {
    char pad[0x98];
    s32 f98;
    char pad9C[0x1c];
} Type1;
extern Type1 quick_select[];
/* Mark the indexed entry after validating the requested object. */
s32 func_004A7CB8(s32 index, s32 value)
{
    if (func_00547AC8(value) && *((u8 *)weapon_def_get(value, 0) + 0x28)) {
        func_004A8050(index, value);
        quick_select[index].f98 |= 4;
        return 1;
    }
    return 0;
}
