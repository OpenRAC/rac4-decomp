/* cflags: -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/level_01.h"
#include "names/levels.h"

extern int libc_memset(void *, int, int);

typedef struct {
    u8 kind_1_marks[16];
    u8 kind_2_marks[30];
    u16 query_tag;
} TacticalCell;

extern TacticalCell tactical_cells[];

/* Reset selected fields of a 48-byte entry, except for the 2049 sentinel index. */
int tactical_cell_clear(u16 index, long flag)
{
    TacticalCell *entry;

    if (index == 2049) return 1;
    entry = &tactical_cells[index];
    libc_memset(entry->kind_1_marks, 0, 16);
    entry->query_tag = 65535;
    if (!flag) libc_memset(tactical_cells[index].kind_2_marks, 0, 10);
    return 1;
}
