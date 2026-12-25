/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "pal/menu_encoded_data.h"
#include "names/pal/levels.h"

typedef struct {
    PalMenuEncodedData *first;
    PalMenuEncodedData *second;
} PalMenuEncodedPair;

/* Frees a string object and its data; a null pointer is ignored. */
void ASN1_STRING_free(PalMenuEncodedData *string)
{
    if (string != NULL) {
        if (string->data != NULL) {
            crypto_free(string->data);
        }
        crypto_free(string);
    }
}

/* Frees a record of two strings and the struct; a null pointer is ignored. */
void func_L00_00530710(PalMenuEncodedPair *pair)
{
    if (pair != NULL) {
        ASN1_STRING_free(pair->first);
        ASN1_STRING_free(pair->second);
        crypto_free(pair);
    }
}
