/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 13/472 (13 words differ).
 * First differing words at +0x18, +0x20, +0x4C, +0x60.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_01EB6510 nonmatching/pal/net/func_01EB6510.c --diff
 */
#include "common.h"

typedef struct Node {
    u32 size;
    struct Node *next;
} Node;

typedef struct {
    u32 capacity;
    u32 used;
    struct Pool *pool;
    Node *head;
} List;

typedef struct {
    u8 *data;
    s32 length;
} Chunk;

typedef struct {
    Chunk chunks[8];
    u32 total;
    s32 count;
} Chunks;

extern s32 func_01EB6788(void *, u32);
extern void *func_0011A370(u8 *, u8 *, s32);
extern void func_01EB6890(struct Pool *, u32);

s32 func_01EB6510(List *list, Node **handle, Chunks *parts, s32 length) {
    u32 size;
    Node *node;
    u8 *dst;
    s32 i;
    Node *prev, *head;
    Node **old = handle;
    struct Pool *pool;

    if (!list || !list->pool || !list->capacity) return 2;
    if (!*old) return 2;
    if (!parts) return 2;
    if (!parts->total) return 2;
    size = parts->total + (*old)->size + 8;
    if (list->capacity - list->used < size) return 301;
    dst = (u8 *)func_01EB6788(list->pool, size);
    if (!dst) return 301;
    node = (Node *)dst;
    node->size = parts->total + (*old)->size;
    dst += 8;
    func_0011A370(dst, (u8 *)*old + 8, length);
    dst += length;
    for (i = parts->count - 1; i >= 0; i--) {
        if (parts->chunks[i].data && parts->chunks[i].length) {
            func_0011A370(dst, parts->chunks[i].data, parts->chunks[i].length);
            dst += parts->chunks[i].length;
        }
    }
    head = list->head;
    if (head != *old) goto search;
    pool = list->pool;
    node->next = (*old)->next;
    list->head = node;
    goto finish;
replace:
    pool = list->pool;
    node->next = (*old)->next;
    prev->next = node;
finish:
    func_01EB6890(pool, (u32)*old);
    *old = node;
    list->used += parts->total;
    return 0;
search:
    if ((prev = head) != NULL) {
        Node *target;
        do {
        target = *old;
        if (target == prev->next) goto replace;
        prev = prev->next;
        } while (prev);
    }
    return 300;
}
