/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_005066C0. */
#include "pal/menu_encoded_data.h"
#include "names/pal/levels.h"

typedef struct {
    PalMenuEncodedData *encoded;
} PalMenuEncodedLink;

extern s32 ASN1_STRING_cmp(PalMenuEncodedData *, PalMenuEncodedData *);

/* Sort comparison of two objects by their first string, using the ASN.1 string comparison. */
s32 compare_ptrptr_by_first_string(PalMenuEncodedLink *const *left, PalMenuEncodedLink *const *right)
{
    return ASN1_STRING_cmp((*left)->encoded, (*right)->encoded);
}
