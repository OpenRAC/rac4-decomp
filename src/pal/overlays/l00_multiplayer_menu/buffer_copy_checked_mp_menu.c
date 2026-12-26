/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

typedef struct { s32 data; char pad4[8]; s32 length; } HmacKeyDest;
typedef struct { s32 f0; s32 f4; } Type2;
extern void mem_copy_checked_mp_menu(s32, s32, s32);

s32 buffer_copy_checked_mp_menu(HmacKeyDest *arg0, Type2 *arg1) {
    if (arg0->length != arg1->f4) {
        return 6;
    }
    mem_copy_checked_mp_menu(arg0->data, arg1->f0, arg0->length);
    return 0;
}
