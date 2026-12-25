/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/net.h"

typedef struct {
    u8 pad00[0xF4];
    s32 fontSize;
    f32 height;
    u8 padFC[4];
    const char *className;
    u32 id;
    s32 text;
    s32 highlightText;
    s32 fill;
    u8 pad114[4];
    s32 line;
    s32 highlight;
} RowStyle;

extern char D_0019DC20[];
extern u8 D_0019DEE0[], D_0019DEE8[], D_0019DD08[], D_0019DD40[];
extern u8 D_0019DCF8[], D_0019DD28[], D_0019DD18[], D_0019DD58[];
extern u8 D_0019DC98[];
extern u32 D_0016E3A8[];
extern s32 ui_read_float_attribute(void *, const u8 *, f32 *);
extern s32 ui_read_int_attribute(s32, s32, s32 *);
extern s32 func_01EF328C(s32, s32, s32 *);
extern s32 xml_node_attribute(void *, const u8 *);

/* Read row attributes and assign a new id. Both highlights share the same field. */
s32 func_01F02880(RowStyle *style, s32 node)
{
    s32 *highlight;
    u32 id;

    if (!node) {
        assert_fail(D_0019DC20, 0x530);
        return 0;
    }
    highlight = &style->highlight;
    ui_read_float_attribute((void *)node, D_0019DEE0, &style->height);
    ui_read_int_attribute(node, (s32)D_0019DEE8, &style->fontSize);
    func_01EF328C(node, (s32)D_0019DD08, &style->line);
    func_01EF328C(node, (s32)D_0019DD40, highlight);
    func_01EF328C(node, (s32)D_0019DCF8, &style->text);
    func_01EF328C(node, (s32)D_0019DD28, &style->highlightText);
    func_01EF328C(node, (s32)D_0019DD18, &style->fill);
    func_01EF328C(node, (s32)D_0019DD58, highlight);
    style->className = (const char *)xml_node_attribute((void *)node, D_0019DC98);
    id = D_0016E3A8[0]++;
    style->id = id;
    return 1;
}
