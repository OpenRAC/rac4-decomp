/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memcpy(u8 *, u8 *, s32);
extern void *func_01EB6788(void *, u32);
extern void net_pool_free(void *, void *);

typedef struct Type1 {
    u32 f0;
    struct Type1 *f4;
} Type1;

typedef struct {
    u32 f0;
    u32 f4;
    void *f8;
    Type1 *fC;
} Type2;

typedef struct {
    u8 *f0;
    s32 f4;
} Type3;

typedef struct {
    Type3 f0[8];
    u32 f40;
    s32 f44;
} Type4;

/* Rebuilds a buffer node with the scattered chunks appended behind its first keep bytes and puts
   it in the old node's place in the list. */
s32 func_01EB6510(Type2 *queue, Type1 **slot, Type4 *chunks, s32 keep) {
    u32 size;
    Type1 *node;
    u8 *dst;
    Type1 *prev;
    s32 i;

    if (queue == NULL || queue->f8 == NULL || queue->f0 == 0) {
        return 2;
    }
    if (*slot == NULL) {
        return 2;
    }
    if (chunks == NULL) {
        return 2;
    }
    if (chunks->f40 == 0) {
        return 2;
    }
    size = chunks->f40 + (*slot)->f0 + 8;
    if ((queue->f0 - queue->f4) < size) {
        return 0x12D;
    }
    dst = (u8 *)func_01EB6788(queue->f8, size);
    if (dst == NULL) {
        return 0x12D;
    }
    node = (Type1 *)dst;
    node->f0 = chunks->f40 + (*slot)->f0;
    dst += 8;
    libc_memcpy(dst, (u8 *)*slot + 8, keep);
    dst += keep;
    for (i = chunks->f44 - 1; i >= 0; i--) {
        if (chunks->f0[i].f0 != NULL && chunks->f0[i].f4 != 0) {
            libc_memcpy(dst, chunks->f0[i].f0, chunks->f0[i].f4);
            dst += chunks->f0[i].f4;
        }
    }
    if (queue->fC == *slot) {
        node->f4 = (*slot)->f4;
        queue->fC = node;
        net_pool_free(queue->f8, *slot);
        *slot = node;
        queue->f4 += chunks->f40;
        return 0;
    }
    for (prev = queue->fC; prev != NULL; prev = prev->f4) {
        if (*slot == prev->f4) {
            node->f4 = (*slot)->f4;
            prev->f4 = node;
            net_pool_free(queue->f8, *slot);
            *slot = node;
            queue->f4 += chunks->f40;
            return 0;
        }
    }
    return 0x12C;
}
