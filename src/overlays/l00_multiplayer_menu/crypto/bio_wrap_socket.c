/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

extern s32 func_L00_004F72B0(void);
extern s32 bio_new(s32);
extern void func_L00_00516C28(s32, s32, s32, s32);

/* Allocates a socket BIO, gives it the descriptor `fd` and close policy, and returns it, or 0
   when allocation fails. */
s32 bio_wrap_socket(s32 fd, s32 close_flag) {
    s32 bio = bio_new(func_L00_004F72B0());
    if (bio == 0) {
        return 0;
    }
    func_L00_00516C28(bio, 0x68, close_flag, fd);
    return bio;
}
