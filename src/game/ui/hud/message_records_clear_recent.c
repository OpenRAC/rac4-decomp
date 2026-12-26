#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct { s32 f0, f4; u32 level_bits; } MessageRecord;
extern MessageRecord message_records[];
/* Clears bit 31 of the level bits in all 0x827 message records. */
void message_records_clear_recent(void) {
    s32 i;
    for (i = 0; i < 0x827; i++) {
        message_records[i].level_bits &= 0x7FFFFFFF;
    }
}
