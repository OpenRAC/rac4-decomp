#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern void *mp_session;
union Type4Region20 {
    u8 bytes[0x208];
    struct {
        u8 opaque20[8];
        s32 f28;
        u8 opaque2C[8];
        s32 f34;
        u8 opaque38[0xA0];
        s32 fD8;
        u8 fDC;
        u8 opaqueDD[0x20];
        u8 fFD, fFE;
        u8 opaqueFF[0x1D];
        s32 f11C;
        u8 f120;
        u8 opaque121[3];
        s32 f124, f128;
        u8 opaque12c[0xEC];
        u32 f218;
        u8 opaque21c[0xC];
    } words;
};
typedef struct Type4 {
    s32 f0;
    u8 opaque04[8];
    u32 fC;
    s32 f10, f14;
    u8 opaque18[4];
    s32 f1C;
    union Type4Region20 region20;
    s32 f228;
    u8 pad22C[0x258 - 0x22C];
    s32 f258, f25C;
    u8 f260;
    u8 pad261[0x2D5 - 0x261];
    u8 f2D5, f2D6;
    u8 pad2D7[0x6A0 - 0x2D7];
    s32 f6A0[10];
    u8 pad6C8;
    u8 f6C9[16];
    u8 pad6D9[0x120];
    u8 slotState[10];
    u8 slotNames[10][16];
    u8 slotTeams[10];
} Type4;
extern Type4 online_session_state;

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

    context = mp_session;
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
    online_session_state.region20.words.f34 = result;
    target->last_record = *record;
    target->f2D = 0;
}
