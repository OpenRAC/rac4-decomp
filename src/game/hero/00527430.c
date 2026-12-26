/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Hero Hero;
typedef struct Type2 Type2;
typedef struct Type3 Type3;
struct Type3 {
    char _p0[0x94];
    s32 f94;
};
struct Type2 {
    char _p0[0x50];
    Type3 *f50;
};
struct Hero {
    char _p0[0x2EFC];
    Type2 *view_camera;
};

s32 func_00420988(s32);

/* Returns 1 when the table entry indexed by the value at 0x94 of the record at 0x50 of the
   hero's 0x2EFC object is nonzero. */
s32 func_00527430(Hero *hero) {
    return func_00420988(hero->view_camera->f50->f94) != 0;
}
