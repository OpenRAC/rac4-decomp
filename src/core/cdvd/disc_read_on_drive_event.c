#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* when reason is 1 and the word at +4 of `disc_read_request_short` is set, runs `snd_cd_get_error`; on zero stores reason at +0x30, otherwise sets bit 8 of the word at +8 */
extern u8 disc_read_request_short[];
s32 snd_cd_get_error();

/* Disc drive callback: when a read has finished and a request is pending, flags a retry if the
   drive reports an error, else marks the request complete. */
void disc_read_on_drive_event(s32 reason) {
    u8 *request;

    if (reason == 1) {
        request = disc_read_request_short;
        if (*(s32 *)(request + 4) != 0) {
            if (snd_cd_get_error() != 0) {
                *(s32 *)(request + 8) = *(s32 *)(request + 8) | 8;
            } else {
                *(s32 *)(request + 0x30) = reason;
            }
        }
    }
}
