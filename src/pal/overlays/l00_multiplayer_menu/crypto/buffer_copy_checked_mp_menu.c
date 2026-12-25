/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 data; char pad4[8]; s32 length; } HmacKeyDest;
typedef struct { s32 data; s32 length; } HmacKeySource;
extern void func_00403330(s32, s32, s32);

/* Copies the source bytes into the destination buffer when both lengths are equal and returns 0;
   otherwise returns 6. */
s32 func_003FDC50__pal(HmacKeyDest *destination, HmacKeySource *source) {
    if (destination->length != source->length) {
        return 6;
    }
    func_00403330(destination->data, source->data, destination->length);
    return 0;
}
