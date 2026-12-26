/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004CA180 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


typedef struct S54_004C91C0 {
    u8 pad0[0xE4];
    s32 fE4;
} S54_004C91C0;

typedef struct S_004C91C0 S_004C91C0;

typedef void (*Cb_004C91C0)(S_004C91C0 *, s32, s32);

typedef struct SDC_004C91C0 {
    u8 pad0[0x88];
    Cb_004C91C0 f88;
    s32 f8C;
} SDC_004C91C0;

struct S_004C91C0 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    s32 (*f20)(S_004C91C0 *);
    u8 pad24[0x54 - 0x24];
    S54_004C91C0 *f54;
    u8 pad58[0xCC - 0x58];
    Cb_004C91C0 fCC;
    s32 fD0;
    u8 padD4[0xDC - 0xD4];
    SDC_004C91C0 *fDC;
    u8 padE0[0x110 - 0xE0];
    u32 f110;
};

struct SslConnection;

struct Ssl3WriteState;

typedef struct SslEncMethods {
    s32 (*enc)(struct SslConnection *, s32);
    s32 (*mac)(struct SslConnection *, u8 *, s32);
} SslEncMethods;

typedef struct SslMethod {
    char _p0[0x54];
    SslEncMethods *enc;
} SslMethod;

typedef struct SslConnection {
    s32 version;
    s32 f4;
    SslMethod *method;
    char _pC[0x54 - 0xC];
    struct Ssl3WriteState *s3;
    char _p58[0x74 - 0x58];
    s32 mac_size;
    void *write_hash;
    void *enc_write_ctx;
    char _p80[0xB0 - 0x80];
    void *session;
} SslConnection;

typedef struct SslBuffer {
    char _p0[8];
    s32 left;
    s32 offset;
    u8 *buf;
} SslBuffer;

typedef struct SslWriteRecord {
    s32 type;
    u32 length;
    s32 f8;
    u8 *data;
    u8 *input;
} SslWriteRecord;

typedef struct Ssl3WriteState {
    char _p0[0x9C];
    SslBuffer wbuf;
    char _pB0[0xCC - 0xB0];
    SslWriteRecord wrec;
    char _pE0[0xE8 - 0xE0];
    u32 wpend_tot;
    s32 wpend_type;
    s32 wpend_ret;
    u8 *wpend_buf;
    char _pF8[0x10C - 0xF8];
    s32 alert_dispatch;
} Ssl3WriteState;

typedef struct SslReadRecord {
    s32 type;
    u32 length;
    s32 off;
    u8 *data;
} SslReadRecord;

typedef struct Ssl3ReadState {
    u64 flags;
    u8 pad8[0x94 - 8];
    s32 read_buffer;
    u8 pad98[0xB4 - 0x98];
    SslReadRecord rrec;
    u8 padC4[0x100 - 0xC4];
    s32 f100;
    s32 f104;
    s32 f108;
    u8 pad10C[0x114 - 0x10C];
    s32 renegotiate;
    s32 f118;
    u8 pad11C[0x120 - 0x11C];
    s32 f120;
} Ssl3ReadState;

typedef struct SslSession {
    u8 pad0[0xAC];
    s32 cipher;
} SslSession;

typedef struct S_004C9678 S_004C9678;

typedef void (*Cb3_004C9678)(S_004C9678 *, s32, s32);

typedef void (*Cb4_004C9678)(S_004C9678 *, s32, s32, s32);

typedef struct CTX_004C9678 {
    u8 pad0[0x7C];
    Cb3_004C9678 f7C;
    Cb4_004C9678 f80;
    s32 f84;
    Cb3_004C9678 f88;
    s32 f8C;
} CTX_004C9678;

struct S_004C9678 {
    s32 f0;
    u8 pad4[0x18 - 4];
    s32 f18;
    s32 f1C;
    s32 (*f20)(S_004C9678 *);
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[4];
    s32 f38;
    u8 pad3C[0x54 - 0x3C];
    Ssl3ReadState *f54;
    u8 pad58[0x70 - 0x58];
    s32 f70;
    u8 pad74[0xB0 - 0x74];
    SslSession *fB0;
    u8 padB4[0xC0 - 0xB4];
    Cb3_004C9678 fC0;
    Cb4_004C9678 fC4;
    s32 fC8;
    Cb3_004C9678 fCC;
    s32 fD0;
    u8 padD4[0xDC - 0xD4];
    CTX_004C9678 *fDC;
};

typedef void (*Fn_004CA000)();

typedef struct BufMem {
    s32 length;
    s32 data;
} BufMem;

typedef struct SslInitState {
    u8 pad0[0x3C];
    BufMem *init_buf;
    s32 init_num;
    s32 init_off;
} SslInitState;

/* Writes the rest of the SSL 3 handshake message in the init buffer as records of the given
   type. Returns 1 when done, 0 after a partial write and -1 on error. */
s32 ssl3_do_write(void *ssl_ptr, s32 type) {
    SslInitState *ssl = ssl_ptr;
    s32 written;

    written = ssl3_write_bytes(ssl_ptr, type, ssl->init_buf->data + ssl->init_off, ssl->init_num);
    if (written == ssl->init_num) {
        return 1;
    }
    if (written < 0) {
        return -1;
    }
    ssl->init_num -= written;
    ssl->init_off += written;
    return 0;
}
