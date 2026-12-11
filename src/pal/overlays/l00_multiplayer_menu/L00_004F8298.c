/* cflags: @ee29 @eeas -O2 -G0 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004BBF98. */
#include "common.h"

typedef struct {
    s32 word00;
    s32 pad04;
    s64 word08;
    s32 word10;
    s32 pad14[3];
} PalMenuQueryResult;

extern s32 (*D_L00_00466864)(s32, PalMenuQueryResult *, PalMenuQueryResult *);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

s32 func_L00_004F8298(s32 request, s32 *firstWord, s32 *firstTail, s64 *firstLong, s32 *secondWord, s32 *secondTail, s64 *secondLong)
{
    PalMenuQueryResult first;
    PalMenuQueryResult second;
    s32 status;

    if (D_L00_00466864 == NULL) {
        func_L00_004F84C8(26, 123, 14, 0, 0);
        return 0;
    }
    status = D_L00_00466864(request, &first, &second);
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
