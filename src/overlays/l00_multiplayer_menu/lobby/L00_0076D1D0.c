#include "common.h"

extern u32 func_L00_0076E5C0(const u8 *node);
extern void func_L00_0076D2A8(u8 *node, u32 kind);

/* Resets a file request and pushes it back on the pool's free list. */
void func_L00_0076D1D0(u8 *pool, u8 *request)
{
    u32 index = func_L00_0076E5C0(request);
    func_L00_0076D2A8(request, index);
    *(u8 **)(request + 0xD4) = *(u8 **)(pool + 8);
    *(u8 **)(pool + 8) = request;
}
