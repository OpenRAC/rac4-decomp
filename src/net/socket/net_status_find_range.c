/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 lo; s32 hi; s32 f8; s32 fC; } R_10;
extern void kprintf(char *, ...);
extern char D_00194678[];
extern char D_00194680[];
extern char D_00194690[];
/* Searches the table for the first entry whose inclusive range contains key and returns it, or
   logs the key and returns null. */
R_10 *net_status_find_range(s32 key, R_10 *entry) {
    for (; entry->f8 != 0; entry++) {
        if (key >= entry->lo && key <= entry->hi) {
            return entry;
        }
    }
    kprintf(D_00194678, D_00194680);
    kprintf(D_00194690, key);
    return 0;
}
