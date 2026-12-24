/* cflags: -fno-opt-stack */
#include "common.h"

/* One block of functions registered to run at exit; blocks form a list. */
typedef struct AtexitBlock {
    struct AtexitBlock *next;
    s32 count;
    void (*funcs[32])(void);
} AtexitBlock;

typedef struct ExitContext {
    u8 pad0[0x3C];
    void (*f3C)(struct ExitContext *);
    u8 pad40[0x148 - 0x40];
    AtexitBlock *f148;
} ExitContext;

extern ExitContext *D_00163E74[];
extern void func_00157728(s32 status) __attribute__((noreturn));

/* Runs the functions registered for exit, last one first, then the clean-up hook, and ends the program. */
void func_0011ED00(s32 status) {
    register AtexitBlock *block;
    register s32 n;

    for (block = D_00163E74[0]->f148; block; block = block->next) {
        for (n = block->count; --n >= 0;) {
            (*block->funcs[n])();
        }
    }
    if (D_00163E74[0]->f3C) {
        (*D_00163E74[0]->f3C)(D_00163E74[0]);
    }
    func_00157728(status);
}
