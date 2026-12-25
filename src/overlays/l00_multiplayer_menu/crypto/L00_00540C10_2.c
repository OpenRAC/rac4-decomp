/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "menu_entry_array.h"
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct PalMenuSession PalMenuSession;
struct PalMenuSession {
    u8 pad[0x8C];
    s32 f8C;
    u8 pad90[8];
    s32 f98;
    u64 fA0;
    void *fA8;
    u8 padAC[0x10];
    s32 fBC;
    u8 padC0[4];
    PalMenuSession *fC4;
    PalMenuSession *fC8;
    u8 padCC[4];
};

struct HashTable;
typedef struct PalMenuSessionOwner PalMenuSessionOwner;

struct PalMenuSessionOwner {
    u8 pad00[0x1C];
    struct HashTable *f1C;
    u8 pad20[8];
    PalMenuSession *f28;
    PalMenuSession *f2C;
    u8 pad30[0x14];
    void (*f44)(PalMenuSessionOwner *, PalMenuSession *);
};

void func_L00_00507CE0(PalMenuSessionOwner *owner, PalMenuSession *session);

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
    void (*f08)(PalMenuConnection *connection);
    void (*f0C)(PalMenuConnection *connection);
    s32 (*f10)(PalMenuConnection *connection);
    s32 (*f14)(void *object);
    u8 pad18[8];
    s32 (*f20)(PalMenuConnection *connection, void *buffer, s32 length);
    u8 pad24[0x14];
    void *(*f38)(u8 *source);
    s32 (*f3C)(void *record, u8 *destination);
    u8 pad40[0x0C];
    void *(*f4C)(s32 type);
    s64 (*f50)(void);
    u8 *f54;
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
    u8 *f94;
    s32 f98;
    u8 pad9C[8];
    void *fA4;
    u8 padA8[4];
    void *fAC;
    s32 fB0;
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
    void *f160;
    u8 pad164[0x18];
    MenuEntryArray *f17C;
    u8 pad180[4];
    u32 f184;
    u8 *f188;
    u8 pad18C[0xC];
};

struct PalMenuConnection {
    s32 type;
    s32 f04;
    PalMenuConnectionMethods *methods;
    PalConnectionRequest *f0C;
    PalConnectionRequest *f10;
    PalConnectionRequest *f14;
    s32 f18;
    s32 f1C;
    s32 (*f20)(PalMenuConnection *connection);
    u32 f24;
    u8 pad28[4];
    u32 f2C;
    s32 f30;
    u8 pad34[4];
    u32 f38;
    PalMenuTransferBuffer *pendingBuffer;
    s32 pendingBytes;
    s32 pendingOffset;
    u8 *f48;
    u32 f4C;
    u8 pad50[4];
    PalMenuConnectionState *state;
    void *f58;
    u32 f5C;
    u8 pad60[0x24];
    MenuResources *f84;
    u32 f88;
    u32 f8C;
    PalMenuPacketData f90;
    PalMenuSession *fB0;
    void *fB4;
    s32 fB8;
    void *fBC;
    u8 padC0[0x14];
    u32 fD4;
    u8 padD8[4];
    PalMenuPacketContext *fDC;
    u8 padE0[8];
    u64 fE8;
    MenuEntryArray *fF0;
    u8 padF4[8];
    u32 fFC;
    u64 f100;
    u32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    u8 pad118[0x10];
    void *f128;
    u8 pad12C[4];
};

s32 func_L00_00505F80(PalMenuConnection *connection, s32 type);
void func_L00_00527D88(PalMenuConnection *connection);
s32 ssl_undefined_function(PalMenuConnection *connection);
s32 SSL_write(PalMenuConnection *connection, void *buffer, s32 length);


void bio_mark_read_retry(PalConnectionRequest *request);

typedef struct {
    u8 pad00[4];
    s32 f04;
    s32 f08;
    u8 pad0C[8];
    void (*process)(PalMenuBufferHandle *, u8 *, u8 *, s32);
} PalMenuBufferMethods;

struct PalMenuBufferHandle {
    PalMenuBufferMethods *methods;
    u8 pad04[4];
    u32 length;
    void *data;
};


/* Reference: OpenRAC/rac3-decomp d66fd792, PAL's func_L39_00504E00. */
typedef struct {
    u8 pad00[8];
    s32 keyLength;
    s32 ivLength;
} PalDerivedBufferSizes;

typedef struct PalDigestConfig PalDigestConfig;
extern PalMenuBufferHandle *evp_md_ctx_new(void);
extern void func_L00_0051A7B8(PalMenuBufferHandle *);
extern s32 func_L00_00519490(PalMenuBufferHandle *, PalDigestConfig *);
extern void evp_digest_update(PalMenuBufferHandle *, const u8 *, u32);
extern void evp_digest_final(PalMenuBufferHandle *, u8 *, u32 *);
extern void *libc_memset(void *, s32, u32);

/* Derives a key and IV from the input and an optional 8 byte salt by repeatedly hashing with the
   given digest, the given number of rounds per block. Returns the key length, or 0 on failure. */
s32 EVP_BytesToKey(const PalDerivedBufferSizes *sizes, PalDigestConfig *config, const u8 *salt, const u8 *input, s32 length, u32 iterations, u8 *key, u8 *iv)
{
    PalMenuBufferHandle *handle;
    u8 digest[20];
    s32 ivRemaining, keyRemaining, block = 0;
    u32 digestLength = 0, i;

    keyRemaining = sizes->keyLength;
    ivRemaining = sizes->ivLength;
    if (input == NULL) {
        return keyRemaining;
    }
    handle = evp_md_ctx_new();
    if (handle == NULL) {
        return 0;
    }
    for (;;) {
        if (!func_L00_00519490(handle, config)) {
            func_L00_0051A7B8(handle);
            return 0;
        }
        if (++block != 1) {
            evp_digest_update(handle, digest, digestLength);
        }
        evp_digest_update(handle, input, length);
        if (salt != NULL) {
            evp_digest_update(handle, salt, 8);
        }
        evp_digest_final(handle, digest, &digestLength);
        for (i = 1; i < iterations; i++) {
            func_L00_00519490(handle, config);
            evp_digest_update(handle, digest, digestLength);
            evp_digest_final(handle, digest, &digestLength);
        }
        i = 0;
        if (keyRemaining != 0) {
            for (;;) {
                if (keyRemaining == 0) {
                    break;
                }
                if (i == digestLength) {
                    break;
                }
                if (key != NULL) {
                    *key++ = digest[i];
                }
                keyRemaining--;
                i++;
            }
        }
        if (ivRemaining != 0 && i != digestLength) {
            for (;;) {
                if (ivRemaining == 0) {
                    break;
                }
                if (i == digestLength) {
                    break;
                }
                if (iv != NULL) {
                    *iv++ = digest[i];
                }
                ivRemaining--;
                i++;
            }
        }
        if (keyRemaining == 0 && ivRemaining == 0) {
            break;
        }
    }
    func_L00_0051A7B8(handle);
    libc_memset(digest, 0, sizeof(digest));
    return sizes->keyLength;
}
