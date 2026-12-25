#include "common.h"
#include "names/net.h"

/* Returns the parser's count of newlines read. */
s32 xml_parser_line(void *parser) {
    return *(s32 *)((u8 *)parser + 88);
}
