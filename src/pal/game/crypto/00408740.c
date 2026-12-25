/* cflags: -O2 -G0 -fno-strict-aliasing @ee296 @eeas */
/* C adapted from OpenRAC/rac3-decomp func_L39_00508758. */
#include "common.h"
#include "names/pal/game.h"

extern s32 crypto_pool_alloc(void *, s32 **, s32);
extern void func_00403308(void *, s32, s32);

typedef struct {
    u8 b[8];
} S8;

typedef struct {
    s32 pad0[3];
    void *unkC;
    u8 *unk10;
    S8 unk14;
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
extern void func_003FE7D0(void *);
extern void lib_free(void *);
extern u8 D_003CD188[];

/* Creates a pool and takes from it a table of count pointers filled with 0xFF, whose last two
   words hold the pool's owner record and null; the table is stored in *table. Returns 0 or 0x206. */
s32 func_00408740__pal(void **table, s32 count, s32 argument_a, s32 argument_b, S8 *initial_bytes) {
    s32 size;
    Obj *pool;
    Buf *owner;
    u8 *p;

    pool = lib_malloc(0x24);
    if (pool == 0) {
        return 0x206;
    }
    func_00403308(pool, 0, 0x24);
    func_003FE7D0(pool);
    size = count * 4;
    p = lib_malloc(size + 0x20);
    if (p == 0) {
        lib_free(pool);
        return 0x206;
    }
    func_00403308(p, 0, size + 0x20);
    owner = (Buf *)p;
    p += 0x18;
    owner->vtbl = D_003CD188;
    owner->obj = pool;
    owner->unk14 = 0;
    pool->unk20 = argument_b;
    pool->unk1C = argument_a;
    p = p - ((u32)p & 7) + 8;
    pool->unk10 = p;
    if (initial_bytes != 0) {
        pool->unk14 = *initial_bytes;
    }
    if (crypto_pool_alloc(pool, (s32 **)table, size) != 0) {
        lib_free(owner->obj);
        lib_free(owner);
        return 0x206;
    }
    func_00403308(*table, 0xFF, size);
    pool->unkC = *table;
    ((void **)((u8 *)*table + size))[-2] = owner;
    ((void **)((u8 *)*table + size))[-1] = 0;
    return 0;
}
