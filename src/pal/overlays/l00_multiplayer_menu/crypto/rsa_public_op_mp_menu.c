/* cflags: @ee296 -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_005093A8. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 capacity;
    s32 length;
    u64 *limbs;
} TransformNumber;

typedef struct {
    u32 length;
    u8 pad04[8];
    TransformNumber modulus;
    TransformNumber exponent;
    s32 (*apply)(TransformNumber *, TransformNumber *, TransformNumber *, TransformNumber *, void *);
} TransformKey;

extern void func_L00_0054EBF8(TransformNumber *);
extern void func_L00_0054EC08(TransformNumber *);
extern s32 func_L00_0054D850(TransformNumber *);
extern s32 func_L00_0054D8C8(const u8 *, u32, TransformNumber *);
extern s32 func_L00_0054DA60(TransformNumber *, s32, u32, u32 *, u8 *);
extern s32 func_L00_00548D90(s32);

s32 rsa_public_op_mp_menu(TransformKey *key, u8 *output, u32 *written, u32 capacity, const u8 *input, void *context)
{
    TransformNumber inputNumber;
    TransformNumber result;
    s32 error;

    func_L00_0054EBF8(&result);
    func_L00_0054EBF8(&inputNumber);
    do {
        if ((*written = key->length) > capacity) {
            error = 10;
            break;
        }
        error = func_L00_0054D8C8(input, key->length, &inputNumber);
        if (error != 0) {
            break;
        }
        error = key->apply(&inputNumber, &key->exponent, &key->modulus, &result, context);
        if (error != 0) {
            break;
        }
        error = func_L00_0054DA60(&result, (func_L00_0054D850(&key->modulus) + 7) / 8, capacity, written, output);
    } while (0);
    func_L00_0054EC08(&inputNumber);
    func_L00_0054EC08(&result);
    if (error == 0) {
        return 0;
    }
    return func_L00_00548D90(error);
}
