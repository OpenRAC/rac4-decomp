/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void dme_free_slot(void *);
extern s32 dme_client_slots[];
/* Initializes a global array of records. */
s32 dme_free_all_slots(void)
{
 s32 i; s32 *p=dme_client_slots; for(i=255;i>=0;i--,p++) dme_free_slot(p); return 0;
}
