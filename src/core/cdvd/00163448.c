#include "common.h"

/* when reason is 1 and the word at +4 of D_21D940 is set, runs func_00159570; on zero stores reason at +0x30, otherwise sets bit 8 of the word at +8 */
extern u8 D_21D940[];
s32 func_00159570();

/* Disc drive callback: when a read has finished and a request is pending, flags a retry if the
   drive reports an error, else marks the request complete. */
void func_00163448(s32 reason) {
    u8 *request;

    if (reason == 1) {
        request = D_21D940;
        if (*(s32 *)(request + 4) != 0) {
            if (func_00159570() != 0) {
                *(s32 *)(request + 8) = *(s32 *)(request + 8) | 8;
            } else {
                *(s32 *)(request + 0x30) = reason;
            }
        }
    }
}
