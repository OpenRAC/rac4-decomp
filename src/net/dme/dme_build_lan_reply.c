/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char c[0x48]; } Name;
typedef struct { char c[0x20]; } Key;
typedef struct { char c[8]; } Id;
typedef struct {
    void *f0; char p4[0x10]; f32 *f14; void *f18; s32 f1C; Id f20; char p28[8];
    s32 f30; f32 *f34; s32 f38; Name name; Key key; char pA4[4];
} Reply;
typedef struct {
    f32 *f0; void *f4; s32 client_count; s32 max_clients; void *f10; s32 f14; Name name; s32 id_kind; Id id;
    s32 f6C; void *f70; f32 *f74; s32 f78; Key key; s32 kind;
} Out;
typedef struct { char p0[0x460]; s32 max_clients; } Ctx;

extern void *memcpy(void *, const void *, u32);
extern void libc_memset(void *, s32, s32);
extern s32 dme_build_local_info(Reply *, Ctx *);
extern s32 dme_count_clients(s32 *, Ctx *);
typedef struct { char p0[0x400]; Id *f400; } Info;
extern Info *D_00167F24;
extern s32 D_00167F28;

/* Builds the session description from the server reply, filling the local account data when asked. */
s32 dme_build_lan_reply(Out *out, s32 kind, Ctx *ctx) {
    Reply reply;
    s32 result;

    libc_memset(out, 0, 0xA0);
    result = dme_build_local_info(&reply, ctx);
    if (result != 0) {
        return result;
    }
    out->f70 = (void *)1;
    out->f10 = reply.f0;
    out->f0 = reply.f14;
    out->f4 = reply.f18;
    out->f74 = reply.f34;
    out->f78 = reply.f38;
    out->f14 = reply.f38;
    out->name = reply.name;
    memcpy(&out->key, &reply.key, sizeof(out->key));
    out->kind = kind;
    if (kind == 2 && D_00167F24 != 0) {
        Id *src = D_00167F24->f400;
        out->id_kind = 4;
        out->id = *src;
        out->f6C = D_00167F28;
    } else {
        out->id_kind = reply.f1C;
        out->f6C = reply.f30;
        memcpy(&out->id, &reply.f20, sizeof(out->id));
        if (out->kind != 1) {
            dme_count_clients(&out->client_count, ctx);
            out->max_clients = ctx->max_clients;
        }
    }
    return 0;
}
