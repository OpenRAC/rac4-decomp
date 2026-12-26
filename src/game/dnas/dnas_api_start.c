/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct {
    u32 seconds;
    u32 microseconds;
} DmeTime;
extern s32 dnas_service_start(DmeTime *, u32 *);

/* Passes its arguments on to the service start and returns its status. */
s32 dnas_api_start(DmeTime *start, u32 *out)
{
    return dnas_service_start(start, out);
}
