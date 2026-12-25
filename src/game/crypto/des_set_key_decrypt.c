/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 a, b; } P;
void des_set_key_schedule(P *);
/* Builds a DES decryption key schedule: makes the encryption schedule, then reverses the order
   of its 16 round-key pairs. */
void des_set_key_decrypt(P *schedule) {
    P *last;
    des_set_key_schedule(schedule);
    for (last = schedule + 15; schedule < last; schedule++, last--) {
        s32 t = schedule->a;
        schedule->a = last->a;
        last->a = t;
        t = schedule->b;
        schedule->b = last->b;
        last->b = t;
    }
}
