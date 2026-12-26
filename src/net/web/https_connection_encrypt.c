/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 f0; char _p4[0xC]; s32 f10; s32 f14; s32 plain_data; s32 plain_size; void * output_data; s32 output_size; char _p28[8]; } Query;
typedef struct Obj Obj;
typedef struct { char _p0[0x58]; void (*run_secure_query)(Obj *, Query *); } HttpsConnectionMethods;
struct Obj { HttpsConnectionMethods *vt; };
extern void *libc_memset(void *, s32, u32);
/* queries the object with (a, b) in f18/f1C and returns the two result words */
void https_connection_encrypt(Obj *object, s32 a, s32 b, void * *p20, s32 *p24) {
    Query query;
    libc_memset(&query, 0, sizeof(query));
    query.plain_size = b;
    query.plain_data = a;
    object->vt->run_secure_query(object, &query);
    *p24 = query.output_size;
    *p20 = query.output_data;
}
