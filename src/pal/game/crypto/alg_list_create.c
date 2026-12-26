/* cflags: -O2 -G0 -fno-strict-aliasing @ee296 @eeas */
/* C adapted from OpenRAC/rac3-decomp func_L39_00508758. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 crypto_pool_alloc(void *, s32 **, s32);
extern void mem_set_checked(void *, s32, s32);

typedef struct {
    u8 b[8];
} EightBytes;

typedef struct {
    s32 pad0[3];
    void *pointer_table;
    u8 *unk10;
    EightBytes initial_bytes;
    s32 unk1C;
    s32 unk20;
} Obj;

typedef struct {
    void *vtbl;
    s32 pad4[3];
    Obj *obj;
    s32 unk14;
} Buf;

extern void *lib_malloc(s32);
extern void entry_list_clear(void *);
extern void lib_free(void *);
extern u8 alg_pool_owner_type[];

/* Creates a pool and takes from it a table of count pointers filled with 0xFF, whose last two
   words hold the pool's owner record and null; the table is stored in *table. Returns 0 or 0x206. */
s32 alg_list_create(void **table, s32 count, s32 argument_a, s32 argument_b, EightBytes *initial_bytes) {
    s32 size;
    Obj *pool;
    Buf *owner;
    u8 *p;

    pool = lib_malloc(0x24);
    if (pool == 0) {
        return 0x206;
    }
    mem_set_checked(pool, 0, 0x24);
    entry_list_clear(pool);
    size = count * 4;
    p = lib_malloc(size + 0x20);
    if (p == 0) {
        lib_free(pool);
        return 0x206;
    }
    mem_set_checked(p, 0, size + 0x20);
    owner = (Buf *)p;
    p += 0x18;
    owner->vtbl = alg_pool_owner_type;
    owner->obj = pool;
    owner->unk14 = 0;
    pool->unk20 = argument_b;
    pool->unk1C = argument_a;
    p = p - ((u32)p & 7) + 8;
    pool->unk10 = p;
    if (initial_bytes != 0) {
        pool->initial_bytes = *initial_bytes;
    }
    if (crypto_pool_alloc(pool, (s32 **)table, size) != 0) {
        lib_free(owner->obj);
        lib_free(owner);
        return 0x206;
    }
    mem_set_checked(*table, 0xFF, size);
    pool->pointer_table = *table;
    ((void **)((u8 *)*table + size))[-2] = owner;
    ((void **)((u8 *)*table + size))[-1] = 0;
    return 0;
}
