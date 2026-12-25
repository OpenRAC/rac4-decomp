/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_registration.h"
#include "network_diagnostic.h"
#include "network_allocator.h"
#include "core_string.h"
#include "pal/net_text_layout.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 display;
    s32 f4;
    s32 arena;
} Resources;

typedef struct {
    s32 source;
    u8 pad04[0xC];
    s32 selectable;
    u8 pad14[0x10];
    f32 width, height;
    s32 lineColor, fillColor;
    u8 pad34[0x4C];
    Resources *resources;
    u8 pad84[0x14];
    s32 defaultText;
    s32 f9C, style;
    u8 padA4[0xC];
    void *table;
    s8 *text;
    s32 capacity, maxLines;
    u8 padC0[0x14];
    s32 fD4;
    u8 padD8[0x18];
    s32 fF0, fF4, fF8, fFC;
    s32 visibleLines;
    u8 pad104[0xC];
    f32 textWidth;
    s32 f114;
    NetTextLine *lines;
    s32 f11C, f120, blinkCursor, f128;
    s32 textColor, highlightFill, highlightLine, highlightText;
    s32 editable;
    s8 *href;
    s32 fontSize;
    u8 pad148[0x10];
    f32 scrollWidth, scrollHeight;
    s32 f160;
    f32 lineSpacing;
    s32 f168;
    f32 leftPad, topPad;
    s32 f174, f178;
    NetworkRegistry *registry;
    s32 f180, f184, f188, f18C;
} TextArea;

extern void func_01EF382C(void *, s32, s32);
extern void func_01EF9260(void *);
extern s32 func_01EF328C(s32, s32, s32 *);
extern s32 ui_read_int_attribute(s32, s32, s32 *);
extern s32 ui_read_float_attribute(void *, const u8 *, f32 *);
extern void *libc_memset(void *, s32, u32);
extern void func_01EF9D10(void *);
extern s32 xml_node_attribute(void *, const u8 *);
extern void func_01F06988(s8 *);
extern s32 xml_node_has_children(void *);
extern s32 xml_node_first_child(void *);
extern s32 xml_node_value(void *);
extern void func_01EFA2C8(u8 *, u8 *);
extern s32 func_01EF30EC(s32, s32, s32 *);
extern s32 func_01EF339C(s32, void *, void *);
extern s32 func_01EEE12C(void);
extern void func_01EEF814(void *, s32, s32);
extern s32 xml_node_parent(s32 *);
extern void text_area_tag_join_form(NetworkRegistrantCC *, void *, void **);
extern u8 D_00170508[];
extern char D_0019D240[];
extern u8 D_0019D250[];
extern u8 D_0019D260[];
extern u8 D_0019D270[];
extern u8 D_0019D280[];
extern u8 D_0019D298[];
extern u8 D_0019D2B0[];
extern u8 D_0019D2C8[];
extern u8 D_0019D2D8[];
extern u8 D_0019D2E8[];
extern u8 D_0019D2F8[];
extern u8 D_0019D308[];
extern u8 D_0019D318[];
extern u8 D_0019D328[];
extern u8 D_0019D338[];
extern u8 D_0019D348[];
extern u8 D_0019D358[];
extern u8 D_0019D368[];
extern char D_0019D378[];
extern char D_0019D380[];
extern u8 D_0019D388[];
extern u8 D_0019D398[];
extern u8 D_0019D3A0[];
extern u8 D_0019D3B8[];
extern u8 D_0019D3C0[];
extern u8 D_0019D3D8[];
extern u8 D_0019D3E8[];

