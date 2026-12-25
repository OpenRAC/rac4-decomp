/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x164];
    s32 (*f164)();
};
struct Type1 {
    char _p0[0x58];
    Type2 *f58;
};

/* Calls the method at offset 0x164 of the object's method table. */
void func_L00_007301F0(Type1 *object) {
    object->f58->f164();
}
