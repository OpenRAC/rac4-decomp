/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

extern s32 bio_get_socket_method(void);
extern s32 bio_new(s32);
extern void bio_int_ctrl(s32, s32, s32, s32);

/* Allocates a socket BIO, gives it the descriptor `fd` and close policy, and returns it, or 0
   when allocation fails. */
s32 bio_wrap_socket(s32 fd, s32 close_flag) {
    s32 bio = bio_new(bio_get_socket_method());
    if (bio == 0) {
        return 0;
    }
    bio_int_ctrl(bio, 0x68, close_flag, fd);
    return bio;
}
