/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_word_array.h"

typedef struct {
    u8 pad00[0x2C];
    WordArray *f2C;
    u8 pad30[4];
} WordArrayRecord;

/* Set a word through the embedded array handle. */
s32 func_L00_0052E078(WordArrayRecord *record, s32 index, s32 value)
{
    return func_L00_0051B048(&record->f2C, index, value);
}

/* Read a word through the embedded array handle. */
s32 func_L00_0052E098(WordArrayRecord *record, s32 index)
{
    return func_L00_0051B138(&record->f2C, index);
}
