/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"

typedef struct {
    u8 pad00[8];
    void *data;
} PalMenuEncodedData;

typedef struct {
    PalMenuEncodedData *first;
    PalMenuEncodedData *second;
} PalMenuEncodedPair;

void func_L00_005367F8(PalMenuEncodedData *object)
{
    if (object != NULL) {
        if (object->data != NULL) {
            func_L00_004FB228(object->data);
        }
        func_L00_004FB228(object);
    }
}

void func_L00_00530710(PalMenuEncodedPair *pair)
{
    if (pair != NULL) {
        func_L00_005367F8(pair->first);
        func_L00_005367F8(pair->second);
        func_L00_004FB228(pair);
    }
}
