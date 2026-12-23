/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "menu_entry_array.h"
#include "common.h"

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
s32 func_L00_005009F8(PalMenuConnection *connection);
s32 func_L00_004FFB60(PalMenuConnection *connection, void *buffer, s32 length);

void func_L00_004F7200(PalConnectionRequest *request);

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

extern void *func_L00_004FACD8(s32 size);
extern void *func_L00_004FAD00(void *buffer, u32 newSize, u32 oldSize);
extern void func_L00_004FAD28(void *memory);
extern void *func_L00_004F8B28(HashTable *table, void *key);
extern void func_L00_004F8CD8(HashTable *table);
extern void func_L00_004F8E50(HashTable *table);
extern HashNode **func_L00_004F8F78(HashTable *table, s32 key, u64 *hash);

struct PalMenuPacketContext {
    PalMenuConnectionMethods *methods;
    u8 pad04[4];
    u64 f08;
    MenuEntryArray *f10;
    MenuEntryArray *f14;
    void *f18;
    HashTable *f1C;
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

void func_L00_00507AF0(PalMenuPacketContext *packet, s32 mode);
void func_L00_005004A8(PalMenuPacketContext *packet);
void func_L00_0051AD48(MenuEntryArray *registry, void *owner, MenuEntryArray **entries);

extern s32 *func_0011A1A0(void);
extern s32 func_L00_00505478(PalMenuConnection *connection, s32 command, void *buffer, s32 count);
extern s64 func_L00_00519EF0(void);
extern s32 func_L00_004FEFD8(PalMenuConnection *connection);

extern void func_L00_00519050(void *object);
extern void func_L00_00508310(MenuEntryArray *array, MenuEntryRelease release);
extern void func_L00_004F7C28(void *object);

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

extern s32 func_L00_004FAAF0(s32 *handle, s32 value, s32 group, const char *file, s32 line);
extern void func_L00_00526210(void *resource);

extern void func_L00_004F84C8(s32 group, s32 code, s32 reason, const char *file, s32 line);
extern s32 func_L00_004FF4A8(PalMenuConnection *connection, s32 mode);
extern void *func_L00_00507D60(void);
extern void *func_0011A518(void *dest, s32 value, u32 size);
extern void *func_L00_0051A740(void);
extern void func_L00_0051A7B8(void *object);
extern const char D_L00_004AC9D8[];

PalMenuConnection *func_L00_004FF5E0(PalMenuPacketContext *packet)
{
    PalMenuPacketRegistry *registry = func_L00_00507D60();
    MenuEntryArray *entries = registry->f0;
    PalMenuConnection *connection;

    if (packet == NULL) {
        func_L00_004F84C8(0x14, 0xBA, 0xC3, NULL, 0);
        return NULL;
    }
    if (packet->methods == NULL) {
        func_L00_004F84C8(0x14, 0xBA, 0xE4, NULL, 0);
        return NULL;
    }
    connection = func_L00_004FACD8(sizeof(*connection));
    if (connection == NULL) {
        goto allocation_failed;
    }

    func_0011A518(connection, 0, sizeof(*connection));
    if (packet->fA0 != NULL) {
        func_L00_004FAAF0(&packet->fA0->f6C, 1, 0xD, D_L00_004AC9D8, 0x121);
        connection->f84 = packet->fA0;
    } else {
        connection->f84 = NULL;
    }
    connection->f8C = packet->fB4;
    connection->f90 = packet->fB8;
    connection->fB4 = packet->fAC;
    connection->fB8 = packet->fA8;
    connection->fBC = packet->fB0;
    func_L00_004FAAF0(&packet->f78, 1, 0xC, D_L00_004AC9D8, 0x12C);
    connection->fDC = packet;
    connection->fE8 = 0;
    connection->methods = packet->methods;
    if ((connection->f128 = func_L00_0051A740()) == NULL) {
        goto clean_connection;
    }
    if (connection->methods->f04(connection) != 0) {
        goto initialized;
    }

clean_connection:
    if (connection->f128 != NULL) {
        func_L00_0051A7B8(connection->f128);
    }
    func_L00_005004A8(packet);
    func_L00_004FAD28(connection);
    goto allocation_failed;

initialized:
    connection->fFC = 1;
    connection->f24 = packet->methods->f10 != func_L00_005009F8;
    connection->f100 = packet->f08;
    connection->f114 = connection->fDC->f118;
    connection->f110 = connection->fDC->f114;
    connection->f88 = 0;
    func_L00_004FF4A8(connection, 1);
    func_L00_0051AD48(entries, connection, &connection->fF0);
    return connection;

allocation_failed:
    func_L00_004F84C8(0x14, 0xBA, 0x21, NULL, 0);
    return NULL;
}

extern s32 func_L00_00507BC0(PalMenuConnection *connection);
extern void func_L00_00516F68(void *object);
extern void func_L00_00500AA8(PalMenuConnection *connection);
extern s32 func_L00_00500708(PalMenuConnection *connection, PalMenuConnectionMethods *methods);
extern s32 func_L00_004FFAC0(PalMenuConnection *connection);
