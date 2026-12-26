/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { unsigned char *data; int len; } IntegerBytes;
extern int ber_encode_unsigned_integer(int, int, int, IntegerBytes *);

/* Encodes a 16-bit value as an unsigned INTEGER. A null pointer encodes nothing. Returns 0 or
   the encoder error. */
int ber_encode_u16(int list, int type, int flag, unsigned short *value)
{
    IntegerBytes b;
    unsigned char bytes[2];
    int result = 0;
    if (value != 0) {
        bytes[1] = *(unsigned char *)value;
        bytes[0] = *value >> 8;
        b.data = bytes;
        b.len = 2;
        result = ber_encode_unsigned_integer(list, type, flag, &b);
    }
    return result;
}
