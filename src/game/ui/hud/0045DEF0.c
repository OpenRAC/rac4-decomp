#include "common.h"
#include "names/resident_data.h"

typedef struct { s32 f0, f4; u32 f8; } E;
extern E message_records[];
/* Clears bit 31 of the level bits in all 0x827 message records. */
void func_0045DEF0(void) {
    s32 i;
    for (i = 0; i < 0x827; i++) {
        message_records[i].f8 &= 0x7FFFFFFF;
    }
}
