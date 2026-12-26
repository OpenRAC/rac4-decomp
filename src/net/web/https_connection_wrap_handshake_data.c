/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 f0; char _p4[0xC]; s32 received_data; s32 received_size; s32 f18; s32 f1C; void *output_data; s32 output_size; char _p28[8]; } Query;
typedef struct Obj Obj;
typedef struct { char _p0[0x58]; void (*run_secure_query)(Obj *, Query *); } HttpsConnectionMethods;
struct Obj { HttpsConnectionMethods *vt; };
extern void *libc_memset(void *, s32, u32);
/* queries the object with (a, b) in f10/f14 and returns the two result words */
s32 https_connection_wrap_handshake_data(Obj *object, s32 a, s32 b, void **p20, s32 *p24) {
    Query query;
    libc_memset(&query, 0, sizeof(query));
    query.received_size = b;
    query.received_data = a;
    object->vt->run_secure_query(object, &query);
    *p24 = query.output_size;
    *p20 = query.output_data;
    return 0;
}
