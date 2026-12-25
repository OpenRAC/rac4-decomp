#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x2FC];
    s32 f2FC;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
};
/* Update the observed field through the documented pointer offsets. */

/* Stores a value at offset 0x2FC of the moby's private data. */
void func_L01_004CF5C0(Type1 *moby, s32 value) {
    moby->fAC->f2FC = value;
}
