#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 client_index;
    u32 f4;
} HeroClient;

typedef struct {
    u8 pad0[0x25CC];
    s32 hero_state;
    u8 pad25D0[0x958];
    HeroClient *client;
} Hero;

typedef struct {
    u8 v;
} Type3;

extern Hero *hero_list_short[];

static inline u8 is_valid(Hero *obj) {
    Type3 ret;
    ret.v = 0;
    if (obj->hero_state != 0x9B && obj->client != 0) {
        ret.v = obj->client->f4 != 0;
    }
    return ret.v;
}

/* Picks the client that decides a guber's controller: counts the heroes with a client, takes the
   one at the guber's UID hash modulo that count, and returns its client number. */
s32 guber_type7_elect_client(u32 *uid) {
    u32 value;
    u32 hash;
    u32 total;
    u32 pick;
    s32 found;
    s32 i;

    value = *uid;
    found = -1;
    total = 0;
    hash = value & 0xFFF;
    if ((value & 0xF0000000) != 0xF0000000) {
        hash += value >> 28;
    }

    for (i = 0; i < 10; i++) {
        if (hero_list_short[i] != 0) {
            total += is_valid(hero_list_short[i]);
        }
    }

    pick = hash % total;

    for (i = 0; i < 10; i++) {
        if (hero_list_short[i] != 0 && is_valid(hero_list_short[i])) {
            found++;
            if (found == (s32)pick) {
                break;
            }
        }
    }

    return hero_list_short[i]->client->client_index;
}
