#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u32 libc_snprintf(s8 *arg0, u32 arg1, s8 *arg2, ...);
extern s8 mp_channel_type_1_name_format[];
extern s8 mp_channel_type_2_name_format[];
extern s8 mp_channel_type_4_name_format[];
extern s8 mp_channel_type_6_name_format[];

typedef struct {
    s8 name[0x40];
    u8 password;
    u8 pad41[0x1F];
    s32 max_players;
    s32 channel_type;
    s32 filter_low;
    s32 filter_high;
    s32 f70;
    s32 f74;
} MpChannelSettingsInit;

/* Fills channel creation settings: a formatted name, a 0xE0 player limit and filter words chosen
   by channel type (1, 2, 4 or 6); type 1 sets one bit for id `id` - 0x28 in two 32-bit masks.
   Returns the settings. */
MpChannelSettingsInit *mp_channel_settings_init(MpChannelSettingsInit *settings, s32 type, s32 id, s32 extra) {
    settings->max_players = 0xE0;
    settings->password = 0;
    if (type == 1) {
        settings->channel_type = type;
        id -= 0x28;
        if (id < 0x20) {
            settings->filter_high = 0;
            settings->f70 = 0;
            settings->filter_low = (s32)((s64)1 << id);
        } else if (id < 0x40) {
            settings->filter_low = 0;
            settings->f70 = 0;
            settings->filter_high = (s32)((s64)1 << (id - 0x20));
        }
        libc_snprintf(settings->name, 0x40, mp_channel_type_1_name_format, id, extra);
    } else if (type == 2) {
        settings->channel_type = type;
        settings->filter_low = id;
        settings->f70 = 0;
        settings->filter_high = extra;
        libc_snprintf(settings->name, 0x40, mp_channel_type_2_name_format, id, extra);
    } else if (type == 4) {
        settings->channel_type = type;
        settings->filter_low = id;
        settings->filter_high = 0;
        settings->f70 = 0;
        libc_snprintf(settings->name, 0x40, mp_channel_type_4_name_format, id);
    } else if (type == 6) {
        settings->channel_type = type;
        settings->filter_low = 0;
        settings->filter_high = 0;
        settings->f70 = 0;
        libc_snprintf(settings->name, 0x40, mp_channel_type_6_name_format, id);
    }
    settings->f74 = 0x20;
    return settings;
}
