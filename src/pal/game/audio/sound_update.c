/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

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
    u8 pad00[0x190];
    vu0_q speed;
} Watcher;

typedef struct {
    u8 pad00[0x18];
    u8 f18;
    u8 f19;
    s16 f1A;
    s32 f1C;
} Def;

typedef struct {
    u32 handle;
    Def *info;
    u8 pad08[4];
    s16 vol;
    u16 probe_at;
    u8 state;
    u8 pad11[2];
    u8 f13;
    s32 f14;
    s32 f18;
    Owner *owner;
    Vec4 pos;
    vu0_q local_offset;
    s32 f40;
    u8 pad44[0xC];
    s32 delay;
    u32 flags;
    u8 pad58[2];
    s16 f5A;
    u8 heard[36];
} Slot;

typedef struct {
    s32 group_volume[6];
    u8 pad18[0x28];
    u8 reverb_type;
    u8 reverb_delay;
    u8 reverb_feedback;
    u8 reverb_dirty;
    s32 f44;
    s32 track_at;
    u8 pad4C[4];
    vu0_q track[4];
    s32 bank_handles[0x84];
    s32 probed_level;
    s16 duck_state;
    s16 duck_time;
    s32 f2A8;
    s32 reverb_depth;
    u8 pad2B0[0x10];
    Slot ent[52];
    vu0_q probes[6];
    s32 volume_dirty;
} Sound;

typedef struct {
    s32 x0, x4, x8, xC, x10;
} ReverbSettings;

typedef struct {
    u8 pad000[0x2E0];
    f32 f2E0;
} Hero;

extern u8 sound_system[];
extern s32 is_online_game;
extern s32 D_0022A1E0[];
extern Hero *hero_list[];
extern s32 D_002215D0;
extern f32 frame_delta_seconds;
extern s32 current_level;
extern s32 game_state;
extern u8 D_0021EE98;
extern s32 game_frame_count;
extern s32 sound_fade_request;
extern vu0_q camera_position[];
extern vu0_q sound_zero_velocity[];

extern s32 snd_dispatch_callbacks(void);
extern void sound_update_group_volumes(void);
extern void sound_stream_update_all(void *, f32);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void snd_queue_command_10(s32, s32, s32, s32);
extern void sound_random_probe_point(void *, s32);
extern s32 sound_trace_occlusion(void *, void *, s32);
extern void *local_hero_get_pal(s32);
extern void snd_queue_command_09(s32, s32);
extern void snd_queue_command_60(s32, ReverbSettings *);
extern void fill_words(void *, s32, s32);
extern s32 timer_tick_pal(void *);
extern s32 sound_voice_volume(void *, void *, void *, s32);
extern s32 sound_compute_pan_angle(void *, void *);
extern s32 fast_count_chars(void *, s32);
extern s32 snd_scale_pitch(s32);
extern void snd_queue_command_15(s32);
extern void snd_queue_command_19(s32, void *, void *);
extern void snd_queue_command_21_pal(s32, s32, s32, s32, s32, s32, void *, void *);
extern void snd_queue_command_11(s32, s32, s32, s32, s32, s32, void *, void *);
extern void sound_voice_play_callback();
extern void sound_voice_start_callback();
extern void stream_update(void);
extern void func_00439A08(void);
extern void sound_bank_stream_update(void);

