/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* A sound that may be picked: its number and bank, the item it belongs to and when it is allowed. */
typedef struct {
    s32 effect;
    s32 bank;
    s32 item;
    s32 kind;
} Choice;

/* One page of item records and its flags. */
typedef struct {
    u8 items[64][12];
    u8 flags;
    u8 pad301[3];
} Page;

extern s32 D_0024AD20[];
extern s16 D_0024AD4C[];
extern Choice D_003AADF8[];
extern u8 level_progress[];
extern u8 D_0021DE18[4];
s32 D_00221F18 = 0;

extern s32 func_0054AB98(s32 id, s32 *row);
extern s32 rand_below(s32);
extern s32 message_request(s16 effect, s16 a, s16 b, s32 c, f32 x, f32 y, f32 z, f32 w);

static __inline__ s32 bit_of(s32 bits, s32 i) {
    return (bits >> i) & 1;
}
static __inline__ void set_bit(u8 *bits, s32 i) {
    *bits |= 1 << i;
}
static __inline__ s32 is_open(s32 page) {
    return bit_of(((Page *)level_progress)[page].flags, 2);
}
/* Whether the player owns an item. */
static __inline__ s32 is_owned(s32 item) {
    s32 n = -1;
    s32 j = func_0054AB98(item, &n);

    s32 page = (n - 1) % 20;

    return level_progress[j * 12 + page * 0x304 + 9];
}

static __inline__ s32 is_unused(const u8 *bits, s32 i) {
    return !((*bits >> i) & 1);
}
/* Plays a voice line the player qualifies for: first any one-time line (kind 1) not yet used,
   else a random unused one, and stores its index at pvars +0xC. Returns 0 when a line is already
   playing or queued, or none fits. */
s32 func_L01_004BC818(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 list[14];
    s32 count;
    s32 i;
    s32 j;
    s32 chosen;

    if (D_0024AD20[0] == 1) {
        goto none;
    }
    if (D_0024AD4C[0] > 0) {
        return 0;
    }
    for (i = 0; i < 14; i++) {
        if (D_003AADF8[i].kind == 1 && (D_003AADF8[i].item == 0 || is_owned(D_003AADF8[i].item)) && is_unused(&D_0021DE18[2], i)) {
            message_request(D_003AADF8[i].effect, D_003AADF8[i].bank, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            set_bit(&D_0021DE18[2], i);
            *(s32 *)(vars + 0xC) = i;
            return 1;
        }
    }
    count = 0;
    for (j = 0; j < 14; j++) {
        if (!((D_00221F18 >> j) & 1) && (D_003AADF8[j].kind != 2 || is_open(5) || is_open(7)) &&
            (D_003AADF8[j].item == 0 || is_owned(D_003AADF8[j].item))) {
            list[count++] = j;
        }
    }
    if (count <= 0) {
    none:
        return 0;
    }
    {
        s32 pick = rand_below(count);

        if (D_003AADF8[list[pick]].effect != -1) {
            message_request(D_003AADF8[list[pick]].effect, D_003AADF8[list[pick]].bank, 3, (s32)moby, 0.0f, 2.0f, 0.0f, 32.0f);
        }
        chosen = list[pick];
        *(s32 *)(vars + 0xC) = chosen;
        D_00221F18 |= 1 << chosen;
        return 1;
    }
}
