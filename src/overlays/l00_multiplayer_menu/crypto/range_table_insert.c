/* cflags: @ee29 -O2 -G0 */
#include "l00_menu_methods.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { u8 b[16]; } Raw;

/* Inserts a 16-byte entry at position `position` of a table of up to 32, shifting later entries up.
   Returns 1 if the table is full, else 0. */
s32 range_table_insert(s32 getter, s32 low, s32 high, s32 flags, s32 position) {
    s32 i;

    if (range_table_count[0] >= 0x20) {
        return 1;
    }
    for (i = range_table_count[0]; position < i; i--) {
        *(Raw *)&range_table[i] = *(Raw *)&range_table[i - 1];
    }
    range_table[i].a = getter;
    range_table[i].b = low;
    range_table[i].c = high;
    range_table[i].d = flags;
    range_table_count[0] += 1;
    return 0;
}
