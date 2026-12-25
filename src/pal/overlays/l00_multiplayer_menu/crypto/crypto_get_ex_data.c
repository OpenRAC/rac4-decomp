/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/menu_word_array.h"
#include "names/pal/levels.h"

/* Returns entry index of the extra data list, or 0 if there is no list or the index is past its
   end. */
s32 crypto_get_ex_data(WordArray **list_ptr, s32 index)
{
    WordArray *list = *list_ptr;

    if (list == NULL)
        goto missing;
    if (index >= list->count)
        goto missing;
    goto found;
missing:
    return 0;
found:
    return list->values[index];
}
