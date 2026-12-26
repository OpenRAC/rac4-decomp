/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "menu_entry_array.h"
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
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

typedef struct HashNode {
    union {
        s32 i;
        void *p;
    } key;
    struct HashNode *next;
    u64 hash;
} HashNode;

typedef s32 (*HashCompare)(s32, s32);
typedef u64 (*HashFunction)(s32);

typedef struct HashTable {
    HashNode **buckets;
    HashCompare compare;
    HashFunction hash;
    u32 slotCount;
    u32 size;
    u32 minIndex;
    u32 altSize;
    u64 upperLoad;
    u64 lowerLoad;
    u64 itemCount;
    u64 splits;
    u64 grows;
    u64 merges;
    u64 shrinks;
    u64 lookups;
    u64 compares;
    u64 inserted;
    u64 replaced;
    u64 removed;
    u64 removeMisses;
    u64 hits;
    u64 misses;
    u64 probes;
    u32 allocationFailures;
} HashTable;

extern void *crypto_malloc(s32 size);
extern void *crypto_realloc(void *buffer, u32 newSize, u32 oldSize);
extern void crypto_free(void *memory);
extern void *lh_delete(HashTable *table, void *key);
extern void lh_expand(HashTable *table);
extern void lh_contract(HashTable *table);
extern HashNode **lh_find_slot(HashTable *table, s32 key, u64 *hash);

struct PalMenuPacketContext {
    PalMenuConnectionMethods *methods;
    u8 pad04[4];
    u64 f08;
    MenuEntryArray *f10;
    MenuEntryArray *f14;
    void *f18;
    HashTable *sessions;
    u64 f20;
    void *f28;
    void *f2C;
    s32 f30;
    u8 pad34[4];
    s64 f38;
    void *f40;
    void *f44;
    void *f48;
    u8 f4C[0x2C];
    s32 f78;
    void *f7C;
    void *f80;
    void *f84;
    void *f88;
    void *f8C;
    void *f90;
    void *f94;
    void *f98;
    void *f9C;
    MenuResources *fA0;
    void *fA4;
    s32 fA8;
    void *fAC;
    void *fB0;
    u32 fB4;
    PalMenuPacketData fB8;
    void *fD8;
    void *fDC;
    MenuEntryArray *fE0;
    u8 padE4[0x14];
    MenuEntryArray *fF8;
    u8 padFC[4];
    void *f100;
    void *f104;
    void *f108;
    void *f10C;
    MenuEntryArray *f110;
    s32 f114;
    s32 f118;
};

typedef struct {
    MenuEntryArray *f0;
    u8 pad04[4];
    MenuEntryArray *f8;
} PalMenuPacketRegistry;

void ssl_ctx_flush_sessions(PalMenuPacketContext *packet, s32 mode);
void SSL_CTX_free(PalMenuPacketContext *packet);
void crypto_new_ex_data(MenuEntryArray *registry, void *owner, MenuEntryArray **entries);

extern s32 *libc_errno_ptr(void);
extern s32 ssl3_read_bytes(PalMenuConnection *connection, s32 command, void *buffer, s32 count);
extern s64 err_get_error(void);
extern s32 ssl3_check_renegotiation(PalMenuConnection *connection);

extern void dh_free(void *object);
extern void sk_pop_free(MenuEntryArray *array, MenuEntryRelease release);
extern void ssl_dispatch_name_free(void *object);

/* Releases what the SSLv3 handshake allocated: the key block, the temporary DH parameters and
   the list of certificate authority names. */
void ssl3_cleanup_handshake(PalMenuConnection *ssl)
{
    ssl3_cleanup_key_block(ssl);
    if (ssl->state->temporary_dh != NULL) {
        dh_free(ssl->state->temporary_dh);
        ssl->state->temporary_dh = NULL;
    }
    if (ssl->state->ca_names != NULL) {
        sk_pop_free(ssl->state->ca_names, ssl_dispatch_name_free);
        ssl->state->ca_names = NULL;
    }
}

struct MenuResources {
    u8 pad00[0x20];
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    void *f30;
    u8 pad34[0x0C];
    void *entries[10];
    MenuEntryArray *f68;
    s32 f6C;
};

extern s32 crypto_add_lock(s32 *handle, s32 value, s32 group, const char *file, s32 line);
extern void rsa_free(void *resource);

extern void ERR_put_error(s32 group, s32 code, s32 reason, const char *file, s32 line);
extern s32 SSL_clear(PalMenuConnection *connection, s32 mode);
extern void *func_L00_00507D60(void);
extern void *libc_memset(void *dest, s32 value, u32 size);
extern void *evp_md_ctx_new(void);
extern void evp_md_ctx_free(void *object);
extern const char str_ssl_lib_c_4[];

extern s32 ssl_clear_bad_session(PalMenuConnection *connection);
extern void buf_mem_free(void *object);
extern void ssl_clear_cipher_contexts(PalMenuConnection *connection);
extern s32 ssl_switch_method(PalMenuConnection *connection, PalMenuConnectionMethods *methods);
extern s32 SSL_connect(PalMenuConnection *connection);
