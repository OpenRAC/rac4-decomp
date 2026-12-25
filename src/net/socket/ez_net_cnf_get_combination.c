/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char _p[200]; } E_c8;
typedef struct { s32 n; char _p4[0x2C]; E_c8 items[1]; } L_c8;
extern void kprintf(char *, ...);
extern char D_00193FE0[];
extern char D_001940F0[];
extern char D_00194108[];
extern char D_00194118[];
/* Returns the entry at the one-based index in the combination list, or null with a log message
   when the list is empty or the index is out of range. */
E_c8 *ez_net_cnf_get_combination(L_c8 *list, s32 index) {
    if (list == 0 || list->n == 0) {
        kprintf(D_00193FE0, D_001940F0);
        kprintf(D_00194108);
        return 0;
    }
    if (index <= 0 || list->n < index) {
        kprintf(D_00193FE0, D_001940F0);
        kprintf(D_00194118, index);
        return 0;
    }
    return &list->items[index - 1];
}
