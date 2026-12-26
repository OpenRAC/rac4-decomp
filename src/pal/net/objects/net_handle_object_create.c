/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

/* Stores a received entry packet: creates or updates the entry, copies its field data and notifies. */

typedef struct {
    char _p0[0x4];
    s32 element_size;
    s32 element_count;
} Field;

typedef struct {
    u32 data_size;
    s32 field_count;
    char _p8[0x28 - 0x8];
    Field **fields;
    s32 *field_offsets;
} Layout;

typedef struct {
    s32 object_id;
    s32 f4;
    u8 class_index;
    u8 f9;
    u8 fA;
    u8 fB;
    s32 fC;
    s32 f10;
    char name[0x24 - 0x14];
    u8 *data;
    u8 *f28;
    char _p2C[0x34 - 0x2C];
    s32 f34;
    s32 f38;
    s32 update_time;
    s32 *f40;
    s32 *field_times;
    char _p48[0x50 - 0x48];
} Entry;

typedef struct {
    char _p0[0x120];
    s32 id_high_water;
    char _p124[0x138 - 0x124];
    struct Owner *connection;
    char _p13C[0x16C - 0x13C];
    Layout *classes;
    char _p170[0x17C - 0x170];
    Entry **objects_by_id;
} Ctx;

typedef struct Owner {
    char _p0[0x404];
    s32 f404;
    char _p408[0x460 - 0x408];
    s32 max_clients;
} Owner;

typedef struct {
    u8 f0;
    u8 class_index;
    u8 f2;
    u8 f3;
    u8 f4;
    char _p5;
    s16 f6;
    u16 object_id;
    char _pA[0xC - 0xA];
    s32 fC;
    s32 f10;
    char name[0x24 - 0x14];
    u8 data[1];
} Packet;

typedef struct {
    char _p0[0x10];
    s32 f10;
} Clock;

extern Ctx *net_object_context;
extern Clock *dme_runtime;
extern s32 net_object_find_by_name(const char *name, s32 a, s32 b);
extern s32 net_object_find_free_id(void);
extern Entry *net_object_get(u32 arg0);
extern void *dme_alloc_zeroed(u32 arg0);
extern void dme_free_slot(void *arg0);
extern void libc_strcpy(void *, void *);
extern void *libc_memcpy(void *, const void *, u32);
extern void net_object_call_create_handler(u32 a0, s32 a1);
extern void net_object_call_owner_handler(s32 a, s32 id, u32 code);

/* Message handler: creates or refreshes a shared object from a creation packet, copies its field
   data and runs the create or update callback. Returns the bytes read, or -1 for a bad sender. */
s32 net_handle_object_create(Owner *conn, s32 arg1, u32 len, Packet *packet) {
    Entry *object;
    s32 created;
    Layout *object_class;
    s32 object_id;
    s32 total;
    s32 size;
    u8 *src;
    s32 i;
    Field *field;

    object = 0;
    created = 0;
    if (conn != net_object_context->connection) {
        return -1;
    }
    if (len >= 0x100) {
        return -1;
    }
    if (conn == 0) {
        return -1;
    }
    object_class = &net_object_context->classes[packet->class_index];
    object_id = packet->object_id;
    if (packet->f0 == conn->f404 && net_object_context->objects_by_id[object_id] == 0) {
        object = 0;
        if (net_object_find_by_name(packet->name, (s32)conn, packet->f0) < 0) {
            object_id = net_object_find_free_id();
            if (object_id >= 0) {
                object = net_object_get(object_id);
            }
        } else {
            total = 0x24;
            for (i = 0; i < object_class->field_count; i++) {
                field = object_class->fields[i];
                total += field->element_size * field->element_count;
            }
            return total;
        }
    }
    if (net_object_context->objects_by_id[object_id] == 0) {
        object = dme_alloc_zeroed(sizeof(Entry));
        if (object == 0) {
            return 0x24;
        }
        object->f4 = 2;
        object->f10 = packet->f0;
        object->f34 = packet->fC;
        object->f38 = packet->f10;
        object->update_time = 0;
        object->data = dme_alloc_zeroed(object_class->data_size);
        object->f28 = dme_alloc_zeroed(object_class->data_size);
        object->f40 = dme_alloc_zeroed(conn->max_clients * 4);
        object->field_times = dme_alloc_zeroed(object_class->field_count * 4);
        if (object->data == 0 || object->f28 == 0 || object->f40 == 0 || object->field_times == 0) {
            dme_free_slot(&object->data);
            dme_free_slot(&object->f28);
            dme_free_slot(&object->f40);
            dme_free_slot(&object->field_times);
            dme_free_slot(&object);
            return 0x24;
        }
        if (net_object_context->id_high_water < object_id + 1) {
            net_object_context->id_high_water = object_id + 1;
        }
        object->object_id = object_id;
        created = 1;
        net_object_context->objects_by_id[object_id] = object;
    } else {
        object = net_object_get(object_id);
    }
    if (object == 0) {
        return 0x24;
    }
    object->fC = packet->f6;
    object->class_index = packet->class_index;
    libc_strcpy(object->name, packet->name);
    object->f9 = packet->f2;
    object->fA = packet->f4;
    object->fB = packet->f3;
    total = 0x24;
    src = (u8 *)packet + total;
    for (i = 0; i < object_class->field_count; i++) {
        field = object_class->fields[i];
        size = field->element_size * field->element_count;
        if (object != 0) {
            libc_memcpy(object->data + object_class->field_offsets[i], src, size);
        }
        src += size;
        total += size;
        object->field_times[i] = dme_runtime->f10;
    }
    libc_memcpy(object->f28, object->data, object_class->data_size);
    object->update_time = dme_runtime->f10;
    if (created) {
        net_object_call_create_handler(object->f10, object_id);
    } else {
        net_object_call_owner_handler(object->f10, object_id, -1);
    }
    return total;
}
