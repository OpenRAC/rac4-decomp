/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85 near miss.
 * SIZE ours 92 / disc 100 in the catalogue. The first 92 retail bytes end at the return delay slot. BYTES
 * 33/92 (13 words differ) on that extent. Transfers eight-byte records through the request handler and
 * rejects a successful short transfer. The frame and conditional-result schedule differ.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0055AC70
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0055AC70.c --diff
 */
#include "common.h"

typedef struct Node Node;

typedef s32 (*TransferRange)(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00533038(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);

s32 func_L00_0055AC70(Node *request, const void *input, u32 position, u32 count)
{
    s32 written;
    u32 length = count << 3;
    s32 status = func_L00_00533038(request, (void *)position, &written, length, input, length, NULL, 0);

    if (status == 0 && written != length)
        status = -2;
    return status;
}
