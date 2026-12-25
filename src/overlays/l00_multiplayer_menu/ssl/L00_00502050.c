/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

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
extern void *func_L00_004FAD00(void *buffer, u32 newSize, u32 oldSize);
extern void crypto_free(void *memory);
extern void *lh_delete(HashTable *table, void *key);
extern void lh_expand(HashTable *table);
extern void func_L00_004F8E50(HashTable *table);
extern HashNode **lh_find_slot(HashTable *table, s32 key, u64 *hash);
#include "menu_entry_array.h"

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
    s32 f4;
    u8 pad08[0x28];
    char *f30;
    void *f34;
    u8 pad38[0xC];
    u32 f44;
    s32 f48;
    u32 f4C;
    u8 pad50[4];
    s32 f54;
    u8 pad58[4];
    u8 *f5C;
    u8 pad60[0xD0];
} MenuStateBlock;

typedef struct {
    s32 f0;
    u8 pad04[0x44];
    char *f48;
    s32 f4C;
    MenuStateBlock *f50;
    u8 pad54[0x1C];
    PalMenuBufferHandle *f70;
    u8 pad74[8];
    PalMenuBufferHandle *f7C;
} MenuState;

typedef struct {
    s32 f0;
    u8 pad04[4];
    s64 f08;
    u8 pad10[0x18];
} PalMenuDispatchRecord;

extern void *libc_memset(void *, s32, u32);

void func_L00_004FDB38(MenuState *state);

extern void *func_L00_00507D60(void);

static inline void initializeMethodStorage(PalMenuConnectionMethods *table, u8 *base)
{
    if (table->f54 == NULL) {
        table->f54 = base + 0x10;
    }
}

extern s32 sslv3_client_method_needs_init[];
extern PalMenuConnectionMethods sslv3_client_method_data;
extern PalMenuConnectionMethods *func_L00_004FE258(void);
extern s32 ssl3_connect(void *object);
extern void *ssl3_client_method_for_version(s32 type);

/* Returns the SSL 3 client method table. On the first call it copies the SSL 3 base table and
   sets its connect and version-lookup entries. */
PalMenuConnectionMethods *func_L00_00502050(void)
{
    if (sslv3_client_method_needs_init[0] != 0) {
        sslv3_client_method_needs_init[0] = 0;
        sslv3_client_method_data = *func_L00_004FE258();
        sslv3_client_method_data.f14 = ssl3_connect;
        sslv3_client_method_data.f4C = ssl3_client_method_for_version;
    }
    return &sslv3_client_method_data;
}

extern s32 func_L00_004FAF10(void *object);

extern s32 ssl2_read(MenuState *state, void *buffer, s32 length);
