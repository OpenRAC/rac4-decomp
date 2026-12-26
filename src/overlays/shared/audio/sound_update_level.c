/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0x10];
    Vec4 pos;
    u8 state;
    u8 pad21[0x9F];
    vu0_q m[3];
} Owner;

typedef struct {
    u8 pad00[0x18];
    u8 f18;
    u8 flags;
    s16 bank_sound_index;
    s32 bank_index;
} SoundDef;

typedef struct {
    u32 handle;
    SoundDef *info;
    u8 pad08[4];
    s16 vol;
    u8 pad0E[2];
    u8 state;
    u8 pad11[2];
    u8 f13;
    s32 f14;
    s32 f18;
    Owner *owner;
    Vec4 pos;
    vu0_q local_offset;
    s32 f40;
    u8 pad44[0x10];
    u32 flags;
    u8 pad58[2];
    s16 f5A;
    u8 pad5C[0x24];
} SoundVoice;

typedef struct {
    s32 group_volume[6];
    u8 pad18[0x28];
    u8 reverb_type;
    u8 reverb_delay;
    u8 reverb_feedback;
    u8 reverb_dirty;
    s32 f44;
    u8 pad48[0x48];
    s32 bank_handles[0x87];
    s32 reverb_depth;
    u8 pad2B0[0x10];
    SoundVoice ent[52];
    u8 pad1CC0[0x60];
    s32 volume_dirty;
} Sound;

typedef struct {
    s32 x0, x4, x8, xC, x10;
} ReverbSettings;

extern u8 sound_system[];
extern s32 split_screen_layout;
extern s32 D_0022CEE0[];
extern s32 level_speech_stream;
extern f32 frame_delta_seconds;
extern s32 game_state;
extern s32 sound_volume_headroom;
extern u8 mp_players[];

extern s32 snd_dispatch_callbacks(void);
extern void sound_update_group_volumes(void);
extern void sound_stream_update_all(void *, f32);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void snd_queue_command_10(s32, s32, s32, s32);
extern void snd_queue_command_09(s32, s32);
extern void snd_queue_command_60(s32, ReverbSettings *);
extern void fill_words(void *, s32, s32);
extern s32 sound_voice_volume(void *, void *, void *, s32);
extern s32 sound_compute_pan_angle(void *, void *);
extern void snd_queue_command_15(s32);
extern void snd_queue_command_19(s32, void *, void *);
extern void snd_queue_command_21(s32, s32, s32, s32, s32, s32, void *, void *);
extern void snd_queue_command_11(s32, s32, s32, s32, s32, s32, void *, void *);
extern void sound_voice_play_callback();
extern void sound_voice_start_callback();
extern void stream_update(void);
extern void func_00439410(void);
extern void sound_bank_stream_update(void);

#define SND ((Sound *)D_001D2200)

/* Sends the reverb settings of both cores. */
static __inline__ void set_reverb(void) {
    if (SND->group_volume[2] < 5) {
        snd_queue_command_60(0, 0);
        snd_queue_command_60(1, 0);
    } else {
        ReverbSettings r;
        r.x0 = 6;
        r.x4 = 0x3B;
        r.x8 = 0x6666;
        r.xC = 0x8000;
        r.x10 = 0x8000;
        snd_queue_command_60(0, &r);
        r.x0 = 7;
        r.x4 = 0x3B;
        r.x8 = 0x8CCC;
        r.xC = 0x8000;
        r.x10 = 0x8000;
        snd_queue_command_60(1, &r);
    }
}

/* Whether a point is higher than a height. */
static __inline__ s32 is_above(f32 a, Vec4 *v) {
    return a < v->z;
}

/* Frees a sound slot. */
static __inline__ void free_slot(Sound *sound, s32 n) {
    sound->ent[n].owner = 0;
    sound->ent[n].f40 = 0;
    sound->ent[n].state = 0;
}

/* The per-frame sound update: applies pending reverb and group volume changes, moves and
   attenuates every active sound slot for each listener view, then starts, updates or stops the
   voices. Returns 0. The do/while round the height test only decides which registers the place
   of the slot and the counter get. */
/* The per-frame sound update: applies pending reverb and group volume changes, moves and
   attenuates every active sound slot for each listener view, then starts, updates or stops the
   voices. Returns 0. The do/while round the height test only decides which registers the slot's
   place and the counter get. */
