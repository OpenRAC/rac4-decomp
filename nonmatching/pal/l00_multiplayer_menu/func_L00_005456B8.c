/* cflags: @ee29 -O2 -G0 */
/* SIZE ours 316 / disc 332. Unpacks the input, invokes the transform callback, serializes the result and releases both temporaries. The compiler schedules the return and save area differently. The catalogue includes the start of a separate routine.
 * Reproduce with tools/check_func.py --version pal func_L00_005456B8.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_005456B8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_005456B8.c --diff. */
/* The current stock PAL catalogue comparison reports SIZE ours 316 / disc 396. */
#include "common.h"

typedef struct {
    s32 count;
    s32 capacity;
    void *words;
} PalNativeMagnitude;

typedef struct {
    u32 length;
    u8 pad04[8];
    PalNativeMagnitude operand;
    PalNativeMagnitude parameters;
    s32 (*combine)(PalNativeMagnitude *, PalNativeMagnitude *, PalNativeMagnitude *, PalNativeMagnitude *, s32);
} PalNativeTransform;

extern void func_00410468(s32 *);
extern void func_00410478(PalNativeMagnitude *);
extern s32 func_0040F0C0(PalNativeMagnitude *);
extern s32 func_0040F138(const u8 *, u32, PalNativeMagnitude *);
extern s32 func_0040F2D0(PalNativeMagnitude *, s32, u32, u32 *, u8 *);
extern s32 func_0040A600(s32);

s32 func_L00_005456B8(PalNativeTransform *transform, u8 *output, u32 *written, u32 capacity, const u8 *input, s32 flags)
{
    PalNativeMagnitude incoming;
    PalNativeMagnitude result;
    s32 error;

    func_00410468(&result.count);
    func_00410468(&incoming.count);
    *written = transform->length;
    if (capacity < transform->length) {
        error = 10;
    } else {
        error = func_0040F138(input, transform->length, &incoming);
        if (error == 0) {
            error = transform->combine(&incoming, &transform->parameters, &transform->operand, &result, flags);
            if (error == 0) {
                s32 bits = func_0040F0C0(&transform->operand);
                error = func_0040F2D0(&result, (bits + 7) / 8, capacity, written, output);
            }
        }
    }
    func_00410478(&incoming);
    func_00410478(&result);
    if (error != 0) {
        return func_0040A600(error);
    }
    return 0;
}
