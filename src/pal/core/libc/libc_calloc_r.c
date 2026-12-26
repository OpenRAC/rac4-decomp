/* cflags: -fno-opt-stack */
/* C adapted from OpenRAC/rac3-decomp func_001170B8. */
#include "common.h"
#include "names/pal/core.h"

typedef struct Chunk {
    u32 prev_size;
    u32 size;
    struct Chunk *fd;
    struct Chunk *bk;
} Chunk;

/* Allocates n * elem_size bytes and zeroes the block, clearing small blocks inline. Returns 0 if
   allocation fails. */
void *libc_calloc_r(void *reent, u32 n, u32 elem_size)
{
    extern void *libc_malloc_r();
    extern void *libc_memset();
    Chunk *p;
    u32 csz;
    u32 sz = n * elem_size;
    void *mem;

    mem = libc_malloc_r(reent, sz);

    if (mem == 0) {
        return 0;
    } else {
        p = (Chunk *)((char *)mem - 8);
        csz = p->size & ~3;
        do {
            u32 mzsz = csz - 4;
            if (mzsz <= 9 * sizeof(mzsz)) {
                u32 *mz = (u32 *)mem;
                if (mzsz >= 5 * sizeof(mzsz)) {
                    *mz++ = 0;
                    *mz++ = 0;
                    if (mzsz >= 7 * sizeof(mzsz)) {
                        *mz++ = 0;
                        *mz++ = 0;
                        if (mzsz >= 9 * sizeof(mzsz)) {
                            *mz++ = 0;
                            *mz++ = 0;
                        }
                    }
                }
                *mz++ = 0;
                *mz++ = 0;
                *mz = 0;
            } else {
                libc_memset(mem, 0, mzsz);
            }
        } while (0);
        return mem;
    }
}
