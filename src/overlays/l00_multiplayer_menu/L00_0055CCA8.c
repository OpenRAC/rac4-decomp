/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_L00_0055BDA8(void *data, const void *prefix, const void *suffix, u32 blocks);
extern s32 func_L00_0055BD68(const void *data, const void *prefix, void *output, const void *suffix, u32 blocks);

s32 func_L00_0055CCA8(const u8 *descriptor, u32 length, const void *data, void *output)
{
    if (data == output) {
        func_L00_0055BDA8(output, descriptor, descriptor + 0x10, length >> 4);
    } else {
        func_L00_0055BD68(data, descriptor, output, descriptor + 0x10, length >> 4);
    }
    return 0;
}
