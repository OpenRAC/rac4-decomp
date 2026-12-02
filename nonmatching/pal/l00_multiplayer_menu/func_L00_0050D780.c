/* cflags: -O1 */
/* PAL SCES_532.85 near miss.
 * BYTES 4/72 (2 words differ). Submits the request and releases the handle. The epilogue restores s0 and ra
 * in the opposite order.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0050D780
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0050D780.c --diff
 */
#include "common.h"

typedef struct Node Node;

typedef struct {
    u32 words[4];
} RequestOutput;

typedef s32 (*RequestHandler)(Node *, void *, s32 *, s32, Node *, s32);

extern s32 func_L00_00532EF0(Node *, void *, s32 *, s32, Node *, s32);
extern s32 func_L00_00533118(Node *, void *, s32 *, s32, Node *, s32);
extern void func_003FD538(Node **);

static inline s32 submit_and_release(Node *request, RequestHandler handler)
{
    RequestOutput output;
    s32 completion;
    s32 result = handler(request, &output, &completion, 0, NULL, 0);

    func_003FD538(&request);
    return result;
}

s32 func_L00_0050D780(Node *request)
{
    return submit_and_release(request, func_L00_00532EF0);
}
