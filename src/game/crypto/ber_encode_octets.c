/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 f0, f4; } P;
s32 func_0040A780(s32, s32, s32, s32, s32);
/* Encodes the bytes described by value as an item; does nothing when value is null or empty. */
s32 ber_encode_octets(s32 list, s32 tag, s32 descriptor, P *value) {
    if (value == 0 || value->f0 == 0) {
        return 0;
    }
    return func_0040A780(list, tag, descriptor, value->f0, value->f4);
}
