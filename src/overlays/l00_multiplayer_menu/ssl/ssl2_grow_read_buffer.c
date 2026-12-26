/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C2118 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

typedef struct ReadBuffer {
    u8 pad0[0x10];
    u32 len;
    u8 data[1];
} ReadBuffer;

typedef struct A_004C1F40 {
    u8 pad0[0x6C];
    u32 len6C;
    u8 data70[0x90 - 0x70];
    u32 len90;
    u8 data94[0xA4 - 0x94];
    u32 total;
    u8 dataA8[1];
} A_004C1F40;

typedef struct Ssl2Connection {
    u8 pad0[0x50];
    A_004C1F40 *a;
    u8 pad54[0xB0 - 0x54];
    ReadBuffer *b;
} Ssl2Connection;

typedef struct L_004C1F40 {
    u8 c;
    u32 out[3];
} L_004C1F40;

extern s32 ERR_put_error(s32, s32, s32, s32, s32);

extern char *crypto_malloc(void);

extern int ssl2_grow_read_buffer(void *, int);

typedef struct Inner { int pad[12]; int ready; void *value; } Inner;

typedef struct Outer { char pad[80]; Inner *inner; char pad2[188]; unsigned int size; int other; } Outer;

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_realloc(void *, s32, s32);
typedef struct S1_004C2118 { char pad[48]; char *buf; } S1_004C2118;
typedef struct S_004C2118 { char pad[72]; char *cur; char pad2[4]; S1_004C2118 *inner; char pad3[192]; s32 cap; } S_004C2118;

/* Grows the read buffer to `size` bytes (0x8001 when not positive), keeping the read position.
   Returns 1, or 0 with an error. */
int ssl2_grow_read_buffer(void *ssl, int size)
{
    S_004C2118 *connection = ssl;
    s32 position;
    char *buffer;

    if (size <= 0) {
        size = 0x8001;
    }
    if (connection->cap < size || connection->inner->buf == 0) {
        buffer = connection->inner->buf;
        position = connection->cur - buffer;
        if (buffer != 0) {
            buffer = crypto_realloc(buffer, size, connection->cap);
        } else {
            buffer = ((char *(*)(s32))crypto_malloc)(size);
        }
        if (buffer == 0) goto err;
        connection->inner->buf = buffer;
        connection->cur = buffer + position;
        connection->cap = size;
    }
    return 1;
err:
    ERR_put_error(20, 218, 33, 0, 0);
    return 0;
}
