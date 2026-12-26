/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 unknown_00;
    u8 flag_01;
    u8 unknown_02[2];
    s32 state_04;
} CallbackContext;

/* Transfer callback: notes that data was seen, or when it ends sets the state to 3 if any was
   seen and 1 if not. */
s32 mp_mail_inbox_index_listed(s32 unused0, void *data, s32 unused2, CallbackContext *command)
{
    s32 value;

    (void) unused0;
    (void) unused2;

    if (data) {
        value = 1;
        command->flag_01 = value;
    } else if (command->flag_01) {
        value = 3;
        command->state_04 = value;
    } else {
        value = 1;
        command->state_04 = value;
    }
    return value;
}
