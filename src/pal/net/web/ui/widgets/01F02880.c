/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/pal/net.h"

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
extern u8 D_0019DF60__pal[], D_0019DF68__pal[], D_0019DD88__pal[], D_0019DDC0__pal[];
extern u8 D_0019DD78__pal[], D_0019DDA8__pal[], D_0019DD98__pal[], D_0019DDD8__pal[];
extern u8 D_0019DD18__pal[];
extern u32 D_0016E3A8[];
extern s32 ui_read_float_attribute(void *, const u8 *, f32 *);
extern s32 ui_read_int_attribute(s32, s32, s32 *);
extern s32 func_01EF328C(s32, s32, s32 *);
extern s32 xml_node_attribute(void *, const u8 *);

/* Read row attributes and assign a new id. Both highlights share the same field. */
s32 func_01F02880__pal(RowStyle *style, s32 node)
{
    s32 *highlight;
    u32 id;

    if (!node) {
        assert_fail(D_0019DC20, 0x530);
        return 0;
    }
    highlight = &style->highlight;
    ui_read_float_attribute((void *)node, D_0019DF60__pal, &style->height);
    ui_read_int_attribute(node, (s32)D_0019DF68__pal, &style->fontSize);
    func_01EF328C(node, (s32)D_0019DD88__pal, &style->line);
    func_01EF328C(node, (s32)D_0019DDC0__pal, highlight);
    func_01EF328C(node, (s32)D_0019DD78__pal, &style->text);
    func_01EF328C(node, (s32)D_0019DDA8__pal, &style->highlightText);
    func_01EF328C(node, (s32)D_0019DD98__pal, &style->fill);
    func_01EF328C(node, (s32)D_0019DDD8__pal, highlight);
    style->className = (const char *)xml_node_attribute((void *)node, D_0019DD18__pal);
    id = D_0016E3A8[0]++;
    style->id = id;
    return 1;
}
