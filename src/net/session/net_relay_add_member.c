/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 pad[0x198];
    s8 *rows;
} Table;

/* Fills the free places among row n's three relay links with earlier rows that still have a free
   place, linking both ways and counting the links added. */
s32 net_relay_fill_row(Table *session, s8 member, s8 *link_count) {
    s8 *links;
    s8 *other;
    s32 i;
    s32 k;
    s32 idx;
    s8 other_index;
    links = session->rows + member * 3;
    for (i = 0; i < 3; i++) {
        if (links[i] == -1) {
            other = links;
            for (other_index = 0; other_index < member; other_index++) {
                other = session->rows + other_index * 3;
                if (other != links) {
                    idx = -1;
                    for (k = 0; k < 3; k++) {
                        if (other[k] == -1) {
                            if (idx == -1) {
                                idx = k;
                            }
                        } else if (other[k] == member) {
                            idx = -1;
                            break;
                        }
                    }
                    if (idx != -1) {
                        links[i] = other_index;
                        other[idx] = member;
                        (*link_count)++;
                        break;
                    }
                }
            }
        }
    }
    return 0;
}

static __inline__ u8 is_odd(s8 n)
{
    return n & 1;
}

/* Link entry n into the table; when it got fewer than two links, free one link of each of two earlier rows and try again. */
s32 net_relay_add_member(Table *session, s8 member)
{
    s8 donors[2];
    s8 *donor_rows[2];
    s8 link_count = 0;
    s32 error;
    s32 links;
    s32 i, j, k;
    s8 *other;

    error = net_relay_fill_row(session, member, &link_count);
    if (error)
        return error;
    if (link_count < 2 && member > 0) {
        if (!is_odd(member)) {
            donors[0] = member / 2;
            donors[1] = member >> 2;
        } else {
            donors[0] = member / 3;
            donors[1] = member / 5;
        }
        donor_rows[0] = session->rows + donors[0] * 3;
        donor_rows[1] = session->rows + donors[1] * 3;
        links = link_count;
        for (i = 0; links < 2 && i < 2; i++) {
            for (j = 0; j < 3; j++) {
                if (donor_rows[i][j] != -1) {
                    other = session->rows + donor_rows[i][j];
                    for (k = 0; k < 3; k++) {
                        if (other[k] == donors[i]) {
                            other[k] = -1;
                            break;
                        }
                    }
                    donor_rows[i][j] = -1;
                    links++;
                    break;
                }
            }
        }
        error = net_relay_fill_row(session, member, &link_count);
        if (error)
            return error;
    }
    return 0;
}