s32 sound_update_level(void) {
    f32 zero;
    s32 listener_count;
    s32 is_dimmed;
    s32 view_size;
    s32 i;
    s32 listener, jb, jc, jd, je;
    u8 *p;
    u32 *actions;

    listener_count = split_screen_layout + 1;
    is_dimmed = D_0022CEE0[0];
    view_size = 0x470;
    snd_dispatch_callbacks();
    zero = 0.0f;
    sound_update_group_volumes();
    sound_stream_update_all(&level_speech_stream, frame_delta_seconds);
    if (SND->reverb_dirty & 8) {
        snd_queue_command_50(2, 0, 0, 0, 0);
    } else if (SND->reverb_dirty & 0x13) {
        snd_queue_command_50(2, SND->reverb_type, SND->reverb_depth, SND->reverb_delay, SND->reverb_feedback);
    } else if (SND->reverb_dirty & 4) {
        snd_queue_command_10(2, SND->reverb_depth, 0xC, 3);
    }
    SND->reverb_dirty = 0;
    if (SND->volume_dirty & 2) {
        s32 v = SND->group_volume[1];
        if (is_dimmed) {
            v = v * 3 / 5;
        }
        SND->group_volume[1] = v;
        snd_queue_command_09(1, v);
    }
    if (SND->volume_dirty & 1) {
        snd_queue_command_09(0, SND->group_volume[0]);
    }
    if (SND->volume_dirty & 8) {
        snd_queue_command_09(3, SND->group_volume[3]);
    }
    if (SND->volume_dirty & 0x10) {
        snd_queue_command_09(4, SND->group_volume[4]);
    }
    if (SND->volume_dirty & 4) {
        set_reverb();
        snd_queue_command_09(6, SND->group_volume[2]);
        snd_queue_command_09(7, SND->group_volume[2]);
        snd_queue_command_09(8, SND->group_volume[2]);
    }
    if (SND->volume_dirty & 0x20) {
        snd_queue_command_09(5, SND->group_volume[5]);
    }

    {
    s32 *listener_volumes[8];
    s32 share[4];
    actions = (u32 *)0x70000000;
    p = (u8 *)0x70000000 + 0xD0;
    for (listener = 0; listener < listener_count; listener++) {
        listener_volumes[listener] = (s32 *)p;
        p += 0xD0;
    }
    fill_words((void *)0x70000000, 0, p - (u8 *)0x70000000);

    for (i = 0; i < 52; i++) {
        Owner *owner;
        s32 owner_removed;
        s32 mode;

        if (SND->ent[i].state != 7) {
            if (SND->ent[i].handle == 0) {
                continue;
            }
            if (SND->ent[i].handle == 0xFFFFFFFF) {
                continue;
            }
        }
        owner = SND->ent[i].owner;
        owner_removed = 0;
        if (owner != 0) {
            u8 st = owner->state;
            if (st == 0xFE) {
                goto is_dead;
            }
            if (st == 0xFD) {
            is_dead:
                owner_removed = 1;
            }
        }
        if (owner_removed) {
            SND->ent[i].owner = 0;
        }
        if (SND->ent[i].state == 4 || (SND->ent[i].state != 6 && owner_removed && SND->ent[i].info->f18 != 0)) {
            actions[i] = 0x20;
        } else if (mode = game_state, mode == 0 || mode == 2 || mode == 6 || SND->ent[i].state == 7) {
        if (SND->ent[i].owner != 0 && !(SND->ent[i].flags & 8)) {
            if (SND->ent[i].flags & 0x40) {
                *(vu0_q *)&SND->ent[i].pos = vu0_add_xyz(vu0_turn(SND->ent[i].local_offset, owner->m), *(vu0_q *)&owner->pos);
            } else {
                vu0_q v = *(vu0_q *)&SND->ent[i].pos;
                v = vu0_sub_z(v, vu0_const_x(0x3F800000));
                *(vu0_q *)&SND->ent[i].pos = v;
                v = *(vu0_q *)&SND->ent[i].owner->pos;
                *(vu0_q *)&SND->ent[i].pos = v;
                v = vu0_add_z(v, vu0_const_x(0x3F800000));
                *(vu0_q *)&SND->ent[i].pos = v;
            }
        }
        {
            if (!(SND->ent[i].flags & 0x10)) {
                for (jb = 0; jb < listener_count; jb++) {
                    share[jb] = sound_voice_volume(&SND->ent[i], &SND->ent[i].pos, mp_players + jb * view_size, 1);
                    listener_volumes[jb][i] = share[jb] * SND->ent[i].vol / 1024;
                }
                if (!(SND->ent[i].info->flags & 2)) {
                    actions[i] |= 8;
                }
            } else {
                for (jc = 0; jc < listener_count; jc++) {
                    share[jc] = 0x400;
                    listener_volumes[jc][i] = SND->ent[i].vol;
                }
            }
            if (is_dimmed && !(SND->ent[i].info->flags & 4)) {
                s32 above;

                do {
                    above = (u8)is_above(zero, &SND->ent[i].pos);
                } while (0);
                if (above) {
                    for (jd = 0; jd < listener_count; jd++) {
                        listener_volumes[jd][i] /= 2;
                    }
                }
            }
            actions[i] |= 1;
            {
                s32 audibility_total = 0;
                s32 volume_total = 0;
                for (je = 0; je < listener_count; je++) {
                    audibility_total += share[je];
                    volume_total += listener_volumes[je][i];
                }
                audibility_total = audibility_total > 0x400 - sound_volume_headroom ? 0x400 - sound_volume_headroom : audibility_total;
                volume_total = volume_total > 0x400 - sound_volume_headroom ? 0x400 - sound_volume_headroom : volume_total;
                if (audibility_total < 0x20 && volume_total < 0x20 && (SND->ent[i].flags & 4)) {
                    actions[i] = 0x20;
                }
            }
        }
        } else {
            actions[i] = 0x10;
        }
    }

    for (i = 0; i < 52; i++) {
        u32 f;
        u32 h;
        if (actions[i] == 0) {
            continue;
        }
        h = SND->ent[i].handle;
        SND->ent[i].handle = 0xFFFFFFFF;
        f = actions[i];
        if (f & 0x20) {
            if (SND->ent[i].state == 7) {
                SND->ent[i].owner = 0;
                SND->ent[i].f40 = 0;
                SND->ent[i].state = 0;
                continue;
            }
            snd_queue_command_15(h);
            SND->ent[i].state = 6;
            snd_queue_command_19(h, sound_voice_start_callback, &SND->ent[i]);
            SND->ent[i].f5A = SND->ent[i].f13;
        } else if (f & 0x10) {
            snd_queue_command_19(h, sound_voice_start_callback, &SND->ent[i]);
            SND->ent[i].f5A = SND->ent[i].f13;
        } else {
            s32 f14 = SND->ent[i].f14;
            s32 mode = f14 ? 0x11 : 1;
            s32 f18 = SND->ent[i].f18;
            s32 pan = 0;
            s32 aux = 0;
            s32 sum;
            s32 k;
            SoundDef *info;
            if (f18) {
                aux = f18;
                mode |= 8;
            }
            if (f & 2) {
                mode |= 6;
                pan = sound_compute_pan_angle(&SND->ent[i], &SND->ent[i].pos);
            }
            sum = 0;
            for (k = 0; k < listener_count; k++) {
                sum += listener_volumes[k][i];
            }
            sum = sum > 0x400 - sound_volume_headroom ? 0x400 - sound_volume_headroom : sum;
            if (SND->ent[i].state != 7) {
                snd_queue_command_21(h, mode, sum, pan, aux, f14, sound_voice_start_callback, &SND->ent[i]);
                SND->ent[i].f5A = SND->ent[i].f13;
            } else {
                info = SND->ent[i].info;
                if (info == 0 || SND->bank_handles[info->bank_index] == -1 || SND->bank_handles[info->bank_index] == 0) {
                    free_slot(SND, i);
                } else {
                    SND->ent[i].state = 1;
                    snd_queue_command_11(SND->bank_handles[info->bank_index], info->bank_sound_index, sum, pan, aux, f14, sound_voice_play_callback, &SND->ent[i]);
                }
            }
        }
    }
    }
    stream_update();
    func_00439410();
    sound_bank_stream_update();
    snd_dispatch_callbacks();
    SND->f44 = 0;
    return 0;
}
