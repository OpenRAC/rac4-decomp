/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Response Response;
typedef struct Stream Stream;

typedef struct {
    u8 pad0[0x2C];
    void (*read)(Stream *, char *, s32, s64 *);
    s32 (*poll)(Stream *, char *, s32, s32 *, s32 *);
} StreamOps;

struct Stream {
    u8 pad0[8];
    StreamOps *ops;
};

typedef struct {
    u8 pad0[0x38];
    s32 (*split)(Response *, char *, s32, char **, s32 *, char **, s32 *);
    u8 pad3C[0x10];
    s32 (*decodes)(Response *);
} ResponseOps;

struct Response {
    ResponseOps *ops;
    u8 pad4[0x1C];
    Stream *stream;
    u8 pad24[4];
    s32 used;
    u8 pad2C[0x66C];
    char buffer[0x8000];
    s32 f8698;
    s32 f869C;
    s32 f86A0;
};

extern char D_0019B870[];
extern char D_0019BA08[];
extern void *libc_memcpy(void *, const void *, s32);
extern char *libc_strstr(char *, char *);
extern s32 func_01EEACC8(Response *);
extern void func_01EEAD48(Response *, s32);
extern void func_01EED528(s32);

/* Ask the response where its body and the rest of its buffer lie. */
static inline s32 split(Response *response, char **rest, char **target, s32 *restSize, s32 *targetSize)
{
    return response->ops->split(response, response->buffer, response->used, rest, restSize, target, targetSize);
}

/* Read what the stream has into the response buffer, decode it where needed, and handle the header once it is complete. */
s32 func_01EEAB08(Response *response)
{
    s32 received, more;
    char *rest, *target;
    s32 restSize, targetSize;
    s64 read;

    if (response->stream == 0) {
        assert_fail(D_0019B870, 0x26B);
    }
    received = 0;
    more = 0;
    if (response->stream->ops->poll(response->stream, response->buffer + response->used, 0x8000 - response->used,
                                    &received, &more) == 0) {
        func_01EED528(0x15);
        return 0;
    }
    if (response->used > 0x8000) {
        assert_fail(D_0019B870, 0x27C);
    }
    rest = 0;
    target = 0;
    restSize = 0;
    targetSize = 0;
    if (response->ops->decodes(response) && more != 0) {
        if (split(response, &rest, &target, &restSize, &targetSize) && targetSize > 0) {
            read = 0;
            response->stream->ops->read(response->stream, target, targetSize, &read);
            if ((s32)read < targetSize) {
                assert_fail(D_0019B870, 0x28C);
            }
            libc_memcpy(response->buffer, rest, restSize);
            response->used = 0;
            received = restSize;
        }
    }
    if (received != 0) {
        response->f86A0 = 0;
        response->used += received;
        if (libc_strstr(response->buffer, D_0019BA08) != 0) {
            func_01EEAD48(response, func_01EEACC8(response));
        }
    }
    return more;
}
