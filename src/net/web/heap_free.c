/* cflags: @ee296 -Os -G8 -mno-split-addresses -mips3 -mcpu=r4000 */
#include "net_allocator.h"
#include "names/net.h"
/* Forward a release request and return the updated counter. */
s32 heap_free(s32 object, s32 pointer_word)
{
    Rac4Allocator *p = (Rac4Allocator *)object;
    p->f1041c->deallocate(p, (void *)pointer_word);
    return (s32)++p->f10418;
}
