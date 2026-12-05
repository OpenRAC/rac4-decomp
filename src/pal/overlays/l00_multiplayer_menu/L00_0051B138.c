/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/menu_word_array.h"

s32 func_L00_0051B138(WordArray **array, s32 index)
{
    WordArray *words = *array;

    if (words == NULL)
        goto missing;
    if (index >= words->count)
        goto missing;
    goto found;
missing:
    return 0;
found:
    return words->values[index];
}
