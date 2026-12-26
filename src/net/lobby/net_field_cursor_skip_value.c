/* cflags: @ee296 -O2 -G0 -mcheck-zero-division */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct FieldRef FieldRef;
typedef struct FieldDefinition {
    u16 f0;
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
} FieldCursor;
typedef struct FieldOps {
    s32 f0;
    s32 f4;
    s32 (*get_value_size)(FieldRef *);
    s32 fC[3];
    void (*release_value)(FieldRef *);
} FieldOps;

extern const FieldOps net_field_value_ops;

/* Calls the two callbacks for each block; gives up at the first that fails. */
static __inline__ s32 run(FieldRef *p, s32 w) {
    FieldRef loc;
    s32 cnt;
    s32 i;
    u32 step;

    cnt = p->definition->element_count;
    step = p->definition->size;
    if (cnt >= 2) {
        step = step / cnt;
    }
    loc = *p;
    for (i = 0; i < cnt; i++) {
        if (p->definition->serialize(2, w, loc.value) == 0) {
            return 0;
        }
        if (p->definition->fC(p->value, p->definition->check_arg) == 0) {
            net_field_value_ops.release_value(p);
            return 0;
        }
        loc.value += step;
    }
    return 1;
}

/* Runs the request's per-block callbacks over each block on a stack buffer; returns nonzero on success. */
s32 net_field_cursor_skip_value(FieldCursor *arg0, FieldRef arg1) {
    arg1.value = (s32)__builtin_alloca(net_field_value_ops.get_value_size(&arg1));
    if (arg0 == NULL) {
        return 0;
    }
    if (!run(&arg1, arg0->stream)) {
        return 0;
    }
    return 1;
}
