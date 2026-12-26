/* cflags: @ee296 -O2 -G0 */
#include "menu_token.h"
#include "names/game.h"

/* Count the tokens up to and including the end of the first element. */
void ber_skip_element_tokens(u32 *index, const MenuToken *tokens)
{
    s32 depth;
    *index = 0;
    depth = 0;
    for (;;) {
        u32 i = *index;
        u32 flags = tokens[i].flags;
        u32 kind;

        *index = i + 1;
        kind = flags & 0xFFFF75FFu;
        if (flags & 0x20) {
            if (kind - 0x30u < 2 || (flags & 0x1400) == 0x1000) {
                ++depth;
            } else {
                continue;
            }
        } else if (kind == 0x103) {
            --depth;
        }
        if (depth <= 0) {
            break;
        }
    }
}
