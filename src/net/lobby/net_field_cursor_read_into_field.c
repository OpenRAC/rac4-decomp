/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct FieldRef FieldRef;
typedef struct FieldDefinition {
    u16 id;
    u8 pad2[6];
    s32 check_arg;
    s32 (*fC)(s32, s32);
    u32 size;
    s32 (*serialize)(s32, s32, s32);
    s32 element_count;
} FieldDefinition;
struct FieldRef {
    FieldDefinition *definition;
    s32 value;
};
typedef struct FieldCursor {
    s32 stream;
    u8 pad4[8];
    u32 pending_mask;
} FieldCursor;

extern s32 net_field_cursor_next_id(void);
extern void (*D_00199030[])(FieldRef *);

/* Runs the request's per-block callbacks over each block; on success clears the object's bit for the request's id, else returns -0x15. */
s32 net_field_cursor_read_into_field(FieldCursor *arg0, FieldRef *arg1) {
    FieldRef loc;
    s32 id;
    s32 cnt;
    s32 w;
    s32 i;
    u32 step;
    s32 ok;

    if (arg0 == NULL) {
        return -0x15;
    }
    id = net_field_cursor_next_id();
    if (id == 0xFFFF) {
        return -0xC;
    }
    if (arg1->definition->id != id) {
        return -0xC;
    }
    cnt = arg1->definition->element_count;
    w = arg0->stream;
    step = arg1->definition->size;
    if (cnt >= 2) {
        step = step / cnt;
    }
    loc = *arg1;
    i = 0;
    if (cnt > 0) {
        do {
            if (arg1->definition->serialize(2, w, loc.value) == 0) {
                ok = 0;
                goto chk;
            }
            if (arg1->definition->fC(arg1->value, arg1->definition->check_arg) == 0) {
                D_00199030[0](arg1);
                ok = 0;
                goto chk;
            }
            i++;
            loc.value += step;
        } while (i < cnt);
    }
    ok = 1;
chk:
    if (ok == 0) {
        return -0x15;
    }
    arg0->pending_mask &= ~(1 << arg1->definition->id);
    return 0;
}
