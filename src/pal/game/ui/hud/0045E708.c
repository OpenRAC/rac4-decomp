#include "pal/record_001F1480.h"
#include "names/pal/resident_data.h"

/* Clears bit 31 of the level bits in all 0x828 message records. */
void func_0045E708(void) {
    s32 i;
    for (i = 0; i < 2088; i++) {
        message_records[i].f8 &= 0x7FFFFFFF;
    }
}
