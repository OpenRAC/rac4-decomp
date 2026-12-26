/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 status; char _p4[0xC]; s32 received_data; s32 received_size; s32 f18; s32 f1C; s32 output_data; s32 output_size; char _p28[8]; } Query;
typedef struct Obj Obj;
typedef struct { char _p0[0x58]; void (*run_secure_query)(Obj *, Query *); } HttpsConnectionMethods;
struct Obj { HttpsConnectionMethods *vt; };
extern void *libc_memset(void *, s32, u32);
/* Queries the object's virtual method at 0x58 with (a, b), returns three result words and
   reports whether the first one is 10. */
s32 https_connection_process_handshake(Obj *object, s32 a, s32 b, s32 *p20, s32 *p24, s32 *p0) {
    Query query;
    libc_memset(&query, 0, sizeof(query));
    query.received_size = b;
    query.received_data = a;
    object->vt->run_secure_query(object, &query);
    *p24 = query.output_size;
    *p20 = query.output_data;
    *p0 = query.status;
    return query.status == 10;
}
