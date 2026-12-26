#include "common.h"
#include "names/levels.h"

// Reset: +0x0 to -1, +0x24 and the bytes +0x28..+0x2D to 0.

typedef struct AccountRequest {
    s32 account_id;
    char _p4[0x24 - 0x4];
    s32 f24;
    u8 f28;
    u8 register_wait;
    u8 f2A;
    u8 f2B;
    u8 f2C;
    u8 f2D;
} AccountRequest;

/* Resets the account object: id -1, the word at 0x24 and the wait flags at 0x28 to 0x2D cleared. */
AccountRequest *mp_account_init(AccountRequest *account) {
    account->f24 = 0;
    account->account_id = -1;
    account->f28 = 0;
    account->register_wait = 0;
    account->f2A = 0;
    account->f2B = 0;
    account->f2C = 0;
    account->f2D = 0;
    return account;
}
