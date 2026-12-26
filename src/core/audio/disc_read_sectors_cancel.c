#include "common.h"
#include "names/core.h"

void snd_cd_break();                                  /* extern */

/* Calls `snd_cd_break`. */
void disc_read_sectors_cancel(void) {
    snd_cd_break();
}
