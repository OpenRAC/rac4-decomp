/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { s32 status; char _p4[0x1C]; s32 output_data; s32 output_size; char _p28[8]; } Query;
typedef struct Obj Obj;
typedef struct Sub Sub;
typedef struct { char _p0[0x2C]; void (*send)(Sub *, s32, s32, void *); } SubVT;
struct Sub { char _p0[8]; SubVT *methods; };
typedef struct { char _p0[0x58]; void (*run_secure_query)(Obj *, Query *); } HttpsConnectionMethods;
struct Obj { HttpsConnectionMethods *vt; char _p4[0x1C]; Sub *socket; char _p24[0x8AA0]; s32 secure_session; s32 secure_state; Query query; s32 f8AFC[0x400]; };
extern void *libc_memset(void *, s32, u32);
extern void (*https_link_create_hook)(s32 *);
extern void http_connection_set_state(Obj *, s32);

// Resets the object's query block, runs the query (virtual slot 0x58), hands its two result words to the sub-object and signals state 8.
void https_connection_start_handshake(Obj *o) {
    s32 out[4];
    o->f8AFC[0x400] = 0;
    libc_memset(&o->query, 0, sizeof(Query));
    https_link_create_hook(&o->secure_session);
    o->query.status = 3;
    o->secure_state = 3;
    o->vt->run_secure_query(o, &o->query);
    o->socket->methods->send(o->socket, o->query.output_data, o->query.output_size, out);
    http_connection_set_state(o, 8);
}
