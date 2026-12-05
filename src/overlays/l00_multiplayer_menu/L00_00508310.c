/* cflags: @ee29 */
#include "menu_entry_array.h"

extern void func_L00_00508280(MenuEntryArray *array, MenuEntryRelease release);
extern void func_L00_00508338(MenuEntryArray *array);

void func_L00_00508310(MenuEntryArray *array, MenuEntryRelease release)
{
    func_L00_00508280(array, release);
    func_L00_00508338(array);
}
