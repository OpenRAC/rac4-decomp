/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004F6420. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern signed char des_key_shift_flags[16];
extern u32 des_key_schedule_tables[8][64];

#define PERM_OP(a,b,t,n,m) ((t)=((((a)>>(n))^(b))&(m)),\
	(b)^=(t),\
	(a)^=((t)<<(n)))
#define HPERM_OP(a,t,n,m) ((t)=((((a)<<(16-(n)))^(a))&(m)),\
	(a)=(a)^(t)^(t>>(16-(n))))

/* Builds the 16 DES round-key pairs (32 words) at ks from the 8-byte key. */
void des_set_key_schedule(void *schedule, void *key)
{
    u32 *k = schedule;
    u32 *in = key;
    u32 c, d, t, s;
    s32 i;

    c = in[0];
    d = in[1];

    PERM_OP(d, c, t, 4, 0x0f0f0f0fL);
    HPERM_OP(c, t, -2, 0xcccc0000L);
    HPERM_OP(d, t, -2, 0xcccc0000L);
    PERM_OP(d, c, t, 1, 0x55555555L);
    PERM_OP(c, d, t, 8, 0x00ff00ffL);
    PERM_OP(d, c, t, 1, 0x55555555L);
    d = (((d & 0x000000ffL) << 16L) | (d & 0x0000ff00L) |
         ((d & 0x00ff0000L) >> 16L) | ((c & 0xf0000000L) >> 4L));
    c &= 0x0fffffffL;

    for (i = 0; i < 16; i++) {
        if (des_key_shift_flags[i]) {
            c = ((c >> 2) | (c << 26)); d = ((d >> 2) | (d << 26));
        } else {
            c = ((c >> 1) | (c << 27)); d = ((d >> 1) | (d << 27));
        }
        c &= 0x0fffffff;
        d &= 0x0fffffff;
        s = des_key_schedule_tables[0][(c) & 0x3f] |
            des_key_schedule_tables[1][((c >> 6) & 0x03) | ((c >> 7) & 0x3c)] |
            des_key_schedule_tables[2][((c >> 13) & 0x0f) | ((c >> 14) & 0x30)] |
            des_key_schedule_tables[3][((c >> 20) & 0x01) | ((c >> 21) & 0x06) | ((c >> 22) & 0x38)];
        t = des_key_schedule_tables[4][(d) & 0x3f] |
            des_key_schedule_tables[5][((d >> 7) & 0x03) | ((d >> 8) & 0x3c)] |
            des_key_schedule_tables[6][(d >> 15) & 0x3f] |
            des_key_schedule_tables[7][((d >> 21) & 0x0f) | ((d >> 22) & 0x30)];
        *(k++) = (t << 16) | (s & 0x0000ffff);
        s = (s >> 16) | (t & 0xffff0000);
        s = (s << 4) | (s >> 28);
        *(k++) = s;
    }
}
