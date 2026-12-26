/* cflags: @ee296 -O1 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct WebAllocatorOwner WebAllocatorOwner;
typedef struct WebAllocatorMethods WebAllocatorMethods;
struct WebAllocatorOwner { u8 f0[0x1041c]; WebAllocatorMethods *allocator_methods; };
struct WebAllocatorMethods {
    u8 f0[0xc];
    void *(*alloc)(WebAllocatorOwner *, u32, u32, s32, const char *);
    void (*release)(WebAllocatorOwner *, void *);
};
/* Forward a release request through the object table. */
void web_allocator_release(WebAllocatorOwner *p, void *pointer)
{
    p->allocator_methods->release(p, pointer);
}