/* Set up text area dimensions, storage, edit options and registration. */
void func_01EF9350(void *object, s32 source, s32 entries, s32 layout)
{
    TextArea *p = object;
    char *readOnly, *editable, *blink;

    func_01EF382C(p, source, layout);
    p->table = D_00170508;
    if (!source || !entries)
        assert_fail(D_0019D240, 0x5B);
    func_01EF9260(p);
    func_01EF328C(p->source, (s32)D_0019D250, &p->fillColor);
    func_01EF328C(p->source, (s32)D_0019D260, &p->lineColor);
    func_01EF328C(p->source, (s32)D_0019D270, &p->textColor);
    func_01EF328C(p->source, (s32)D_0019D280, &p->highlightFill);
    func_01EF328C(p->source, (s32)D_0019D298, &p->highlightLine);
    func_01EF328C(p->source, (s32)D_0019D2B0, &p->highlightText);
    ui_read_int_attribute(p->source, (s32)D_0019D2C8, &p->fontSize);
    ui_read_float_attribute((void *)p->source, D_0019D2D8, &p->lineSpacing);
    ui_read_float_attribute((void *)p->source, D_0019D2E8, &p->leftPad);
    ui_read_float_attribute((void *)p->source, D_0019D2F8, &p->topPad);
    ui_read_float_attribute((void *)p->source, D_0019D308, &p->scrollWidth);
    p->textWidth = p->width - p->scrollWidth - 10.0f - p->leftPad;
    ui_read_float_attribute((void *)p->source, D_0019D318, &p->scrollHeight);
    ui_read_int_attribute(p->source, (s32)D_0019D328, &p->visibleLines);
    ui_read_int_attribute(p->source, (s32)D_0019D338, &p->capacity);
    ui_read_int_attribute(p->source, (s32)D_0019D348, &p->maxLines);
    ++p->capacity;
    p->text = func_01EF04A4(p->resources->arena, p->capacity, 0, 0x85, D_0019D240);
    if (!p->text)
        assert_fail(D_0019D240, 0x86);
    libc_memset(p->text, 0, p->capacity);
    p->lines = func_01EF04A4(p->resources->arena, (p->maxLines + 1) * sizeof(NetTextLine), 0, 0x8A, D_0019D240);
    if (!p->lines)
        assert_fail(D_0019D240, 0x8B);
    func_01EF9D10(p);
    readOnly = (char *)xml_node_attribute((void *)source, D_0019D358);
    editable = (char *)xml_node_attribute((void *)source, D_0019D368);
    if (readOnly) {
        if (editable)
            assert_fail(D_0019D240, 0x96);
        if (!libc_strcmp(readOnly, D_0019D378)) {
            p->editable = 1;
            p->selectable = 1;
        } else {
            p->editable = 0;
        }
    } else if (editable) {
        if (!libc_strcmp(editable, D_0019D380)) {
            p->editable = 1;
            p->selectable = 1;
        } else {
            p->editable = 0;
        }
    }
    blink = (char *)xml_node_attribute((void *)source, D_0019D388);
    if (blink) {
        if (libc_strcmp(blink, D_0019D380) == 0)
            p->blinkCursor = 1;
        else
            p->blinkCursor = 0;
    }
    p->href = (s8 *)xml_node_attribute((void *)p->source, D_0019D398);
    if (p->href)
        func_01F06988(p->href);
    if (xml_node_has_children((void *)p->source))
        func_01EFA2C8((u8 *)p, (u8 *)xml_node_value((void *)xml_node_first_child((void *)p->source)));
    if (!p->editable) {
        NetTextContext *viewport = object;

        viewport->fF0 = viewport->fF4 = viewport->fD4 = 0;
        func_01EFAA2C(viewport, (s32)viewport->f80->f0);
    }
    if (!p->text)
        assert_fail(D_0019D240, 0xE1);
    func_01F06988(p->text);
    func_01EF30EC(p->source, (s32)D_0019D3A0, &p->defaultText);
    func_01EF339C(p->source, D_0019D3B8, &p->style);
    func_01EEF814((void *)func_01EEE12C(), 13, (s32)p);
    p->scrollHeight = p->height;
    if (!func_01EF30EC(p->source, (s32)D_0019D3C0, &p->f184))
        p->f184 = 0;
    if (!func_01EF30EC(p->source, (s32)D_0019D3D8, &p->f188))
        p->f188 = 0;
    if (!func_01EF30EC(p->source, (s32)D_0019D3E8, &p->f18C))
        p->f18C = 0;
    text_area_tag_join_form((NetworkRegistrantCC *)p, (void *)xml_node_parent((s32 *)p->source), (void **)entries);
}
