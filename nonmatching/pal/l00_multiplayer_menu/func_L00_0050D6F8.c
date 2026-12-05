/* cflags: @ee29-01 -O2 -G0 */
/* PAL SCES_532.85 near miss.
 * SIZE ours 92 / disc 100 in the catalogue. The first 92 retail bytes end at the return delay slot. BYTES
 * 33/92 (13 words differ) on that extent. Transfers eight-byte records and returns -2 for a successful short
 * transfer. The frame and conditional-result schedule differ.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0050D6F8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0050D6F8.c --diff
 */
#include "common.h"

typedef struct Node Node;

typedef s32 (*Transfer)(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);

extern s32 func_L00_00532E10(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00533038(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);

static inline s32 transfer_records(Node *node, void *buffer, u32 position, u32 count, Transfer transfer)
{
    s32 written;
    s32 size = (s32)(count * 8);
    s32 status = transfer(node, (void *)position, &written, size, buffer, size, NULL, 0);

    if (status == 0 && written != size)
        status = -2;
    return status;
}

s32 func_L00_0050D6F8(Node *node, void *buffer, u32 position, u32 count)
{
    return transfer_records(node, buffer, position, count, func_L00_00532E10);
}
