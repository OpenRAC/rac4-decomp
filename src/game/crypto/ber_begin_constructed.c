/* cflags: @ee296 -O2 -G0 */
#include "menu_token.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct Obj Obj;
typedef struct { s32 (*fn)(Obj *, s8 *, s32); } SinkMethods;
struct Obj { SinkMethods *vt; };
typedef struct { u8 pad[0x1C]; Obj *sink; } Ctx;
extern void typed_entry_list_append(Ctx *, s32, s32, void *, s32);
extern s32 ber_constructed_marker;
/* Opens a constructed element with the given tag: writes an indefinite length header straight to
   the sink when an item inside it is marked 0x4000, otherwise queues it in the item list. */
void ber_begin_constructed(Ctx *ctx, s32 tag, MenuToken *item) {
    u32 entries;
    u32 i;
    s8 header[2];
    ber_skip_element_tokens(&entries, item);
    i = 0;
    if (entries) {
        if (!(item->flags & 0x4000)) {
            MenuToken *p = item;
            do {
                i++;
                p++;
                if (i >= entries) goto no;
            } while (!(p->flags & 0x4000));
        }
        if (i < entries) {
            header[0] = tag;
            header[1] = 0x80;
            ctx->sink->vt->fn(ctx->sink, header, 2);
            return;
        }
    }
no:
    typed_entry_list_append(ctx, tag, 0, &ber_constructed_marker, 0);
}
