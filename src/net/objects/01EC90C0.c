/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void *dme_free_slot(void *);
extern u8 D_1B6A50[];

/* Frees the client record table itself. */
void *func_01EC90C0(void)
{
    return dme_free_slot(D_1B6A50);
}
