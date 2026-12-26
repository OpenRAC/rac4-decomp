/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct { u8 pad[5]; u8 f5, f6, f7; } ClockRecord;
extern void scf_sub_day(ClockRecord *);
/* Decrement the counter and reset it when it reaches zero. */
void scf_sub_hour(unsigned char *p)
{
 if (p[3] == 0) { p[3] = 23; scf_sub_day((ClockRecord *)p); } else p[3]--;
}
