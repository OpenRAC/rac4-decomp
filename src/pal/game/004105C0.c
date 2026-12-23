/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u64 *f8;
} Number;

extern void *func_004033B0(s32);
extern void func_00403308(void *, s32, s32);
extern void func_00403440(void *);

s32 func_004105C0__pal(s32 count, Number *number)
{
    u64 *data;
    s32 result;
    s32 size = count * 8;

    if (number->f0 >= count) {
        return 0;
    }
    if (number->f8 == NULL) {
        number->f0 = count;
        number->f8 = func_004033B0(size);
        if (number->f8 != NULL) {
            return 0;
        }
        number->f0 = 0;
        return 0x100;
    }
    data = func_004033B0(size);
    if (data != NULL) {
        func_00403308(number->f8, 0, number->f0 * 8);
        func_00403440(number->f8);
        number->f0 = count;
        number->f8 = data;
        result = 0;
    } else {
        func_00403308(number->f8, 0, number->f0 * 8);
        func_00403440(number->f8);
        number->f0 = 0;
        number->f8 = NULL;
        result = 0x100;
    }
    number->f4 = 0;
    return result;
}
