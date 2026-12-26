#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x18];
    s32 entry_count;
} MessagePlaybackState;

extern s32 message_table;
extern MessagePlaybackState message_playback_state_l00[];
extern void func_L00_005BCBF0(void *, void *, s32);

/* Copies a relocatable block to *dest, fixes up its entry offsets and advances *dest */
void level_messages_load(s32 *arg0, s32 *arg1) {
    s32 size;
    s32 i;

    message_playback_state_l00[0].entry_count = arg0[0];
    size = arg0[1];
    size += 3;
    size &= ~3;
    message_table = *arg1;
    func_L00_005BCBF0((void *)message_table, arg0 + 2, size);
    for (i = 0; i < message_playback_state_l00[0].entry_count; i++) {
        *(s32 *)(message_table + i * 16) += message_table;
    }
    *arg1 = (*arg1 + size + 0x3F) & 0xFFFFFFC0;
}
