/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    void *entries[3];
} TransferTables;

typedef struct {
    u8 bytes[8];
} TransferKey;

extern u8 D_003CA128[];
extern const TransferTables D_003CF3E8;
extern const TransferKey D_003CF3F8;
extern const TransferKey D_003CF400;
extern u8 *func_003F6470(u8 *mask, u8 *key);
extern s32 func_003FFA40(void **out);
extern s32 func_003F6A40(const void *argument, void *tables, u8 *provider, u8 *mode, s32 *length, s32 (*key_type)(void **), void **record);

/* Unmasks the provider and mode keys and sets up a transfer record with them and an 8-byte length. */
s32 func_003F6B90(const void *argument, void **record)
{
    TransferTables tables = D_003CF3E8;
    TransferKey provider_key = D_003CF3F8;
    TransferKey mode_key = D_003CF400;
    s32 length = 8;
    u8 *provider = func_003F6470(D_003CA128, provider_key.bytes);
    u8 *mode = func_003F6470(D_003CA128, mode_key.bytes);

    return func_003F6A40(argument, &tables, provider, mode, &length, func_003FFA40, record);
}
