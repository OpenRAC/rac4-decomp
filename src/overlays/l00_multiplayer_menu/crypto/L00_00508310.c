/* cflags: @ee29 */
#include "menu_entry_array.h"
#include "names/levels.h"

extern void sk_clear_items(MenuEntryArray *array, MenuEntryRelease release);
extern void sk_free(MenuEntryArray *array);

/* Releases every entry of a pointer stack, then frees the stack. */
void func_L00_00508310(MenuEntryArray *array, MenuEntryRelease release)
{
    sk_clear_items(array, release);
    sk_free(array);
}
