#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct { char data[48]; } Payload;
typedef struct { char pad[0x121]; u8 f121; char pad2[2]; Payload payload; } Target;
typedef struct { char pad[0x1d]; u8 f1d; char pad2[0x46]; Target *f64; } Context;
extern Context *mp_session;
/* Update the selected payload when the context is enabled. */
void mp_session_lookup_reply(Payload *arg0) {
    Context *ctx = mp_session;
    Target *target = ctx->f64;
    if (!ctx->f1d) {
        target->f121 = 0;
        target->payload = *arg0;
    }
}
