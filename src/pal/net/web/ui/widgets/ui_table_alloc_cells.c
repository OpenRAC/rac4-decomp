/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_allocator.h"
#include "network_diagnostic.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { u8 bytes[24]; } Cell;
typedef struct {
    u8 pad00[0xB8];
    s32 columns;
    u8 padBC[8];
    s32 rows;
    u8 padC8[4];
    Cell **cells;
} Table;

extern char str_grid_tag_cpp[];
extern void *libc_memset(void *, s32, s32);

/* Allocate a pointer table and clear each row of cells. */
s32 ui_table_alloc_cells(Table *table)
{
    s32 i;

    if (table->cells)
        assert_fail(str_grid_tag_cpp, 0x3A5);
    if (table->rows <= 0)
        return 1;
    {
        table->cells = heap_alloc(web_get_heap(), table->rows * sizeof(*table->cells), 0, 0x3AE, str_grid_tag_cpp);
        if (!table->cells) {
            assert_fail(str_grid_tag_cpp, 0x3B1);
            return 0;
        }
        for (i = 0; i < table->rows; ++i) {
            table->cells[i] = heap_alloc(web_get_heap(), table->columns * sizeof(Cell), 0, 0x3B8, str_grid_tag_cpp);
            if (!table->cells[i]) {
                assert_fail(str_grid_tag_cpp, 0x3BB);
                return 0;
            }
            libc_memset(table->cells[i], 0, table->columns * sizeof(Cell));
        }
    }
    return 1;
}
