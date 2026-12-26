#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L01_004AB070 (src/levels/shared/L01_004AB040.c, GPL-3.0), the same code in both games. */

typedef struct { s32 id; s32 val; } SoundIdValue;
extern SoundIdValue sound_instance_bind_handlers[];
typedef struct { s16 id; s16 idx; s32 val; } SoundIdBinding;
/* Looks up the id of `entry` in the -1 terminated table `sound_instance_bind_handlers` and copies the index and
   value of the match into it. */
void sound_instance_bind_update(SoundIdBinding *entry) {
    s32 i;
    for (i = 0; sound_instance_bind_handlers[i].id != -1 && sound_instance_bind_handlers[i].id != entry->id; i++) {
    }
    entry->idx = i;
    entry->val = sound_instance_bind_handlers[i].val;
}
