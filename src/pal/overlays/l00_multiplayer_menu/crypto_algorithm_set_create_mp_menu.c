/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F48B8. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct PalRecordInstaller PalRecordInstaller;
typedef struct PalRecordContext PalRecordContext;

typedef struct {
    s32 (*install)(PalRecordInstaller *, PalRecordContext *, s32);
} PalRecordInstallerMethods;

struct PalRecordInstaller {
    const PalRecordInstallerMethods *methods;
};

typedef struct {
    const s8 *name;
    s32 kind;
    PalRecordInstaller *installer;
} PalRecordRegistration;

typedef struct {
    s32 firstNameAddress;
    s32 firstOption;
    s32 secondNameAddress;
    s32 secondOption;
    s32 finalNameAddress;
} PalRecordConfig;

typedef struct {
    s32 firstNameAddress;
    void *firstData;
    s32 secondNameAddress;
    void *secondData;
    s32 finalNameAddress;
    s32 unknown14;
    s32 firstInstallerAddress;
    s32 secondInstallerAddress;
    s32 finalKind;
    s32 secondKind;
} PalPreparedRecord;

typedef struct {
    void *key;
    void *value;
} PalRecordEntry;

struct PalRecordContext {
    u8 pad00[0xC];
    u32 count;
    const PalRecordEntry *entries;
    u8 pad14[0x18];
    u32 flags;
};

extern const PalRecordRegistration *D_L00_004A1C50[];
extern const PalRecordRegistration *D_L00_004A1C78[];
extern const PalRecordRegistration *D_L00_004A1C98[];

extern s32 name_table_lookup(const PalRecordRegistration **, const PalRecordRegistration **, const u8 *);
extern s32 dnas_string_length_forward(const u8 *);
extern s32 crypto_pool_alloc(s32, s32 *, s32);
extern s32 pool_alloc_copy(s32, s32 *, s32, s32);
extern s32 entry_list_find(const PalRecordContext *, void **, const void *);
extern s32 entry_list_append(PalRecordContext *, s32, s32);

/* Install both record handlers, then append the prepared record to the context. */
s32 crypto_algorithm_set_create_mp_menu(void *target, PalRecordContext *context, const PalRecordConfig *config)
{
    const PalRecordRegistration *first;
    const PalRecordRegistration *second;
    const PalRecordRegistration *final;
    PalPreparedRecord *prepared;
    s32 status;

    status = name_table_lookup(&first, D_L00_004A1C50, (const u8 *)config->firstNameAddress);
    if (status != 0) {
        return status;
    }
    status = name_table_lookup(&second, D_L00_004A1C78, (const u8 *)config->secondNameAddress);
    if (status != 0) {
        return status;
    }
    status = name_table_lookup(&final, D_L00_004A1C98, (const u8 *)config->finalNameAddress);
    if (status != 0) {
        return status;
    }
    if (final->kind == 2 && second->kind != 6 && second->kind != 7) {
        return 0x201;
    }
    status = crypto_pool_alloc((s32)context, (s32 *)&prepared, sizeof(*prepared));
    if (status != 0) {
        return status;
    }

    prepared->finalKind = final->kind;
    status = pool_alloc_copy((s32)context, &prepared->firstNameAddress, config->firstNameAddress,
                           dnas_string_length_forward((const u8 *)config->firstNameAddress) + 1);
    if (status != 0) {
        return status;
    }
    prepared->firstInstallerAddress = (s32)first->installer;
    status = first->installer->methods->install(first->installer, context, config->firstOption);
    if (status != 0) {
        return status;
    }
    status = entry_list_find(context, &prepared->firstData, first->installer);
    if (status != 0) {
        return status;
    }

    status = pool_alloc_copy((s32)context, &prepared->secondNameAddress, config->secondNameAddress,
                           dnas_string_length_forward((const u8 *)config->secondNameAddress) + 1);
    if (status != 0) {
        return status;
    }
    prepared->secondKind = second->kind;
    prepared->secondInstallerAddress = (s32)second->installer;
    status = second->installer->methods->install(second->installer, context, config->secondOption);
    if (status != 0) {
        return status;
    }
    status = entry_list_find(context, &prepared->secondData, second->installer);
    if (status != 0) {
        return status;
    }

    status = pool_alloc_copy((s32)context, &prepared->finalNameAddress, config->finalNameAddress,
                           dnas_string_length_forward((const u8 *)config->finalNameAddress) + 1);
    if (status != 0) {
        return status;
    }
    context->flags |= 8;
    return entry_list_append(context, (s32)target, (s32)prepared);
}
