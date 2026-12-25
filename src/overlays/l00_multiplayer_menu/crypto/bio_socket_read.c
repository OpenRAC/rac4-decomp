/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

extern s32 *func_00566230();
extern s64 func_005663E8(s32, s32, s32, s32);
extern void bio_mark_read_retry(u8 *a0);
extern void bio_reset_retry_flags(void *arg0);
extern s32 bio_socket_should_retry(s32 arg0);

/* Reads from the BIO socket into `dst` and sets the read retry flags when the call should be
   retried. Returns the socket result. */
s32 bio_socket_read(u8 *bio, s32 dst, s32 length) {
    s32 received = 0;

    if (dst != 0) {
        *func_00566230() = 0;
        received = func_005663E8(*(s32 *)(bio + 0x1C), dst, length, 0);
        bio_reset_retry_flags(bio);
        if (received <= 0 && bio_socket_should_retry(received) != 0) {
            bio_mark_read_retry(bio);
        }
    }
    return received;
}
