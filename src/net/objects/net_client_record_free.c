#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 dme_free_slot(s32);
extern s32 net_client_records_short_view[];
#define D_1B6A50 (D_1B6A50_[0])

/* Frees the record of one client index. */
void net_client_record_free(s32 connection, s32 client_index) {
    if (((u32) client_index < 0x100U) && (connection != 0)) {
        dme_free_slot(net_client_records_short + (client_index * 4));
    }
}
