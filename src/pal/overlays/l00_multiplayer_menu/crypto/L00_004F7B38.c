/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct PalMenuSocket PalMenuSocket;
extern u32 libc_strlen(const char *text);
extern s32 bio_socket_write(PalMenuSocket *socket, const void *data, u32 count);

/* Writes a zero-terminated string through the BIO socket and returns the write result. */
s32 func_L00_004F7B38(PalMenuSocket *socket, const char *text)
{
    return bio_socket_write(socket, text, libc_strlen(text));
}
