/* cflags: @ee296 -O2 -G0 -fno-schedule-insns -fno-schedule-insns2 */
/* PAL SCES_532.85 near miss.
 * SIZE 72/80 in the current catalogue; BYTES 4/72 (2 words differ) on the reachable body. Submits the request and releases the handle. The epilogue restores s0 and ra
 * in the opposite order.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0055C818
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0055C818.c --diff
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

s32 func_L00_0055C818(Node *object)
{
    PalValidationOutput state;
    s32 result;
    state.object = object;
    result = func_L00_00533118(object, state.output, &state.written, 0, NULL, 0);
    func_003FD538(&state.object);
    return result;
}
