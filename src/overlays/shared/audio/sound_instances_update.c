#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { s32 f0; void (*update)(void *); u8 pad[0x88]; } SoundCallbackRecord;
typedef struct { u8 pad[0x2B0]; s32 cnt; SoundCallbackRecord *tbl; } Tab;
typedef struct { u8 pad[0x40]; u8 active; u8 pad2[0xF]; } LineSound;

extern void line_sound_update(void *);
extern Tab sound_system_short[];
extern LineSound sound_instances[];
s32 D_0021F5B4 = 0;

/* When D_0021F5B4 is set, runs the callback of every record in the table at `sound_system` and
   updates each active one of the 12 records at `sound_instances` with `line_sound_update`. */
void sound_instances_update(void) {
    s32 i;
    LineSound *slot;
    SoundCallbackRecord *record;

    if (D_0021F5B4 != 0) {
        for (i = 0; i < sound_system_short[0].cnt; i++) {
            record = (SoundCallbackRecord *)(i * 0x90 + (s32)sound_system_short[0].tbl);
            if (record->update != 0) {
                record->update(record);
            }
        }
        slot = sound_instances;
        do {
            if (slot->active != 0) {
                line_sound_update(slot);
            }
            slot++;
        } while ((s32)slot < (s32)&sound_instances[12]);
    }
}
