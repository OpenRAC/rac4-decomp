/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 536 / disc 568. Feeds the input and optional salt to the configured digest, then fills the two output buffers from successive digests. Stack layout and loop scheduling differ.
 * Reproduce with tools/check_func.py --version pal func_L00_00541110.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00541110
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00541110.c --diff. */
#include "pal/menu_connection.h"

typedef struct {
    u8 pad00[8];
    s32 firstLength;
    s32 secondLength;
} PalDerivedBufferSizes;

typedef struct {
    u8 digest[0x20];
    s32 digestLength;
    const PalDerivedBufferSizes *sizes;
    const u8 *salt;
    const u8 *input;
    s32 length;
    s32 block;
} PalDerivedBufferState;

extern PalMenuBufferHandle *func_L00_0051AC40(void);
extern void func_L00_0051ACB8(PalMenuBufferHandle *);
extern s32 func_L00_00519990(PalMenuBufferHandle *, void *);
extern void func_L00_00519578(PalMenuBufferHandle *, s32, u32);
extern void func_L00_005195A8(PalMenuBufferHandle *, s32, s32 *);
extern void *func_0011A518(void *, s32, u32);

s32 func_L00_00541110(const PalDerivedBufferSizes *sizes, void *config, const u8 *salt, const u8 *input, s32 length, u32 iterations, u8 *first, u8 *second)
{
    PalDerivedBufferState state;
    PalMenuBufferHandle *handle;
    s32 firstLeft;
    s32 secondLeft;
    u32 i;

    state.sizes = sizes;
    state.salt = salt;
    state.input = input;
    state.length = length;
    state.block = 0;
    state.digestLength = 0;
    firstLeft = sizes->firstLength;
    secondLeft = sizes->secondLength;
    if (input == NULL) {
        return firstLeft;
    }
    handle = func_L00_0051AC40();
    if (handle == NULL) {
        return 0;
    }
    for (;;) {
        if (!func_L00_00519990(handle, config)) {
            func_L00_0051ACB8(handle);
            return 0;
        }
        if (++state.block != 1) {
            func_L00_00519578(handle, (s32)state.digest, state.digestLength);
        }
        func_L00_00519578(handle, (s32)state.input, state.length);
        if (state.salt != NULL) {
            func_L00_00519578(handle, (s32)state.salt, 8);
        }
        func_L00_005195A8(handle, (s32)state.digest, &state.digestLength);
        for (i = 1; i < iterations; ++i) {
            func_L00_00519990(handle, config);
            func_L00_00519578(handle, (s32)state.digest, state.digestLength);
            func_L00_005195A8(handle, (s32)state.digest, &state.digestLength);
        }

        i = 0;
        if (firstLeft != 0) {
            while (i != state.digestLength) {
                if (first != NULL) {
                    *first++ = state.digest[i];
                }
                firstLeft--;
                i++;
                if (firstLeft == 0) {
                    break;
                }
            }
        }
        if (secondLeft != 0) {
            while (i != state.digestLength) {
                if (second != NULL) {
                    *second++ = state.digest[i];
                }
                secondLeft--;
                i++;
                if (secondLeft == 0) {
                    break;
                }
            }
        }
        if (firstLeft == 0 && secondLeft == 0) {
            break;
        }
    }
    func_L00_0051ACB8(handle);
    func_0011A518(state.digest, 0, 0x14);
    return state.sizes->firstLength;
}
