/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 33/92 (13 words differ). Scales the count by 16 and returns -2 for a successful short validation. The
 * frame and conditional-result schedule differ.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0055C4E8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0055C4E8.c --diff
 */
#include "common.h"

typedef struct Node Node;

typedef struct {
    u8 output[0x10];
    s32 written;
    Node *object;
} PalValidationOutput;

extern s32 func_L00_0055C2D0(const void *, void *, s32, s32 *);
extern s32 func_L00_0055C598(const void *, void *, s32, s32 *);
extern s32 func_L00_00532E10(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00533038(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00532EF0(Node *, void *, s32 *, s32, Node *, s32);
extern s32 func_L00_00533118(Node *, void *, s32 *, s32, Node *, s32);
extern void func_003FD538(Node **);

s32 func_L00_0055C4E8(Node *object, const void *input, void *output, s32 blocks)
{
    s32 length = (s32)((u32)blocks << 4);
    s32 written;
    s32 result = func_L00_00532E10(object, output, &written, length, input, length, NULL, 0);
    if (result == 0 && written != length) {
        result = -2;
    }
    return result;
}
