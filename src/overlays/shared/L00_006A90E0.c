#include "common.h"

typedef struct {
    u8 pad00[0x104];
    u8 f104[10];
} Type1;

extern Type1 *D_0021DFE8;
extern void *D_00343E78[];

/* Return the arg1-th active entry in D_00343E78 whose byte at D_0021DFE8->f104[i] equals arg0. */
void *func_L00_006A90E0(s32 arg0, s32 arg1) {
    s32 i;
    void *v;

    if (D_0021DFE8 == NULL) {
        return NULL;
    }
    v = D_00343E78[0];
    i = 0;
    do {
        if (v != NULL && D_0021DFE8->f104[i] == arg0) {
            if (arg1 == 0) {
                return D_00343E78[i];
            }
            arg1--;
        }
        i++;
        v = D_00343E78[i];
    } while (i < 10);
    return NULL;
}
