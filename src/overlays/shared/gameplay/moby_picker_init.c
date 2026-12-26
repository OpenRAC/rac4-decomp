#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 func_L00_005C8CF0(s16);
extern u8 *moby_array;
extern void *func_L00_005DEBD0(s32, s32, s32);
extern void moby_picker_reset(void *);
extern void moby_set_state_level(void *, s32, s32);

// Invalidate (set to -1) each of the linked object's sixteen slot pairs whose
// type has no complete callback set (id table 0xB). Then run `moby_picker_reset`,
// set +0x30 to 0xFF and move to state 1 (-1).
void moby_picker_init(void *object) {
    u8 *linked = *(u8 **)((u8 *)object + 0xAC);
    u8 *entry = linked;
    u8 *end = linked + 0x80;
    do {
        u8 *description = moby_array + (*(s32 *)entry << 8);
        s32 type = func_L00_005C8CF0(*(s16 *)(description + 0xBC));
        u32 *callback = (u32 *)func_L00_005DEBD0(type, 0xB, 0x10);
        if (callback == 0 || callback[0] == 0 || callback[1] == 0 || callback[2] == 0 || callback[3] == 0) {
            *(s32 *)entry = -1;
            *(s32 *)(entry + 4) = -1;
        }
        entry += 8;
    } while ((s32)entry < (s32)end);
    moby_picker_reset(object);
    *((u8 *)object + 0x30) = 0xFF;
    moby_set_state_level(object, 1, -1);
}
