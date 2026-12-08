/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. BYTES 1/116 (1 word differs).
 * Historical compiled precursor: BYTES 1/116 (1 word differs).
 *
 * The compiler uses a branch-likely instruction for the null check. The lookup consumes a
 * single ID; the outer function preserves the unused second argument so the destination
 * remains the third argument. Non-null destinations need 64 writable bytes; validation must
 * establish a readable 64-byte source.
 *
 * The archive uses the canonical unsigned byte counts for the copy and fill declarations. The
 * reported verdict belongs to the compiled precursor.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01EB3628__pal nonmatching/pal/net/func_01EB3628.c --diff
 */
#include "common.h"

typedef struct Type1 Type1;
extern Type1 *func_01EA90F0(s32 id);
extern s32 func_01EB2EE0(s32 address);
extern void *func_0011A370(void *dst, const void *src, u32 n);
extern void *func_0011A518(void *dst, s32 fill, u32 n);

/* Copies the entry name or clears the supplied buffer on lookup failure. */
s32 func_01EB3628__pal(s32 id, s32 unused, char *dst)
{
    Type1 *entry = func_01EA90F0(id);

    if (dst != 0) {
        if (entry != 0 && func_01EB2EE0(*(s32 *)((u8 *)entry + 0x2C)) == 0) {
            func_0011A370(dst, (const void *)*(s32 *)((u8 *)entry + 0x2C), 0x40);
            return 0;
        }
        func_0011A518(dst, 0, 0x40);
    }
    return -1;
}
