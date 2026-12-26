/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* One block of functions registered to run at exit; blocks form a list. */
typedef struct AtexitBlock {
    struct AtexitBlock *next;
    s32 count;
    void (*funcs[32])(void);
} AtexitBlock;

typedef struct ExitContext {
    u8 pad0[0x3C];
    void (*cleanup_hook)(struct ExitContext *);
    u8 pad40[0x148 - 0x40];
    AtexitBlock *atexit_blocks;
} ExitContext;

extern ExitContext *libc_impure_ptr[];
extern void libc_glue_exit(s32 status) __attribute__((noreturn));

/* Runs the functions registered for exit, last one first, then the clean-up hook, and ends the program. */
void libc_exit(s32 status) {
    register AtexitBlock *block;
    register s32 n;

    for (block = libc_impure_ptr[0]->atexit_blocks; block; block = block->next) {
        for (n = block->count; --n >= 0;) {
            (*block->funcs[n])();
        }
    }
    if (libc_impure_ptr[0]->cleanup_hook) {
        (*libc_impure_ptr[0]->cleanup_hook)(libc_impure_ptr[0]);
    }
    libc_glue_exit(status);
}
