/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *dme_free_slot(void *);
extern u8 net_client_records_short[];

/* Frees the client record table itself. */
void *net_client_table_free(void)
{
    return dme_free_slot(net_client_records_short);
}
