/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char c[0xA0]; } Out;
typedef struct { s32 f0; s32 f4; } Id;
typedef struct { void *p; s32 len; } Ent;
typedef struct { Ent ent[8]; s32 byte_count; s32 entry_count; } SendQueue;
typedef struct { s32 length; void *data; } Text;
typedef struct { u8 pad0[0x18]; Id f18 __attribute__((packed)); s32 f20; } Session;

extern Session *dme_runtime;
extern s32 dme_build_lan_reply(Out *out, s32 kind, void *ctx);
extern s32 dme_send_address_record(Id id, s32 arg, u32 kind, u32 val, SendQueue *q);
extern s32 dme_write_le16(u8 *arg0, s32 arg1);

#define add(q, data, size)                       \
    if ((q)->entry_count < 8) {                          \
        (q)->ent[(q)->entry_count].p = (data);           \
        (q)->ent[(q)->entry_count].len = (size);         \
        (q)->byte_count += (size);                      \
        (q)->entry_count++;                              \
    }

/* Sends the session description, with an optional text in front of it, as one request; each part follows its kind and length. */
s32 dme_send_lan_reply(Text *text, s32 kind, void *ctx)
{
    Out out;
    SendQueue q;
    u16 size;
    u8 *out_part;
    u8 *at;
    s32 text_head;
    s32 out_head;

    out_head = 0;
    text_head = 0;
    dme_build_lan_reply(&out, kind, ctx);
    q.entry_count = 0;
    q.byte_count = 0;
    if (text->length > 0) {
        u8 *head;

        if (text->length > 0x12C) {
            return 0x1F;
        }
        at = (u8 *)&text_head;
        head = at;
        dme_write_le16(at, 0x8002);
        at += 2;
        dme_write_le16(at, (u16)text->length);
        add(&q, text->data, text->length);
        add(&q, head, 4);
    }
    at = (u8 *)&out_head;
    out_part = at;
    dme_write_le16(at, 0x8001);
    at += 2;
    dme_write_le16(at, sizeof(out));
    add(&q, &out, sizeof(out));
    add(&q, out_part, 4);
    size = q.byte_count + 2;
    add(&q, &size, 2);
    return dme_send_address_record(dme_runtime->f18, dme_runtime->f20, 0, 0x1A, &q);
}
