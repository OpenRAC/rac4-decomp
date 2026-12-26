#include "common.h"
#include "names/levels.h"

/* Transfer callback that sets the command state to 5. */
void mp_mail_outbox_index_deleted(s32 u0, s32 u1, s32 u2, u8 *command) {
    *(s32 *)(command + 0x1C) = 5;
}
