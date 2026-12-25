#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct { s32 w[7]; } Type2;
extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern s32 mp_clan_publish_metadata();
extern Type2 *func_L00_0076C410(void *, s32, u8 *);
extern char D_002217F0[];

/* Sets the clan tag (an empty tag clears it): asks the server first, copies the reply entry out
   if requested, and on success stores the tag in the clan object and publishes it. Returns 0
   when the request failed. */
s32 func_L00_0076BE90(s32 *clan, u8 *tag, Type2 *reply_out) {
    s32 clearing = 0;
    Type2 *reply;

    if (tag == 0 || libc_strlen(tag) == 0) {
        clearing = 1;
    }
    reply = func_L00_0076C410(clan, *clan, tag);
    if (reply_out != 0) {
        *reply_out = *reply;
    }
    if ((reply != 0 && reply->w[6] == 0) || clearing) {
        if (clearing) {
            libc_strncpy((char *)clan + 0x2C, D_002217F0, 4);
        } else {
            libc_strncpy((char *)clan + 0x2C, (char *)tag, 4);
        }
        return mp_clan_publish_metadata(clan, (char *)clan + 0x24);
    }
    return 0;
}
