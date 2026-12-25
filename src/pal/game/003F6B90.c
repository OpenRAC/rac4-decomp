/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
extern u8 D_003CA128[];
extern const MenuTransferTables D_003CF3E8;
extern const MenuTransferKey D_003CF3F8;
extern const MenuTransferKey D_003CF400;
extern s32 func_003FFA40__pal(const MenuTransferDescriptor **);

/* Prepare the two byte inputs and forward the initialized record. */
s32 func_003F6B90__pal(const void *argument, Request **record)
{
    MenuTransferTables seed = D_003CF3E8;
    MenuTransferKey first = D_003CF3F8;
    MenuTransferKey second = D_003CF400;
    s32 length = 8;
    u8 *left = func_003F6470(D_003CA128, first.bytes);
    u8 *right = func_003F6470(D_003CA128, second.bytes);

    return func_003F6A40(argument, seed.entries, left, (s32)right, &length, func_003FFA40__pal, record);
}
