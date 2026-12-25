/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

/* Stores a received entry packet: creates or updates the entry, copies its field data and notifies. */

typedef struct {
    char _p0[0x4];
    s32 f4;
    s32 f8;
} Field;

typedef struct {
    u32 f0;
    s32 f4;
    char _p8[0x28 - 0x8];
    Field **f28;
    s32 *f2C;
} Layout;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 fB;
    s32 fC;
    s32 f10;
    char f14[0x24 - 0x14];
    u8 *f24;
    u8 *f28;
    char _p2C[0x34 - 0x2C];
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 *f40;
    s32 *f44;
    char _p48[0x50 - 0x48];
} Entry;

typedef struct {
    char _p0[0x120];
    s32 f120;
    char _p124[0x138 - 0x124];
    struct Owner *f138;
    char _p13C[0x16C - 0x13C];
    Layout *f16C;
    char _p170[0x17C - 0x170];
    Entry **f17C;
} Ctx;

typedef struct Owner {
    char _p0[0x404];
    s32 f404;
    char _p408[0x460 - 0x408];
    s32 f460;
} Owner;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    char _p5;
    s16 f6;
    u16 f8;
    char _pA[0xC - 0xA];
    s32 fC;
    s32 f10;
    char f14[0x24 - 0x14];
    u8 data[1];
} Packet;

typedef struct {
    char _p0[0x10];
    s32 f10;
} Clock;

extern Ctx *net_object_context;
extern Clock *dme_runtime;
extern s32 func_01EC9F18(const char *name, s32 a, s32 b);
extern s32 func_01EC9FE8(void);
extern Entry *func_01EC98E8(u32 arg0);
extern void *dme_alloc_zeroed(u32 arg0);
extern void dme_free_slot(void *arg0);
extern void libc_strcpy(void *, void *);
extern void *libc_memcpy(void *, const void *, u32);
extern void func_01EC9B30(u32 a0, s32 a1);
extern void func_01EC9BA0(s32 a, s32 id, u32 code);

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
    if (conn != net_object_context->f138) {
        return -1;
    }
    if (len >= 0x100) {
        return -1;
    }
    if (conn == 0) {
        return -1;
    }
    object_class = &net_object_context->f16C[packet->f1];
    object_id = packet->f8;
    if (packet->f0 == conn->f404 && net_object_context->f17C[object_id] == 0) {
        object = 0;
        if (func_01EC9F18(packet->f14, (s32)conn, packet->f0) < 0) {
            object_id = func_01EC9FE8();
            if (object_id >= 0) {
                object = func_01EC98E8(object_id);
            }
        } else {
            total = 0x24;
            for (i = 0; i < object_class->f4; i++) {
                field = object_class->f28[i];
                total += field->f4 * field->f8;
            }
            return total;
        }
    }
    if (net_object_context->f17C[object_id] == 0) {
        object = dme_alloc_zeroed(sizeof(Entry));
        if (object == 0) {
            return 0x24;
        }
        object->f4 = 2;
        object->f10 = packet->f0;
        object->f34 = packet->fC;
        object->f38 = packet->f10;
        object->f3C = 0;
        object->f24 = dme_alloc_zeroed(object_class->f0);
        object->f28 = dme_alloc_zeroed(object_class->f0);
        object->f40 = dme_alloc_zeroed(conn->f460 * 4);
        object->f44 = dme_alloc_zeroed(object_class->f4 * 4);
        if (object->f24 == 0 || object->f28 == 0 || object->f40 == 0 || object->f44 == 0) {
            dme_free_slot(&object->f24);
            dme_free_slot(&object->f28);
            dme_free_slot(&object->f40);
            dme_free_slot(&object->f44);
            dme_free_slot(&object);
            return 0x24;
        }
        if (net_object_context->f120 < object_id + 1) {
            net_object_context->f120 = object_id + 1;
        }
        object->f0 = object_id;
        created = 1;
        net_object_context->f17C[object_id] = object;
    } else {
        object = func_01EC98E8(object_id);
    }
    if (object == 0) {
        return 0x24;
    }
    object->fC = packet->f6;
    object->f8 = packet->f1;
    libc_strcpy(object->f14, packet->f14);
    object->f9 = packet->f2;
    object->fA = packet->f4;
    object->fB = packet->f3;
    total = 0x24;
    src = (u8 *)packet + total;
    for (i = 0; i < object_class->f4; i++) {
        field = object_class->f28[i];
        size = field->f4 * field->f8;
        if (object != 0) {
            libc_memcpy(object->f24 + object_class->f2C[i], src, size);
        }
        src += size;
        total += size;
        object->f44[i] = dme_runtime->f10;
    }
    libc_memcpy(object->f28, object->f24, object_class->f0);
    object->f3C = dme_runtime->f10;
    if (created) {
        func_01EC9B30(object->f10, object_id);
    } else {
        func_01EC9BA0(object->f10, object_id, -1);
    }
    return total;
}
