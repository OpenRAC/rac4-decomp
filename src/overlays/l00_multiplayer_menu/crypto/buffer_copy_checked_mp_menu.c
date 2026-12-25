/* cflags: @ee296 -O2 -G0 */
/* C from the PAL source L00_00531930 (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/levels.h"

typedef struct { s32 data; char pad4[8]; s32 length; } HmacKeyDest;
typedef struct { s32 data; s32 length; } HmacKeySource;
extern void mem_copy_checked_mp_menu(s32, s32, s32);

/* Copies the source bytes into the destination buffer when both lengths are equal and returns 0;
   otherwise returns 6. */
s32 buffer_copy_checked_mp_menu(HmacKeyDest *destination, HmacKeySource *source) {
    if (destination->length != source->length) {
        return 6;
    }
    mem_copy_checked_mp_menu(destination->data, source->data, destination->length);
    return 0;
}
