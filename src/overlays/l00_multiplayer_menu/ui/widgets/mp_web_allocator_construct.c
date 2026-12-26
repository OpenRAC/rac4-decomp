#include "common.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct WebAllocator WebAllocator;
struct WebAllocator {
    char _p0[0x1041C];
    s32 f1041C;
};

s32 web_allocator_construct();
extern s32 D_004C1FB8_[];
#define D_004C1FB8 (D_004C1FB8_[0])

/* Constructs the base object, installs the method table D_004C1FB8 at +0x1041C and returns it. */
void *mp_web_allocator_construct(WebAllocator *self) {
    web_allocator_construct();
    self->f1041C = &D_004C1FB8;
    return self;
}
