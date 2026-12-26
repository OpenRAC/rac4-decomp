/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Conn Conn;
struct Conn {
    char _p0[0x198];
    s8 *relay_table;
    u16 capacity;
};

s32 net_relay_build_table(Conn *arg0, u32 arg1);

extern s8 net_relay_links_for_1_peer[1][3];
extern s8 net_relay_links_for_2_peers[2][3];
extern s8 net_relay_links_for_3_peers[3][3];
extern s8 net_relay_links_for_4_peers[4][3];
extern s8 net_relay_links_for_5_peers[5][3];
extern s8 net_relay_links_for_6_peers[6][3];
extern s8 net_relay_links_for_7_peers[7][3];
extern s8 net_relay_links_for_8_peers[8][3];
extern s8 net_relay_links_for_9_peers[9][3];
extern s8 net_relay_links_for_10_peers[10][3];
extern s8 net_relay_links_for_11_peers[11][3];
extern s8 net_relay_links_for_12_peers[12][3];
extern s8 net_relay_links_for_13_peers[13][3];
extern s8 net_relay_links_for_14_peers[14][3];
extern s8 net_relay_links_for_15_peers[15][3];
extern s8 net_relay_links_for_16_peers[16][3];
extern s8 net_relay_links_for_17_peers[17][3];
extern s8 net_relay_links_for_18_peers[18][3];
extern s8 net_relay_links_for_19_peers[19][3];
extern s8 net_relay_links_for_20_peers[20][3];
extern s8 net_relay_links_for_21_peers[21][3];
extern s8 net_relay_links_for_22_peers[22][3];
extern s8 net_relay_links_for_23_peers[23][3];
extern s8 net_relay_links_for_24_peers[24][3];
extern s8 net_relay_links_for_25_peers[25][3];
extern s8 net_relay_links_for_26_peers[26][3];
extern s8 net_relay_links_for_27_peers[27][3];
extern s8 net_relay_links_for_28_peers[28][3];
extern s8 net_relay_links_for_29_peers[29][3];
extern s8 net_relay_links_for_30_peers[30][3];
extern s8 net_relay_links_for_31_peers[31][3];
extern s8 net_relay_links_for_32_peers[32][3];

/* Points *out at row idx of the fixed table for n entries; past 32 entries, builds the table at c->f198. */
s32 net_relay_get_table_row(Conn *c, u32 n, u16 idx, s8 **out) {
    s32 r = 0;

    if (n < idx) {
        return 2;
    }
    switch (n) {
    case 0:
        r = 4;
        break;
    case 1:
        *out = net_relay_links_for_1_peer[idx];
        break;
    case 2:
        *out = net_relay_links_for_2_peers[idx];
        break;
    case 3:
        *out = net_relay_links_for_3_peers[idx];
        break;
    case 4:
        *out = net_relay_links_for_4_peers[idx];
        break;
    case 5:
        *out = net_relay_links_for_5_peers[idx];
        break;
    case 6:
        *out = net_relay_links_for_6_peers[idx];
        break;
    case 7:
        *out = net_relay_links_for_7_peers[idx];
        break;
    case 8:
        *out = net_relay_links_for_8_peers[idx];
        break;
    case 9:
        *out = net_relay_links_for_9_peers[idx];
        break;
    case 10:
        *out = net_relay_links_for_10_peers[idx];
        break;
    case 11:
        *out = net_relay_links_for_11_peers[idx];
        break;
    case 12:
        *out = net_relay_links_for_12_peers[idx];
        break;
    case 13:
        *out = net_relay_links_for_13_peers[idx];
        break;
    case 14:
        *out = net_relay_links_for_14_peers[idx];
        break;
    case 15:
        *out = net_relay_links_for_15_peers[idx];
        break;
    case 16:
        *out = net_relay_links_for_16_peers[idx];
        break;
    case 17:
        *out = net_relay_links_for_17_peers[idx];
        break;
    case 18:
        *out = net_relay_links_for_18_peers[idx];
        break;
    case 19:
        *out = net_relay_links_for_19_peers[idx];
        break;
    case 20:
        *out = net_relay_links_for_20_peers[idx];
        break;
    case 21:
        *out = net_relay_links_for_21_peers[idx];
        break;
    case 22:
        *out = net_relay_links_for_22_peers[idx];
        break;
    case 23:
        *out = net_relay_links_for_23_peers[idx];
        break;
    case 24:
        *out = net_relay_links_for_24_peers[idx];
        break;
    case 25:
        *out = net_relay_links_for_25_peers[idx];
        break;
    case 26:
        *out = net_relay_links_for_26_peers[idx];
        break;
    case 27:
        *out = net_relay_links_for_27_peers[idx];
        break;
    case 28:
        *out = net_relay_links_for_28_peers[idx];
        break;
    case 29:
        *out = net_relay_links_for_29_peers[idx];
        break;
    case 30:
        *out = net_relay_links_for_30_peers[idx];
        break;
    case 31:
        *out = net_relay_links_for_31_peers[idx];
        break;
    case 32:
        *out = net_relay_links_for_32_peers[idx];
        break;
    default:
        r = net_relay_build_table(c, n);
        *out = c->relay_table + idx * 3;
        break;
    }
    return r;
}

typedef struct {
    s32 *connections;
    s32 forward_links[3];
    u32 entry_count;
} Query;

/* Looks up the entry of one connected slot and stores the three connections it names. */
s32 net_relay_get_forward_links(Conn *conn, Query *query, u16 slot)
{
    s8 *out = 0;
    u16 idx = 0xFFFE;
    u32 i;
    u32 j = 0;
    s32 result;

    for (i = 0; i < conn->capacity; i++) {
        if (query->connections[i] != 0) {
            if (slot == i) {
                idx = j;
                break;
            }
            j++;
        }
    }
    result = net_relay_get_table_row(conn, query->entry_count, idx, &out);
    if (result != 0) {
        return result;
    }
    for (j = 0; j < 3; j++) {
        if (out[j] == -1) {
            query->forward_links[j] = 0;
        } else {
            s8 m = 0;

            for (i = 0; i < conn->capacity; i++) {
                if (query->connections[i] != 0) {
                    if (m == out[j]) {
                        query->forward_links[j] = query->connections[i];
                        break;
                    }
                    m++;
                }
            }
        }
    }
    return 0;
}
