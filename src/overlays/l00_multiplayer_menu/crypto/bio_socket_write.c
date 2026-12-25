/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004BB648 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


typedef struct S_004BB540 {
    s32 pad0[3];
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 pad18;
    s32 f1C;
} S_004BB540;

extern s32 *func_L00_00566230(void);

extern void bio_reset_retry_flags(void *);

extern s32 bio_socket_should_retry(s32);

typedef struct S_004BB648 {
    s32 pad0[7];
    s32 f1C;
} S_004BB648;

extern s64 func_L00_00566410(s32, void *, s32, s32);
extern void func_L00_004F7210(void *);

/* Sends bytes from `src` through the BIO socket and sets the write retry flags when needed.
   Returns the send result. */
s32 bio_socket_write(void *bio, const char *src, s32 length) {
    S_004BB648 *socket_bio = bio;
    s32 sent;

    *func_L00_00566230() = 0;
    sent = func_L00_00566410(socket_bio->f1C, (void *)src, length, 0);
    bio_reset_retry_flags(socket_bio);
    if (sent <= 0 && bio_socket_should_retry(sent) != 0) {
        func_L00_004F7210(socket_bio);
    }
    return sent;
}
