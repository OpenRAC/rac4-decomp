#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void libc_memset(void *arg0, int arg1, int arg2);
extern int mp_web_system_context_vtable[100];

typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int entry_table;
    char rows[0x3E8];
    int f3FC;
    unsigned char f400;
} L00Menu;

/* Sets up a multiplayer menu structure: clears its counters and flags, stores the entry-table pointer, and prepares the 1000-entry row array. */
void *mp_web_row_list_construct(L00Menu *arg0) {
    arg0->f0 = 0;
    arg0->f4 = 0;
    arg0->f3FC = 0;
    arg0->f400 = 0;
    arg0->entry_table = (int)(long)&mp_web_system_context_vtable[0];
    libc_memset(arg0->rows, 0, 0x3E8);
    return arg0;
}
