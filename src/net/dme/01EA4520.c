/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void dme_free_slot(void *);
extern s32 D_001AF928[];
/* Initializes a global array of records. */
s32 func_01EA4520(void)
{
 s32 i; s32 *p=D_001AF928; for(i=255;i>=0;i--,p++) dme_free_slot(p); return 0;
}
