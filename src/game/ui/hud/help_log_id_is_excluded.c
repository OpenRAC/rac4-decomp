/* cflags: -O2 -G8 @ee29 */
#include "common.h"
#include "names/game.h"
/* Returns 1 when the number is one of a fixed list of ids (9940, 10530 to 10533, 12440 and
   others), else 0. */
int help_log_id_is_excluded(int id)
{
 switch (id) {
 case 9940:
 case 10530: case 10531: case 10532: case 10533:
 case 12440: case 12441:
 case 12444: case 12445: case 12446: case 12447: case 12448: case 12449:
 case 12454: case 12455:
 case 12789: case 12793:
 case 12835: case 12836: case 12837:
 case 13644: case 13645: case 14201: case 14202:
 return 1;
 default: return 0;
 }
}
