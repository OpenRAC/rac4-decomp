/* cflags: -G0 */
/* C adapted from rac3-decomp func_003A1730 (NTSC-U func_003A15F0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern void func_001595B8(void (*)());
extern void func_00163448();

/* Installs the disc drive callback used for background reads. */
void disc_read_callback_install(void) {
    func_001595B8(func_00163448);
}
