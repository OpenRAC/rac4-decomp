/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "menu_entry_array.h"
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct PalMenuSession PalMenuSession;
struct PalMenuSession {
    u8 pad[0x8C];
    s32 f8C;
    u8 pad90[8];
    s32 references;
    u64 timeout;
    void *time;
    u8 padAC[0x10];
    s32 ex_data;
    u8 padC0[4];
    PalMenuSession *prev;
    PalMenuSession *next;
    u8 padCC[4];
};

struct HashTable;
typedef struct PalMenuSessionOwner PalMenuSessionOwner;

struct PalMenuSessionOwner {
    u8 pad00[0x1C];
    struct HashTable *sessions;
    u8 pad20[8];
    PalMenuSession *session_list_head;
    PalMenuSession *session_list_tail;
    u8 pad30[0x14];
    void (*remove_session_callback)(PalMenuSessionOwner *, PalMenuSession *);
};

void ssl_session_list_add(PalMenuSessionOwner *owner, PalMenuSession *session);

typedef struct PalConnectionRequest PalConnectionRequest;
typedef s64 (*PalRequestCallback)(PalConnectionRequest *, s32, u8 *, s32, void *, s32);

typedef struct {
    u8 pad00[0xC];
    s32 (*read)(PalConnectionRequest *, u8 *, s32);
} PalRequestMethods;

struct PalConnectionRequest {
    PalRequestMethods *methods;
    PalRequestCallback callback;
    u8 pad08[4];
    s32 f0C;
    u8 pad10[4];
    s32 flags;
    u8 pad18[0xC];
    PalConnectionRequest *next;
    u8 pad28[8];
    s64 f30;
};

typedef struct {
    u8 pad00[4];
    u8 *data;
} PalMenuTransferBuffer;

typedef struct PalMenuBufferHandle PalMenuBufferHandle;
typedef struct PalMenuConnection PalMenuConnection;
typedef struct PalMenuConnectionState PalMenuConnectionState;
typedef struct PalMenuPacketContext PalMenuPacketContext;
typedef struct MenuResources MenuResources;

typedef struct {
    u32 words[8];
} PalMenuPacketData;
typedef struct {
    s32 type;
    s32 (*f04)(PalMenuConnection *connection);
    void (*clear)(PalMenuConnection *connection);
    void (*f0C)(PalMenuConnection *connection);
    s32 (*accept)(PalMenuConnection *connection);
    s32 (*connect)(void *object);
    u8 pad18[8];
    s32 (*f20)(PalMenuConnection *connection, void *buffer, s32 length);
    u8 pad24[0x14];
    void *(*get_cipher_by_char)(u8 *source);
    s32 (*put_cipher_by_char)(void *record, u8 *destination);
    u8 pad40[0x0C];
    void *(*method_for_version)(s32 type);
    s64 (*f50)(void);
    u8 *enc_methods;
    u8 pad58[4];
} PalMenuConnectionMethods;

typedef struct {
    s32 command;
    u32 available;
    u32 offset;
    u8 *buffer;
} PalConnectionBuffer;

struct PalMenuConnectionState {
    u8 pad00[0x8C];
    void *f8C;
    u8 pad90[4];
    u8 *read_buffer;
    s32 read_buffer_size;
    u8 pad9C[8];
    void *fA4;
    u8 padA8[4];
    void *write_buffer;
    s32 write_buffer_size;
    PalConnectionBuffer fB4;
    u8 padC4[0x34];
    PalMenuBufferHandle *fF8;
    PalMenuBufferHandle *fFC;
    u8 pad100[4];
    s32 f104;
    u8 pad108[0x0C];
    s32 f114;
    u32 f118;
    u32 f11C;
    s32 f120;
    u8 pad124[0x3C];
    void *temporary_dh;
    u8 pad164[0x18];
    MenuEntryArray *ca_names;
    u8 pad180[4];
    u32 key_block_length;
    u8 *key_block;
    u8 pad18C[0xC];
};

struct PalMenuConnection {
    s32 type;
    s32 f04;
    PalMenuConnectionMethods *methods;
    PalConnectionRequest *f0C;
    PalConnectionRequest *write_bio;
    PalConnectionRequest *f14;
    s32 rwstate;
    s32 f1C;
    s32 (*handshake_func)(PalMenuConnection *connection);
    u32 f24;
    u8 pad28[4];
    u32 f2C;
    s32 handshake_state;
    u8 pad34[4];
    u32 rstate;
    PalMenuTransferBuffer *pendingBuffer;
    s32 pendingBytes;
    s32 pendingOffset;
    u8 *packet;
    u32 packet_length;
    u8 pad50[4];
    PalMenuConnectionState *state;
    void *f58;
    u32 hit;
    u8 pad60[0x24];
    MenuResources *cert;
    u32 f88;
    u32 f8C;
    PalMenuPacketData f90;
    PalMenuSession *session;
    void *fB4;
    s32 fB8;
    void *fBC;
    u8 padC0[0x14];
    u32 fD4;
    u8 padD8[4];
    PalMenuPacketContext *ctx;
    u8 padE0[8];
    u64 verify_result;
    MenuEntryArray *fF0;
    u8 padF4[8];
    u32 fFC;
    u64 f100;
    u32 f108;
    s32 client_version;
    s32 max_write;
    s32 max_read;
    u8 pad118[0x10];
    void *f128;
    u8 pad12C[4];
};

s32 ssl3_do_write(PalMenuConnection *connection, s32 type);
void ssl3_cleanup_key_block(PalMenuConnection *connection);
s32 ssl_undefined_function(PalMenuConnection *connection);
s32 SSL_write(PalMenuConnection *connection, void *buffer, s32 length);


void bio_mark_read_retry(PalConnectionRequest *request);

extern s32 ssl3_read(PalMenuConnection *connection, void *buffer, s32 count);
extern void *libc_memcpy(void *dest, const void *source, u32 size);

/* Copies from the pending reply while preserving the buffer cursor. */
s32 ssl3_peek(PalMenuConnection *connection, void *out, u32 count)
{
    PalConnectionBuffer *buffer = &connection->state->fB4;
    s32 copied;
    u32 available = buffer->available;

    if (available == 0 || buffer->command != 0x17) {
        copied = ssl3_read(connection, out, 1);
        if (copied <= 0) {
            return copied;
        }
        available = ++buffer->available;
        buffer->offset--;
    }
    copied = available < count ? available : count;
    libc_memcpy(out, buffer->buffer + buffer->offset, copied);
    return copied;
}
