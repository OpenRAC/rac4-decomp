#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x8];
    s32 f8;
};

/* Clears bit 0 of the word at offset 8. */
void func_004393D0(Type1 *object) {
    object->f8 = (s32) (object->f8 & ~1);
}
