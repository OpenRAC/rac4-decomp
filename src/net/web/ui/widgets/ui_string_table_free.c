/* cflags: @ee296 -O2 -G0 -falign-loops=1 */
#include "common.h"
#include "names/net.h"

extern void ui_string_pair_free(void *);
/* Initializes each record. */
void ui_string_table_free(u8 *p)
{
 s32 i; for(i=63;i>=0;i--,p+=8) ui_string_pair_free(p);
}