#define SND ((Sound *)D_001D2280)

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

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ s32 is_less(f32 a, f32 b) {
    return a < b;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

static __inline__ s32 is_above(f32 a, const Vec4 *b) {
    return a < b->z;
}

static __inline__ void start_duck(s32 state) {
    SND->duck_state = state;
    SND->duck_time = 25;
}

static __inline__ vu0_q minus(vu0_q a, vu0_q b) {
    return vu0_sub_xyz(a, b);
}

static __inline__ vu0_q plus(vu0_q a, vu0_q b) {
    return vu0_add_xyz(a, b);
}

static __inline__ s32 has_flag(const Slot *slot, u32 flag) {
    return (slot->flags & flag) != 0;
}

static __inline__ u8 slot_state(const Slot *slot) {
    return slot->state;
}

static __inline__ u8 slot_traits(const Slot *slot) {
    return slot->info->f19;
}

static __inline__ s16 slot_volume(const Slot *slot) {
    return slot->vol;
}

static __inline__ u8 slot_kind(const Slot *slot) {
    return slot->info->f18;
}

static __inline__ u8 owner_state(const Owner *owner) {
    return owner->state;
}

static __inline__ u8 is_waiting(void) {
    u8 waiting = 0;

    if (current_level == 0 || current_level >= 40) {
        waiting = 1;
    }
    return waiting;
}

static __inline__ u8 low_flags(const Slot *slot) {
    return slot->flags;
}

/* Bit 0 of the flags is clear. */
static __inline__ u8 is_heard(const Slot *slot) {
    u8 flags = low_flags(slot);

    return (flags ^ 1) & 1;
}

/* The per-frame sound update. */
s32 sound_update(void) {
    f32 height;
    vu0_q probe;
    vu0_q away;
    f32 speed;
    s32 n;
    s32 i;
    s32 dim;
    vu0_q drift;
    Watcher *watcher;
    Slot *ents;

    dim = 0;
    if (is_online_game != 1) {
        s32 on = 0;

        if (D_0022A1E0[0] != 0) {
            on = 1;
        }
        dim = on;
    }
    height = 0.0f;
    if (dim) {
        height = hero_list[0]->f2E0;
    }
    snd_dispatch_callbacks();
    sound_update_group_volumes();
    sound_stream_update_all(&D_002215D0, frame_delta_seconds);
    ents = SND->ent;
    if (SND->reverb_dirty & 8) {
        snd_queue_command_50(2, 0, 0, 0, 0);
    } else if (SND->reverb_dirty & 0x13) {
        snd_queue_command_50(2, SND->reverb_type, SND->reverb_depth, SND->reverb_delay, SND->reverb_feedback);
    } else if (SND->reverb_dirty & 4) {
        snd_queue_command_10(2, SND->reverb_depth, 0xC, 3);
    }
    SND->reverb_dirty = 0;
    if (!(is_online_game && is_waiting()) && (game_state == 0 || game_state == 2) && !D_0021EE98) {
        sound_random_probe_point(&probe, 0);
    }

    SND->track_at = (SND->track_at + 1) % 4;
    SND->track[SND->track_at] = camera_position[0];
    drift = vu0_zero_q();
    n = 0;
    speed = 0.0f;
    watcher = local_hero_get_pal(0);
    if (watcher != 0) {
        speed = length(watcher->speed);
    }
    {
        s32 at = SND->track_at;
        s32 before = (at + 3) % 4;

        while (before != SND->track_at) {
            vu0_q then = SND->track[before];
            vu0_q step = vu0_sub_xyz(SND->track[at], then);

            if (!(u8)is_less(length(step), speed + 1.2f)) {
                break;
            }
            drift = vu0_add_xyz(drift, step);
            n++;
            at = before;
            before = (at + 3) % 4;
        }
    }
    if (n > 1) {
        drift = vu0_scale_here(drift, vu0_float_x(1.0f / n));
    }

    if (sound_fade_request != 0 || SND->duck_state > 0) {
        f32 volume = SND->group_volume[0];
        f32 div = 1.0f;
        s32 v;

        if (sound_fade_request == 0) {
            if (SND->duck_state == 2) {
                start_duck(3);
            }
        } else if (SND->duck_state == 0) {
            if (sound_fade_request == 2) {
                SND->duck_state = 2;
            } else {
                start_duck(1);
            }
        }
        SND->duck_time--;
        switch (SND->duck_state) {
        case 3:
            div = SND->duck_time / 25.0f * 3.0f + 1.0f;
            if (SND->duck_time <= 0) {
                SND->duck_state = 0;
            }
            break;
        case 1:
            div = (1.0f - SND->duck_time / 25.0f) * 3.0f + 1.0f;
            if (SND->duck_time <= 0) {
                SND->duck_state = 2;
            }
            break;
        case 2:
            div = 4.0f;
            break;
        }
        volume /= div;
        v = volume;
        snd_queue_command_09(0, v);
        snd_queue_command_09(3, v);
    } else if (game_state == 2) {
        SND->group_volume[1] = 0;
        snd_queue_command_09(1, 0);
        SND->group_volume[0] >>= 1;
        snd_queue_command_09(0, SND->group_volume[0]);
        SND->group_volume[3] >>= 1;
        snd_queue_command_09(3, SND->group_volume[3]);
    } else {
        if (SND->volume_dirty & 2) {
            s32 v = SND->group_volume[1];
            if (dim) {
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
    }
    if (SND->volume_dirty & 0x10) {
        snd_queue_command_09(4, SND->group_volume[4]);
    }
    if (SND->volume_dirty & 4) {
        set_reverb();
        snd_queue_command_09(7, SND->group_volume[2]);
        snd_queue_command_09(6, SND->group_volume[2]);
        snd_queue_command_09(8, SND->group_volume[2]);
    }
    if (SND->volume_dirty & 0x20) {
        snd_queue_command_09(5, SND->group_volume[5]);
    }

    {
        u32 actions[52];
        s32 volumes[52];
        f32 toward[52];

        fill_words(actions, 0, sizeof(actions));
        fill_words(volumes, 0, sizeof(volumes));
        fill_words(toward, 0, sizeof(toward));

        for (i = 0; i < 52; i++) {
            Owner *obj;
            s32 owner_gone;
            s32 mode;
            const vu0_q *eye = camera_position;

            if (slot_state(&ents[i]) != 7) {
                if (ents[i].handle == 0) {
                    continue;
                }
                if (ents[i].handle == 0xFFFFFFFF) {
                    continue;
                }
            }
            obj = ents[i].owner;
            owner_gone = 0;
            if (obj != 0 && (owner_state(obj) == 0xFE || owner_state(obj) == 0xFD)) {
                owner_gone = 1;
            }
            if (owner_gone) {
                ents[i].owner = 0;
            }
            if (!timer_tick_pal(&ents[i].delay)) {
                continue;
            }
            if (slot_state(&ents[i]) == 4 || (slot_state(&ents[i]) != 6 && owner_gone && slot_kind(&ents[i]) != 0)) {
                actions[i] = 0x20;
            } else if (mode = game_state, mode == 0 || mode == 2 || mode == 6 || mode == 4 || mode == 9 || slot_state(&ents[i]) == 7) {
                vu0_q moved, rel, way, at;
                s32 heard;

                if (ents[i].flags & 0x100) {
                    *(vu0_q *)&ents[i].pos = *eye;
                }
                if (ents[i].owner != 0 && !(has_flag(&ents[i], 8))) {
                    if (has_flag(&ents[i], 0x40)) {
                        vu0_q x = plus(vu0_turn(ents[i].local_offset, obj->m), *(vu0_q *)&obj->pos);
                        moved = minus(x, *(vu0_q *)&ents[i].pos);
                        *(vu0_q *)&ents[i].pos = x;
                    } else {
                        vu0_q v = *(vu0_q *)&ents[i].pos;
                        v = vu0_sub_z(v, vu0_const_x(0x3F800000));
                        *(vu0_q *)&ents[i].pos = v;
                        moved = minus(*(vu0_q *)&ents[i].owner->pos, v);
                        v = *(vu0_q *)&ents[i].owner->pos;
                        *(vu0_q *)&ents[i].pos = v;
                        v = vu0_add_z(v, vu0_const_x(0x3F800000));
                        *(vu0_q *)&ents[i].pos = v;
                    }
                } else {
                    moved = sound_zero_velocity[0];
                }
                at = *(vu0_q *)&ents[i].pos;
                way = *eye;
                way = minus(way, at);
                rel = minus(moved, drift);
                away = way;
                vu0_normalize(&away);
                way = away;
                toward[i] = dot(way, rel);
                if (!(has_flag(&ents[i], 0x10))) {
                    heard = sound_voice_volume(&ents[i], &ents[i].pos, 0, 0);
                    volumes[i] = heard * slot_volume(&ents[i]) / 1024;
                    if (!(slot_traits(&ents[i]) & 2)) {
                        actions[i] |= 8;
                    }
                } else {
                    heard = 0x400;
                    volumes[i] = slot_volume(&ents[i]);
                    if (has_flag(&ents[i], 0x200)) {
                        actions[i] |= 8;
                    }
                }
                if (dim && !(slot_traits(&ents[i]) & 4) && (u8)is_above(height, &ents[i].pos)) {
                    volumes[i] /= 2;
                }
                actions[i] |= 1;
                if (heard < 0x20 && volumes[i] < 0x20 && (has_flag(&ents[i], 4))) {
                    actions[i] = 0x20;
                } else if (is_heard(&ents[i])) {
                    actions[i] |= 2;
                    if (!(has_flag(&ents[i], 0x20)) && !(slot_traits(&ents[i]) & 0x10)) {
                        actions[i] |= 4;
                    }
                }
            } else {
                actions[i] = 0x10;
            }
        }

        for (i = 0; i < 52; i++) {
            if (is_online_game != 1 && (actions[i] & 8)) {
                if (ents[i].state == 7) {
                    s32 blocked;

                    if ((game_state == 0 || game_state == 2) && !D_0021EE98) {
                        s32 j, k, m;

                        blocked = 0;
                        if (game_frame_count != SND->probed_level) {
                            for (j = 0; j < 6; j++) {
                                sound_random_probe_point(&SND->probes[j], 0);
                            }
                            SND->probed_level = game_frame_count;
                        }
                        for (k = 0, j = 0; k < 36; j++, k += 6) {
                            ents[i].heard[k] = sound_trace_occlusion(&ents[i], &SND->probes[j], 0);
                            for (m = 1; m < 6; m++) {
                                ents[i].heard[k + m] = ents[i].heard[k];
                            }
                            if (ents[i].heard[k]) {
                                blocked += 6;
                            }
                        }
                        if (blocked >= 36) {
                            volumes[i] = 0;
                        } else if (blocked >= 19) {
                            volumes[i] = (36 - blocked) * volumes[i] / 18;
                        }
                    }
                } else {
                    s32 blocked;

                    if ((game_state == 0 || game_state == 2) && !D_0021EE98) {
                        s32 turn;

                        ents[i].probe_at = (ents[i].probe_at + 1) % 36;
                        turn = (i ^ game_frame_count) & 1;
                        if (!(ents[i].flags & 4)) {
                            turn = (i & 3) == (game_frame_count & 3);
                        }
                        if (turn) {
                            ents[i].heard[ents[i].probe_at] = sound_trace_occlusion(&ents[i], &probe, 0);
                        } else {
                            ents[i].heard[ents[i].probe_at] = ents[i].heard[(ents[i].probe_at + 35) % 36];
                        }
                    }
                    blocked = fast_count_chars(ents[i].heard, 36);
                    if (blocked >= 36) {
                        volumes[i] = 0;
                    } else if (blocked >= 19) {
                        volumes[i] = (36 - blocked) * volumes[i] / 18;
                    }
                }
            }
        }

        for (i = 0; i < 52; i++) {
            u32 f;
            u32 h;
            if (actions[i] == 0) {
                continue;
            }
            h = ents[i].handle;
            ents[i].handle = 0xFFFFFFFF;
            f = actions[i];
            if (f & 0x20) {
                if (ents[i].state == 7) {
                    ents[i].owner = 0;
                    ents[i].f40 = 0;
                    ents[i].state = 0;
                    continue;
                }
                snd_queue_command_15(h);
                ents[i].state = 6;
                snd_queue_command_19(h, sound_voice_start_callback, &SND->ent[i]);
                SND->ent[i].f5A = SND->ent[i].f13;
            } else if (f & 0x10) {
                snd_queue_command_19(h, sound_voice_start_callback, &SND->ent[i]);
                SND->ent[i].f5A = SND->ent[i].f13;
            } else {
                s32 pan = 0;
                s32 aux = 0;
                s32 f14 = ents[i].f14;
                s32 mode = 1;
                s32 f18;
                Def *info;

                if ((f & 2) && !(ents[i].flags & 0x100)) {
                    pan = sound_compute_pan_angle(&ents[i], &ents[i].pos);
                    mode |= 6;
                }
                if (actions[i] & 4) {
                    f32 pitch = toward[i];

                    mode |= 8;
                    if (ents[i].flags & 2) {
                        pitch *= 500.0f;
                    } else {
                        pitch *= 300.0f;
                    }
                    aux = snd_scale_pitch(pitch);
                }
                if (f14) {
                    mode |= 0x10;
                }
                f18 = ents[i].f18;
                if (f18) {
                    aux += f18;
                    mode |= 8;
                }
                if (dim && !(ents[i].info->f19 & 8)) {
                    mode |= 8;
                    aux -= 0x5F4;
                }
                if (ents[i].state != 7) {
                    snd_queue_command_21_pal(h, mode, volumes[i] > 0x400 ? 0x400 : volumes[i], pan, aux, f14, sound_voice_start_callback, &SND->ent[i]);
                    SND->ent[i].f5A = SND->ent[i].f13;
                } else {
                    info = ents[i].info;
                    if (info == 0 || SND->bank_handles[info->f1C] == -1 || SND->bank_handles[info->f1C] == 0) {
                        ents[i].owner = 0;
                        ents[i].f40 = 0;
                        ents[i].state = 0;
                    } else {
                        ents[i].state = 1;
                        snd_queue_command_11(SND->bank_handles[info->f1C], info->f1A, volumes[i] > 0x400 ? 0x400 : volumes[i], pan, aux, f14, sound_voice_play_callback, &SND->ent[i]);
                    }
                }
            }
        }
    }
    stream_update();
    func_00439A08();
    sound_bank_stream_update();
    snd_dispatch_callbacks();
    SND->f44 = 0;
    SND->volume_dirty = 0;
    return 0;
}
