/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u16 v; char _p2[6]; } RecordFieldEntry;
typedef struct { char _p0[8]; u16 n; char _pa[2]; RecordFieldEntry e[32]; } RecordFieldList;
/* Returns the field id of the i-th record, or 0xFFFF when out of range. */
u16 net_record_get_id(RecordFieldList *record, u16 i) {
    if (record == 0) {
        return 0xFFFF;
    }
    if (i >= 0x20) {
        return 0xFFFF;
    }
    if (i >= record->n) {
        return 0xFFFF;
    }
    return record->e[i].v;
}
