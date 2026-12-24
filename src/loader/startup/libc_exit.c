/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/loader.h"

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

extern ExitContext *loader_reent;
extern void loader_kernel_exit(s32 status);

/* Runs the functions registered for exit, last one first, then the clean-up hook, and ends the program. */
void loader_libc_exit(s32 status) {
    AtexitBlock *block;
    s32 n;

    for (block = loader_reent->f148; block; block = block->next) {
        for (n = block->count; --n >= 0;) {
            (*block->funcs[n])();
        }
    }
    if (loader_reent->f3C) {
        (*loader_reent->f3C)(loader_reent);
    }
    loader_kernel_exit(status);
}
