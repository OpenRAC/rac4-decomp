#include "common.h"

typedef struct Moby Moby;
typedef struct NodeVars NodeVars;
struct NodeVars {
    char _p0[0x2FC];
    s32 f2FC;
};
struct Moby {
    char _p0[0xAC];
    NodeVars *fAC;
};
/* Update the observed field through the documented pointer offsets. */

/* Stores a value at offset 0x2FC of the moby's private data. */
void func_L01_004CF5C0(Moby *moby, s32 value) {
    moby->fAC->f2FC = value;
}
