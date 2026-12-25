/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 func_00126BB0(s32);
extern s32 net_ring_free_aligned(void *);
extern s32 net_ring_free(void *);
/* Destroys a handle and its embedded state. */
s32 func_01E9B290(s32 *p)
{
 s32 *q=p; func_00126BB0(*q); net_ring_free_aligned((u8*)q+0x44); net_ring_free(&q); return 0;
}
