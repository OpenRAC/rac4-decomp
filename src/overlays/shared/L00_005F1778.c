/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xC0];
    vu0_q direction;
} Object;

typedef struct {
    u8 pad0[0x14];
    f32 distance;
} Record;

extern Record *func_00476690(void *);

/* Stores a vector resized to a length. */
static __inline__ void set_resized(vu0_q *out, const vu0_q *v, f32 length) {
    *out = vu0_resize_at(v, length);
}

/* Gives the point an object aims at: its position moved along its direction by the record's distance. */
void func_L00_005F1778(Object *object, vu0_q *out, Record *record) {
    if (record == 0) {
        record = func_00476690(object);
        if (record == 0) {
            *out = object->position;
            return;
        }
    }
    set_resized(out, &object->direction, record->distance);
    *out = vu0_add_xyz(*out, object->position);
}
