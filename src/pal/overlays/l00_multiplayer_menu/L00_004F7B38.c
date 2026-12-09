/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct PalMenuSocket PalMenuSocket;
extern u32 func_0011AB04(const char *text);
extern s32 func_L00_004F7948(PalMenuSocket *socket, const void *data, u32 count);

s32 func_L00_004F7B38(PalMenuSocket *socket, const char *text)
{
    return func_L00_004F7948(socket, text, func_0011AB04(text));
}
