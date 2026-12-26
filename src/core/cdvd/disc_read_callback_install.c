/* cflags: -G0 */
/* C adapted from rac3-decomp func_003A1730 (NTSC-U func_003A15F0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern void snd_cd_set_callback(void (*)());
extern void disc_read_on_drive_event();

/* Installs the disc drive callback used for background reads. */
void disc_read_callback_install(void) {
    snd_cd_set_callback(disc_read_on_drive_event);
}
