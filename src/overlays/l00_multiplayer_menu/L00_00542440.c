/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    void *first;
    void *second;
} MenuPair;

extern void func_L00_004FAD28(void *memory);
extern void func_L00_00535898(void *object);
extern void func_L00_00537430(void *object);

/* Frees both members, each with its own release function, then the pair. */
void func_L00_00542440(MenuPair *pair)
{
    if (pair != NULL) {
        func_L00_00535898(pair->first);
        func_L00_00537430(pair->second);
        func_L00_004FAD28(pair);
    }
}
