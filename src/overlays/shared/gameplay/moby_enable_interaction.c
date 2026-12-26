/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    s32 f0;
    s32 handle;
    s16 mode;
    u8 is_active;
    u8 pad;
    s32 cuboid_index;
} InteractionRecord;

typedef struct {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[0xBC - 0x20];
    s16 class_id;
} Moby;

typedef struct {
    u8 pad0[0x30];
    u128 position;
    u8 pad40[0x40];
} Cuboid;

typedef s32 (*ActionCallback)(Moby *, u128);

extern InteractionRecord *func_005A3780(void);
extern ActionCallback *func_L00_005DEBD0(s32, s32, s32);
extern s32 multiplayer_match_mode[];
extern s32 coop_campaign_active[];
extern Cuboid *level_cuboids[];
/* Sets the active flag of the object's record and returns whether it was already set. Under some
   game settings, a mode 2 record with no handle yet also gets one from a class 0x272F hook. */
s32 moby_enable_interaction(Moby *moby) {
    InteractionRecord *record;
    ActionCallback *hook;
    s32 was_active;
    s32 result;
    u128 position;

    record = func_005A3780();
    result = 0;
    if (record != NULL) {
        was_active = record->is_active != 0;
        record->is_active = 1;
        if (multiplayer_match_mode[0] == 0 && coop_campaign_active[0] == 1 && record->mode == 2 && record->handle == 0) {
            hook = func_L00_005DEBD0(0x272F, 0, 4);
            if (hook != NULL) {
                if (moby->class_id == 0x26EB) {
                    position = moby->position;
                } else {
                    position = level_cuboids[0][record->cuboid_index].position;
                }
                record->handle = (*hook)(moby, position);
            }
        }
        result = was_active;
    }
    return result;
}
