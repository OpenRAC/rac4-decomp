/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern void *lib_malloc(s32);
extern void func_00403308(void *, s32, s32);

/* Allocates a zeroed 12 byte item list and stores it in out. Returns 0 or 0x258. */
s32 item_list_create(void **out)
{
    void *list = lib_malloc(0xC);

    *out = list;
    if (list == NULL) {
        return 0x258;
    }
    func_00403308(list, 0, 0xC);
    return 0;
}
