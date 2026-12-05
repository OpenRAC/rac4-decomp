/* PAL SCES_532.85 near miss.
 * BYTES 65/236. The pool link loop enters with different setup and delay-slot scheduling.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_007823E0 nonmatching/pal/l00_multiplayer_menu/func_L00_007823E0.c --diff
 */
typedef struct {
    s32 f0;
    s32 f4;
    u32 f8;
    u32 fC;
    u8 *f10;
    s32 f14;
    s32 f18;
    u8 *f1C;
} Pool;

extern u32 func_L00_007823C0(u32, u32);

/* Align a pool header and link as many elements as the byte budget holds. */
Pool *func_L00_007823E0(Pool *pool, u32 bytes, u32 elem, u32 align) {
    u32 aligned;
    u32 stride;
    u8 *cursor;
    u32 remain;
    u8 *prev;

    pool->f4 = (s32)elem;
    aligned = func_L00_007823C0(elem, 4);
    pool->fC = aligned;
    stride = func_L00_007823C0(aligned + 4, align);
    pool->f18 = 0;
    pool->f8 = stride;
    cursor = (u8 *)func_L00_007823C0((u32)pool + 0x20, align);
    remain = bytes - ((u32)cursor - (u32)pool);
    pool->f10 = cursor;
    prev = 0;
    if (remain >= pool->f8) {
        do {
            *(u8 **)(cursor + pool->fC) = cursor + pool->f8;
            prev = cursor;
            cursor += pool->f8;
            remain -= pool->f8;
            pool->f18 += 1;
        } while (remain >= pool->f8);
    }
    pool->f14 = pool->f18;
    if (prev != 0) {
        *(u8 **)(prev + pool->fC) = 0;
    }
    pool->f1C = pool->f10;
    return pool;
}
