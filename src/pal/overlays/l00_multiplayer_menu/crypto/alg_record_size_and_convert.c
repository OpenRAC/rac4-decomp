/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_005075D0. */
typedef struct MenuBlockConversion MenuBlockConversion;

typedef struct {
    s32 (*size)(s32 *, s32, s32);
    s32 (*convert)(s32, s32, s32, s32, MenuBlockConversion *, s32, s32);
    u8 pad08[0x10];
    s32 (*prepare)(s32 *);
} MenuBlockConversionMethods;

struct MenuBlockConversion {
    u8 pad00[0xC];
    MenuBlockConversionMethods *methods;
};

typedef struct {
    u8 pad00[8];
    s32 size;
    u8 pad0C[4];
    s32 output;
} MenuBlockBuffer;

extern s32 buffer_record_resize_pal(s32 *, s32);
extern s32 crypto_error_to_status_pal(s32);

/* Asks the method table for the output size, resizes the record buffer, runs the optional
   prepare step and converts the input. Returns 0 or an error status. */
s32 alg_record_size_and_convert(MenuBlockBuffer *buffer, s32 input, s32 length, MenuBlockConversion *conversion, s32 first, s32 second)
{
    s32 size;
    s32 error;
    s32 result;

    error = conversion->methods->size(&size, input, buffer->size);
    if (error != 0) {
        return crypto_error_to_status_pal(error);
    }
    result = buffer_record_resize_pal(&buffer->output, size);
    if (result != 0) {
        return result;
    }
    if (conversion->methods->prepare != NULL) {
        error = conversion->methods->prepare(&buffer->output);
        if (error != 0) {
            return crypto_error_to_status_pal(error);
        }
    }
    error = conversion->methods->convert(buffer->output, input, buffer->size, length, conversion, first, second);
    if (error != 0) {
        return crypto_error_to_status_pal(error);
    }
    return error;
}
