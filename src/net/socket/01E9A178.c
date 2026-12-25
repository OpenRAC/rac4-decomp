/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct Blk {
    s32 f0;
    s32 f4;
    char pad8[8];
    char f10[0x100];
} Blk;

extern char *libc_strncpy(char *, char *, s32);
extern void func_00127568(void *, s32);
extern void kprintf(char *fmt, ...);
extern s32 sce_sif_call_rpc();
extern char D_00193FE0[];
extern char D_00194048[];
extern char D_00194098[];
extern char D_001940A8[];
extern char D_001940C8[];
extern Blk D_1AD040[];
extern char D_1AD1C0[];
extern s32 D_1AD1EC[];

/* Validates a 64-byte aligned buffer, records it with a name and a number in the shared block and starts the request. */
s32 func_01E9A178(char *name, s32 mode, s32 buf) {
    Blk *b = D_1AD040;

    if (D_1AD1EC[0] == 0) {
        kprintf(D_00193FE0, D_001940A8);
        kprintf(D_00194048);
        return -1;
    }
    if (buf & 0x3F) {
        kprintf(D_00193FE0, D_001940A8);
        kprintf(D_001940C8, buf, 0x40);
        return -0x16;
    }
    func_00127568((void *)buf, buf + 0x7FF);
    b->f0 = buf;
    b->f4 = mode;
    libc_strncpy(b->f10, name, 0xFF);
    sce_sif_call_rpc(D_1AD1C0, 1, 0, b, 0x180, b, 4, 0, 0);
    kprintf(D_00193FE0, D_001940A8);
    kprintf(D_00194098, b->f0);
    return b->f0;
}
