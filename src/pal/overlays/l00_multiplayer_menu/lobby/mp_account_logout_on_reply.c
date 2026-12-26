#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 b[0x18];
    s32 end;
} Record;

typedef struct {
    u8 f0[0x10];
    s32 error_code;
    s32 first_error;
    u8 pad18[5];
    u8 f1D;
    u8 pad1E[0x16];
    u8 *f34;
} MenuContext;

typedef struct {
    s32 f0;
    u8 pad4[0x29];
    u8 f2D;
    u8 pad2E[0xE6];
    Record last_record;
} Target;

/* Post the record status, clear the selected slots, and copy the record into the menu target. */
void mp_account_logout_on_reply(Record *record) {
    MenuContext *context;
    Target *target;
    s32 code;
    s32 result;

    context = mp_session_pal;
    target = (Target *)context->f34;
    if (context->f1D == 0) {
        code = record->end;
        if (code == -0x3DC) {
            code = 1;
        } else if (code < -0x3DB) {
            if (code == -0x3DF) {
                code = 1;
            } else if (code == -0x3DD) {
                code = 1;
            } else if (code >= 0) {
                goto done;
            } else {
                code = 1;
            }
        } else if (code == -0x3DB) {
            code = 1;
        } else if (code == 0) {
            goto done;
        } else {
            if (code >= 0) {
                goto done;
            }
            code = 1;
        }
        context->error_code = code;
        if (context->first_error == 0) {
            context->first_error = code;
        }
    }
done:
    result = -1;
    target->f0 = result;
    online_session_state_pal.region20.words.f34 = result;
    target->last_record = *record;
    target->f2D = 0;
}
