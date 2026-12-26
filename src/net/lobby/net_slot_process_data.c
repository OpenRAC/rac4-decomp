/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { void *w[5]; } Rec14;
typedef struct {
    void (*handler)(u8, s32, s32, s32, s32, s32, s32, s32);
    s32 f4;
    s32 f8;
    s32 required_mask;
    s32 event_mask;
} NetKindHandler;
extern s32 net_slot_kind_get_handler_index(u32 arg0);
extern s32 net_slot_wants_event(u8 a0, s32 a1);
extern s32 net_slot_kind_handler_wants_event(u8 a0, s32 a1);
extern s32 (*const net_field_cursor_ops[])();
extern s32 net_record_ops[];
extern NetKindHandler net_slot_kind_handlers_short[];

/* Runs the request in stream through the `net_field_cursor_ops` table for each of header's rounds, calling the handlers with the record restored. */
s32 net_slot_process_data(void *header, Rec14 *stream, void *slot, s32 arg3)
{
    Rec14 rec0;
    Rec14 rec1;
    s32 sp40;
    s32 sp44;
    s32 sp48;
    u32 sp4C;
    u32 record_index;
    s32 idx;
    s32 v;
    u8 *buf;
    s32 *temp_s5;
    NetKindHandler *e;
    u8 temp_s0;

    buf = __builtin_alloca(net_field_cursor_ops[12]());
    sp44 = arg3;
    if (header == 0)
        return -0x15;
    if (*(s32 *)stream == 0)
        return -0x15;
    {
        sp48 = *(u8 *)((u8 *)header + 0x15);
        v = net_field_cursor_ops[0](buf, stream, ((s32 (*)(s32))net_record_ops[13])(*(s32 *)((u8 *)slot + 0x20)), *(s32 *)((u8 *)header + 4));
        if (v != 0)
            return v;
        if (sp48 == 0) {
            temp_s0 = *(u8 *)((u8 *)header + 0x14);
            if (net_slot_wants_event(temp_s0, *(s32 *)((u8 *)slot + 0x24) & 0xF) == 0)
                goto zero;
            ((s32 (*)(u8, s32, s32, s32, s32, s32, s32, s32))(*(void **)((u8 *)slot + 0x18)))(
                temp_s0, *(s32 *)header, *(s32 *)((u8 *)stream + 0x34), 0, 0, 0, 0, *(s32 *)((u8 *)slot + 0x1C));
            goto zero;
        }
        record_index = 0;
        sp4C = sp48 & 0xFFFF;
        if (sp4C == 0)
            goto zero;
        for (;;) {
            net_field_cursor_ops[9](buf);
            rec0 = *stream;
            if (net_field_cursor_ops[2](buf) != 0)
                return -0x15;
            if (((s32 (*)(s32))net_record_ops[13])(*(s32 *)((u8 *)slot + 0x20)) == *(s32 *)((u8 *)slot + 0x20))
                return -0x15;
            v = net_field_cursor_ops[5](buf, &sp40, 4);
            if (v != 0)
                return v;
            net_field_cursor_ops[9](buf);
            *stream = rec0;
            net_field_cursor_ops[10](buf);
            rec1 = *stream;
            net_field_cursor_ops[9](buf);
            *stream = rec0;
            temp_s0 = *(u8 *)((u8 *)header + 0x14);
            if (net_slot_wants_event(temp_s0, *(s32 *)((u8 *)slot + 0x24) & 0xF) != 0) {
                ((s32 (*)(u8, s32, s32, s32, s32, s32, s32, s32))(*(void **)((u8 *)slot + 0x18)))(
                    temp_s0, *(s32 *)header, *(s32 *)((u8 *)stream + 0x34), 0,
                    (sp48 - record_index - 1) & 0xFFFF, sp40, (s32)buf, *(s32 *)((u8 *)slot + 0x1C));
            }
            idx = net_slot_kind_get_handler_index(*(u32 *)slot);
            temp_s5 = (s32 *)(idx * 4 + sp44);
            if (*temp_s5 == 0) {
                e = &net_slot_kind_handlers_short[idx];
                if (e != 0 && e->handler != 0) {
                    if ((e->required_mask & *(s32 *)((u8 *)header + 4)) == e->required_mask) {
                        if (net_slot_kind_handler_wants_event(*(u8 *)((u8 *)header + 0x14), e->event_mask) != 0) {
                            net_field_cursor_ops[9](buf);
                            *stream = rec0;
                            e->handler(*(u8 *)((u8 *)header + 0x14), *(s32 *)header, *(s32 *)((u8 *)stream + 0x34), 0,
                                  (sp48 - record_index - 1) & 0xFFFF, sp40, (s32)buf, *(s32 *)((u8 *)slot + 0x1C));
                            *temp_s5 = 1;
                        }
                    }
                }
            }
            *stream = rec1;
            record_index = (record_index + 1) & 0xFFFF;
            if (record_index >= sp4C)
                break;
        }
zero:
        return 0;
    }
}
