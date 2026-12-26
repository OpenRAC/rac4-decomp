/* cflags: -fno-opt-stack */
/* Algorithm reference: Doug Lea malloc 2.6.4, newlib 8a0efa53e44919bcf5ccb1d3353618a82afdf8bc.
 * A version of malloc/free/realloc written by Doug Lea and released to the public domain.
 * Matching reconstruction, not an unchanged vendor file. */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 f[10];
} MallocInfo;

extern void libc_malloc_lock(s32);
extern void libc_malloc_unlock(s32);
extern void malloc_update_mallinfo(void);
extern MallocInfo malloc_mallinfo;

MallocInfo libc_mallinfo_r(s32 reent_ptr) {
    MallocInfo mi;

    libc_malloc_lock(reent_ptr);
    malloc_update_mallinfo();
    mi = malloc_mallinfo;
    libc_malloc_unlock(reent_ptr);
    return mi;
}
