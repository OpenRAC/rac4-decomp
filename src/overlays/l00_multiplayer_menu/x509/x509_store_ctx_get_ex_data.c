/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct WordArray {
    s32 count;
    s32 *values;
} WordArray;

s32 crypto_get_ex_data(WordArray **array, s32 index);

s32 crypto_set_ex_data(WordArray **array, s32 index, s32 value);

typedef struct {
    u8 pad00[0x2C];
    WordArray *ex_data;
    u8 pad30[4];
} X509StoreContext;

/* Read a word through the embedded array handle. */
s32 x509_store_ctx_get_ex_data(X509StoreContext *record, s32 index)
{
    return crypto_get_ex_data(&record->ex_data, index);
}
