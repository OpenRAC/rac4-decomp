/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 mp_mail_outbox_step(u8 *);
s32 mp_mail_inbox_step();

/* When the object is active, calls `mp_mail_inbox_step` and steps its command state machine. Always
   returns 1. */
s32 mp_mail_update(u8 *mail) {
    if (*mail != 0) {
        mp_mail_inbox_step();
        mp_mail_outbox_step(mail);
    }
    return 1;
}
