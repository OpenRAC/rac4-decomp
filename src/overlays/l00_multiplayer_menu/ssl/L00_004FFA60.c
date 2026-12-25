/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

struct SslConnection;
struct SslAcceptView;
typedef struct {
    u8 b[32];
} SessionIdContext;
typedef struct SslConnection SslConnection;
typedef struct {
    char _p0[0x4];
    s32 (*create)(SslConnection *);
} SslMethod;
typedef struct {
    char _p0[0x114];
    s32 max_write;
    s32 max_read;
} BufferLimits;
struct SslConnection {
    char _p0[0x8];
    SslMethod *method;
    char _pC[0x24 - 0xC];
    s32 server;
    char _p28[0x84 - 0x28];
    char *cert;
    s32 chain;
    s32 session_id_context_len;
    SessionIdContext session_id_context;
    char _pB0[0xB4 - 0xB0];
    s32 verify_mode;
    s32 verify_depth;
    s32 verify_callback;
    char _pC0[0xDC - 0xC0];
    BufferLimits *ctx;
    char _pE0[0xE8 - 0xE0];
    u64 verify_result;
    char extra_data[0xFC - 0xF0];
    s32 references;
    u64 options;
    char _p108[0x110 - 0x108];
    s32 max_write;
    s32 max_read;
    char _p118[0x128 - 0x118];
    void *digest;
    char _p12C[0x130 - 0x12C];
};
extern s32 func_L00_004FF4A8(SslConnection *, s32);
typedef struct SslAcceptView SslAcceptView;
typedef struct {
    char _p0[0x10];
    s32 (*ssl_accept)(SslAcceptView *);
} SslAcceptView2;
struct SslAcceptView {
    char _p0[0x8];
    SslAcceptView2 *method;
};
extern s32 SSL_state(void *);

/* SSL_accept: Prepare ssl for the server role and return the method's accept result. */
s32 func_L00_004FFA60(SslAcceptView *ssl) {
    if (!(SSL_state(ssl) & 0x3000) || (SSL_state(ssl) & 0x4000)) {
        func_L00_004FF4A8((SslConnection *)ssl, 0);
    }
    return ssl->method->ssl_accept(ssl);
}
