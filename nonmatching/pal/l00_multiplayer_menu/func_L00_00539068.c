/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* BYTES 1/212 executable bytes. At +0x90 the C stores the new method table from v1 and retail stores it from v0. The final catalogue word is fill.
 * Reproduce with tools/check_func.py --version pal func_L00_00539068 on this file. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00539068
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00539068.c --diff. */
#include "common.h"

typedef struct PalMenuHandleObject PalMenuHandleObject;
typedef s32 (*PalMenuHandleAction)(PalMenuHandleObject *, void *, s32, u32, void *);
typedef struct {
    u8 pad00[0x18];
    PalMenuHandleAction action;
} PalMenuHandleOps;
typedef PalMenuHandleOps *(*PalMenuHandleFactory)(void);
struct PalMenuHandleObject {
    PalMenuHandleOps *methods;
};
typedef struct {
    u8 pad00[0xC];
    PalMenuHandleFactory factory;
} PalMenuHandleConfig;
typedef struct BitSet_004FCA98 BitSet_004FCA98;

extern PalMenuHandleConfig *func_L00_00517D08(void);
extern s32 func_L00_00537F68(BitSet_004FCA98 *);
extern PalMenuHandleFactory func_L00_0053A918(s32, s32);

s32 func_L00_00539068(PalMenuHandleObject *handle, void *input, s32 operation, u32 flags, void *arg)
{
    PalMenuHandleFactory fallback = func_L00_00517D08()->factory;
    PalMenuHandleOps *methods = handle->methods;
    if (operation == 1 && methods != NULL && (flags & 1) == 0) {
        PalMenuHandleFactory factory = func_L00_0053A918(func_L00_00537F68(input), 2);
        if (factory != NULL) {
            methods = factory();
        } else {
            methods = fallback();
        }
        handle->methods = methods;
    }
    return methods->action(handle, input, operation, flags, arg);
}
