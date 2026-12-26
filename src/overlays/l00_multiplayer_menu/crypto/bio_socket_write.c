/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004BB648 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


typedef struct Bio {
    s32 pad0[3];
    s32 is_initialized;
    s32 closes_socket;
    s32 flags;
    s32 pad18;
    s32 socket;
} Bio;

extern s32 *net_errno_ptr_forward(void);

extern void bio_reset_retry_flags(void *);

extern s32 bio_socket_should_retry(s32);

typedef struct SocketBio {
    s32 pad0[7];
    s32 socket;
} SocketBio;

extern s64 net_socket_send_call_mp(s32, void *, s32, s32);
extern void bio_set_retry_write(void *);

/* Sends bytes from `src` through the BIO socket and sets the write retry flags when needed.
   Returns the send result. */
s32 bio_socket_write(void *bio, const char *src, s32 length) {
    SocketBio *socket_bio = bio;
    s32 sent;

    *net_errno_ptr_forward() = 0;
    sent = net_socket_send_call_mp(socket_bio->socket, (void *)src, length, 0);
    bio_reset_retry_flags(socket_bio);
    if (sent <= 0 && bio_socket_should_retry(sent) != 0) {
        bio_set_retry_write(socket_bio);
    }
    return sent;
}
