/* cflags: @ee296 -O2 -G0 */
#include "menu_record_memory.h"
#include "names/levels.h"

extern void *dnas_memset(void *, s32, u32);

/* Fills `size` bytes with `byte`; does nothing when `size` is 0. */
void mem_set_checked_mp_menu(void *buffer, s32 byte, u32 size)
{
    if (size != 0) {
        dnas_memset(buffer, byte, size);
    }
}
