/* cflags: @ee29 @eeas -O2 -G0 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004BBF98. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    s32 word00;
    s32 pad04;
    s64 word08;
    s32 word10;
    s32 pad14[3];
} PalMenuQueryResult;

extern s32 (*ssl_method_unpack_name_entry)(s32, PalMenuQueryResult *, PalMenuQueryResult *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Asks the installed method for the two records of a name entry and copies their type, value and
   flag fields to the outputs that are not null. Returns the method result, or 0 with an SSL
   error when none is installed. */
s32 ssl_unpack_name_entry(s32 request, s32 *firstWord, s32 *firstTail, s64 *firstLong, s32 *secondWord, s32 *secondTail, s64 *secondLong)
{
    PalMenuQueryResult first;
    PalMenuQueryResult second;
    s32 status;

    if (ssl_method_unpack_name_entry == NULL) {
        ERR_put_error(26, 123, 14, 0, 0);
        return 0;
    }
    status = ssl_method_unpack_name_entry(request, &first, &second);
    if (status == 1) {
        if (firstWord != NULL) {
            *firstWord = first.word00;
        }
        if (firstTail != NULL) {
            *firstTail = first.word10;
        }
        if (firstLong != NULL) {
            *firstLong = first.word08;
        }
        if (secondWord != NULL) {
            *secondWord = second.word00;
        }
        if (secondTail != NULL) {
            *secondTail = second.word10;
        }
        if (secondLong != NULL) {
            *secondLong = second.word08;
        }
    }
    return status;
}
