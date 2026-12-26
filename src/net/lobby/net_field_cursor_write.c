/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 D_00199030[];

typedef struct { u64 v; } __attribute__((packed)) Unal64;

typedef struct FieldDefinition {
    u16 id;
    u8 pad2[6];
    s32 check_arg;
    s32 fC;
    s32 size;
    s32 serialize;
    s32 element_count;
} FieldDefinition;

typedef struct FieldRef {
    FieldDefinition *definition;
    s32 value;
} FieldRef;

typedef struct FieldCursor {
    void *stream;
    u8 pad4[8];
    s32 written_mask;
} FieldCursor;

// Runs the entry callbacks of arg1 cnt times, stepping the offset by unit; 1 when all succeed.
static inline s32 func_01ED8950_run(FieldRef *arg1, void *base, s32 cnt, u32 unit) {
    FieldDefinition *obj;
    s32 n;
    u64 sp;

    *(Unal64 *)&sp = *(Unal64 *)arg1;
    for (n = 0; n < cnt; n++) {
        obj = arg1->definition;
        if (((s32 (*)(s32, s32))obj->fC)(arg1->value, obj->check_arg) == 0) {
            ((void (*)(FieldRef *))D_00199030[0])(arg1);
            return 0;
        }
        if (((s32 (*)(s32, void *, s32))arg1->definition->serialize)(1, base, ((s32 *)&sp)[1]) == 0) {
            return 0;
        }
        ((s32 *)&sp)[1] += unit;
    }
    return 1;
}

// Sets bit f0 of arg0->fC when the table at arg1 accepts its entries; returns -0x15 otherwise.
s32 net_field_cursor_write(FieldCursor *arg0, FieldRef *arg1) {
    FieldDefinition *obj;
    u16 bit;
    s32 cnt;
    void *base;
    u32 unit;
    u32 mask;

    if (arg0 == NULL) {
        return -0x15;
    }
    obj = arg1->definition;
    bit = obj->id;
    mask = 0xFFFFFFFFU >> ~bit;
    if (bit == 0xFFFF) {
        return -0x15;
    }
    if (arg0->written_mask & ~mask) {
        return -0x15;
    }
    cnt = obj->element_count;
    base = arg0->stream;
    unit = obj->size;
    if (cnt >= 2) {
        unit = unit / cnt;
    }
    if (func_01ED8950_run(arg1, base, cnt, unit) == 0) {
        return -0x15;
    }
    arg0->written_mask |= 1 << bit;
    return 0;
}
