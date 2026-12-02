/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing  */
/* SIZE 160/192. The compiler shares two error exits that the retail layout keeps apart.
 * python tools/check_func.py --version pal func_L00_004FE7C8 nonmatching/pal/l00_multiplayer_menu/func_L00_004FE7C8.c
 */
#include "common.h"
#include "pal/l00_hash_table.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;

typedef struct {
    u8 f0[0xF8];
    Type2 *fF8;
    Type2 *fFC;
    u8 f100[0x98];
} Type3;

typedef struct {
    u8 f0[8];
    void (*f8)(Type1 *);
} Type4;

struct Type1 {
    u8 f0[8];
    Type4 *f8;
    u8 fC[0x48];
    Type3 *f54;
};

extern void *func_0011A518(void *, s32, s32);
extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);
extern Type2 *func_L00_0051AC40(void);

// Allocates a state block and initializes its two child objects.
s32 func_L00_004FE7C8(Type1 *state)
{
    Type3 *node = func_L00_004FB1D8(sizeof(*node));

    if (node != NULL) {
        func_0011A518(node, 0, sizeof(*node));
        if ((node->fF8 = func_L00_0051AC40()) != NULL) goto second;
    }
    func_L00_004F89C8(0x14, 0x93, 0x21, NULL, 0);
    return 0;
second:
    if ((node->fFC = func_L00_0051AC40()) == NULL) {
        func_L00_004F89C8(0x14, 0x93, 0x21, NULL, 0);
        return 0;
    }
    state->f54 = node;
    state->f8->f8(state);
    return 1;
}
