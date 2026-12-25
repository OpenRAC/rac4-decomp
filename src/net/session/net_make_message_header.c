#include "common.h"
#include "names/net.h"

/* Packs a message header: the type in the top 5 bits and the length in the low 11. */
s32 net_make_message_header(s32 type, s32 length) {
    return (length & 0x7FF) | ((type & 0x1F) << 0xB);
}
