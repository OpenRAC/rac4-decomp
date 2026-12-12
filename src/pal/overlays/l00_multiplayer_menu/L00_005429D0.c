/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_005066C0. */
#include "pal/menu_encoded_data.h"

typedef struct {
    PalMenuEncodedData *encoded;
} PalMenuEncodedLink;

extern s32 func_L00_005463F8(PalMenuEncodedData *, PalMenuEncodedData *);

s32 func_L00_005429D0(PalMenuEncodedLink *const *left, PalMenuEncodedLink *const *right)
{
    return func_L00_005463F8((*left)->encoded, (*right)->encoded);
}
