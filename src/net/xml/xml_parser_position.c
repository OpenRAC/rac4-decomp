#include "common.h"
#include "names/net.h"

/* Returns the parser's count of characters read. */
s32 xml_parser_position(void *parser) {
    return *(s32 *)((u8 *)parser + 84);
}
