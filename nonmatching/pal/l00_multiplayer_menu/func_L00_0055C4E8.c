/* cflags: -O1 -G0 */
/* PAL SCES_532.85 near miss.
 * SIZE 92/100. On the reachable 92-byte body, 32 bytes differ in 12 words. The handler call resolves to PAL L00 00532E10. Call setup and result scheduling remain different; the catalogue includes eight bytes after the return delay slot.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0055C4E8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0055C4E8.c --diff
 */
#include "common.h"
#include "pal/menu_record_validation.h"
#include "pal/menu_transfer.h"

extern s32 func_L00_00532E10(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);

/* Transfer records and reject a successful transfer of a different length. */
s32 func_L00_0055C4E8(Node *object, const void *input, void *output, s32 count)
{
    s32 written;
    s32 size = (s32)((u32)count << 4);
    s32 status = func_L00_00532E10(object, output, &written, size, input, size, NULL, 0);
    if (!status) {
        s32 short_transfer = -2;
        status = (written != size) ? short_transfer : status;
    }
    return status;
}
