#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_billing_state_view[];
extern s32 net_billing_logout_user_data_view[];
extern s32 net_billing_logout_callback_view[];
#define D_00169BBC (D_00169BBC_[0])
#define D_00169C88 (D_00169C88_[0])
#define D_00169C94 (D_00169C94_[0])

/* Stores a callback and its argument and sets the state word to 3. Returns 0. */
s32 net_billing_set_logout_callback(s32 callback, s32 user_data) {
    net_billing_logout_callback = callback;
    net_billing_logout_user_data = user_data;
    net_billing_state = 3;
    return 0;
}
