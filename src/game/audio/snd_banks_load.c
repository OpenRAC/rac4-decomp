#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void snd_queue_command_08(void);
extern void snd_bank_load_wait(const void *request, s32 *result, u32 destination, u32 size);
extern u8 sound_system[];
extern u8 *level_pack_buffer[];
extern s32 snd_bank_handles[];
extern s32 snd_bank_index_by_id[];
extern s32 transition_sound_handles[];

/* Loads a list of banks, probably sound banks, into consecutive addresses from 0x5040 and
   records each one's handle. With no list it loads the first count banks. */
void snd_banks_load(s32 bank_count, s32 *bank_ids)
{
    s32 order[16];
    u8 *base = level_pack_buffer[0];
    u8 *data = base + *(s32 *)(base + 8);
    s32 i;
    u32 address;
    s32 *offsets;
    u8 *entries;
    u8 *hdr;

    for (i = 15; i >= 0; i--) {
        snd_bank_index_by_id[15 - i] = -1;
        transition_sound_handles[15 - i] = -1;
    }
    if (bank_ids == 0) {
        for (i = 0; i < bank_count; i++) {
            order[i] = i;
        }
        bank_ids = order;
    }
    address = 0x5040;
    hdr = sound_system;
    *(u32 *)(hdr + 0x29C) = 0xFFFFFFFF;
    i = 0;
    if (bank_count > 0) {
    offsets = (s32 *)(base + 0xB4);
    entries = data + 0x18;
    do {
        s32 bank_id = bank_ids[i];
        s32 off;
        s32 size;
        s32 o4;
        snd_bank_index_by_id[bank_id] = i;
        o4 = bank_id * 4;
        off = *(s32 *)((u8 *)offsets + o4);
        size = *(s32 *)(entries + off + 0x2C);
        snd_bank_load_wait(data + off, &snd_bank_handles[i], address, size);
        address += size;
        i++;
    } while (i < bank_count);
    }
    snd_queue_command_08();
}
