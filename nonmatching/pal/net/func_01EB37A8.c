/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. BYTES 1/144 (1 word differs).
 * Historical compiled precursor: BYTES 1/144 (1 word differs).
 *
 * The node-null branch remains branch-likely while the destination-null branch already agrees.
 * The node search consumes the list and unsigned key; the neighboring caller supplies a full
 * 64-byte destination.
 *
 * The archive uses the canonical unsigned byte counts for the copy and fill declarations. The
 * reported verdict belongs to the compiled precursor.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01EB37A8__pal nonmatching/pal/net/func_01EB37A8.c --diff
 */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Node Node;
typedef struct { char _p0[8]; Node *f8; } List;
extern Type1 *func_01EA90F0(s32 id);
extern Node *func_01EB3028(List *list, u32 key);
extern s32 func_01EB2EE0(s32 address);
extern void *func_0011A370(void *dst, const void *src, u32 n);
extern void *func_0011A518(void *dst, s32 fill, u32 n);

/* Copies the selected node name or clears the buffer on node lookup failure. */
s32 func_01EB37A8__pal(s32 id, s32 key, u8 *dst)
{
    Type1 *context;
    Node *node;

    context = func_01EA90F0(id);
    if (context == 0)
        return -1;
    if (dst == 0)
        return -1;
    node = func_01EB3028((List *)context, key);
    if (node != 0 && func_01EB2EE0(*(s32 *)((u8 *)node + 0x1C)) == 0)
        goto copy;
    func_0011A518(dst, 0, 0x40);
    return -1;
copy:
    func_0011A370(dst, (const void *)*(s32 *)((u8 *)node + 0x1C), 0x40);
    return 0;
}
