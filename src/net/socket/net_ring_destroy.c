/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 delete_sema(s32);
extern s32 net_ring_free_aligned(void *);
extern s32 net_ring_free(void *);
/* Destroys a handle and its embedded state. */
s32 net_ring_destroy(s32 *p)
{
 s32 *q=p; delete_sema(*q); net_ring_free_aligned((u8*)q+0x44); net_ring_free(&q); return 0;
}
