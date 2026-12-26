/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char _p0[0x10]; s32 received_data; s32 received_size; char _p18[8]; void *output_data; s32 output_size; void *f28; s32 f2C; } Query;
typedef struct Obj Obj;
typedef struct { char _p0[0x58]; void (*run_secure_query)(Obj *, Query *); } HttpsConnectionMethods;
struct Obj { HttpsConnectionMethods *vt; };
extern void *libc_memset(void *, s32, u32);

// Runs the object's query (virtual slot 0x58) for (a, b) and copies four result words out; returns 1.
s32 https_connection_decrypt(Obj *object, s32 a, s32 b, void **p28, s32 *p2C, void **p20, s32 *p24) {
    Query query;
    libc_memset(&query, 0, sizeof(query));
    query.received_size = b;
    query.received_data = a;
    object->vt->run_secure_query(object, &query);
    *p2C = query.f2C;
    *p28 = query.f28;
    *p24 = query.output_size;
    *p20 = query.output_data;
    return 1;
}
