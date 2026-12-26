/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x18];
    u8 loops;
    u8 flags;
    s16 s1A;
    s32 s1C;
} SoundDef;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;                  /* 0x10 */
    u8 state;                   /* 0x20 */
    u8 pad21[0xC0 - 0x21];
    vu0_q mtx[3];               /* 0xC0 */
} SoundMoby;

typedef struct {
    u32 handle;                 /* 0x00 */
    SoundDef *info;             /* 0x04 */
    s32 pad08;
    s16 vol;                    /* 0x0C */
    u16 occ_index;              /* 0x0E */
    u8 state;                   /* 0x10 */
    u8 pad11[2];
    u8 serial;                  /* 0x13 */
    s32 s14;                    /* 0x14 */
    s32 s18;                    /* 0x18 */
    SoundMoby *moby;            /* 0x1C */
    vu0_q pos;                  /* 0x20 */
    vu0_q offs;                 /* 0x30 */
    s32 s40;                    /* 0x40 */
    u8 pad44[0xC];
    s32 timer;                  /* 0x50 */
    s32 flags;                  /* 0x54 */
    s16 s58;                    /* 0x58 */
    s16 s5A;                    /* 0x5A */
    u8 occ_history[36];         /* 0x5C */
} SoundSlot;

typedef struct {
    s32 vol[8];                 /* 0x00 */
    s32 prev[8];                /* 0x20 */
    u8 b40, b41, b42, reverb_flags;      /* 0x40 */
    s32 s44;                    /* 0x44 */
    s32 ring_i;                 /* 0x48 */
    s32 pad4C;
    vu0_q ring[4];              /* 0x50 */
    s32 tbl90[132];             /* 0x90 */
    s32 sA8;                    /* 0x2A0 */
    s16 sAC;                    /* 0x2A4 */
    s16 sAE;                    /* 0x2A6 */
    s32 pad2A8;
    s32 sB4;                    /* 0x2AC */
    u8 pad2B0[0x10];
    SoundSlot slots[52];        /* 0x2C0 */
    vu0_q vecs[6];              /* 0x1CC0 */
    s32 update_flags;           /* 0x1D20 */
} SoundState;

typedef struct {
    u8 pad0[0x190];
    vu0_q velocity;             /* 0x190 */
} Hero;

typedef struct {
    s32 x0, x4, x8, xC, x10;
} ReverbSettings;

extern SoundState sound_system;
extern SoundSlot sound_voices_full[];
extern vu0_q camera_position;
extern vu0_q sound_zero_velocity;
extern s32 D_002214D0;
extern s32 is_online_game;
extern s32 D_0022A0E0[];
extern u8 *hero_list[];
extern f32 frame_delta_seconds;
extern s32 current_level;
extern s32 game_state;
extern u8 D_0021EE18;
extern s32 sound_fade_request;
extern s32 game_frame_count;

extern s32 snd_dispatch_callbacks(void);
extern void sound_update_group_volumes(void);
extern void sound_stream_update_all(void *, f32);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern s32 snd_queue_command_10(s32, s32, s32, s32);
extern void sound_random_probe_point(vu0_q *, vu0_q *);
extern Hero *local_hero_get(s32);
extern void snd_queue_command_09(s32, s32);
extern void snd_queue_command_60(s32, ReverbSettings *);
extern void fill_words(void *, s32, s32);
extern s32 timer_tick(s32 *);
extern s32 sound_voice_volume(SoundSlot *, vu0_q *, vu0_q *, s32);
extern s32 sound_trace_occlusion(SoundSlot *, vu0_q *, vu0_q *);
extern s32 sound_compute_pan_angle(SoundSlot *, vu0_q *);
extern s32 fast_count_chars(u8 *, s32);
extern void snd_queue_command_15(s32);
extern void snd_queue_command_19(s32, void *, void *);
extern s32 snd_scale_pitch(s32);
extern void snd_queue_command_21(s32, s32, s32, s32, s32, s32, void *, void *);
extern void snd_queue_command_11(s32, s32, s32, s32, s32, s32, void *, void *);
extern void sound_voice_start_callback(s32, s64);
extern void sound_voice_play_callback(s32, s64);
extern void stream_update(void);
extern void func_00439410(void);
extern void sound_bank_stream_update(void);

static __inline__ s32 is_less(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

/* The root of a squared length. */
static __inline__ f32 sqrt_len(vu0_q sum) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(sum, saved);

    return vu0_read_x(root);
}

static __inline__ void copy(vu0_q *d, vu0_q *a) {
    *d = *a;
}

static __inline__ void turn(vu0_q *d, vu0_q *a, vu0_q *m) {
    *d = vu0_turn(*a, m);
}

static __inline__ void add_ab(vu0_q *d, vu0_q *a, vu0_q *b) {
    *d = vu0_add_xyz(*a, *b);
}

static __inline__ void lower_one(vu0_q *d) {
    *d = vu0_sub_z(*d, vu0_lit_x(1.0f));
}

static __inline__ void raise_one(vu0_q *d) {
    *d = vu0_add_z(*d, vu0_lit_x(1.0f));
}

static __inline__ void sub_ab(vu0_q *d, vu0_q *a, vu0_q *b) {
    *d = vu0_sub_xyz(*a, *b);
}

static __inline__ vu0_q div_by(vu0_q v, f32 f) {
    return vu0_scale_here(v, vu0_float_here(1.0f / f));
}

static __inline__ vu0_q sum3(vu0_q v) {
    vu0_q ones = vu0_ones();
    s32 acc;

    return vu0_sum_acc(v, ones, acc);
}

static __inline__ vu0_q sum4(vu0_q a, vu0_q b) {
    vu0_q v = vu0_mul(a, b);
    vu0_q ones = vu0_ones();
    s32 acc;

    return vu0_sum_acc(v, ones, acc);
}

static __inline__ f32 dot_xyz(vu0_q a, vu0_q b) {
    vu0_q part[1], saved = sum4(a, b);
    part[0] = saved;
    return vu0_read_x(saved);
}

static __inline__ void reverb(s32 core, s32 a, s32 b, s32 c, s32 d, s32 e) {
    ReverbSettings r;
    r.x0 = a;
    r.x4 = b;
    r.x8 = c;
    r.xC = d;
    r.x10 = e;
    snd_queue_command_60(core, &r);
}

static __inline__ s32 is_wet(void) {
    if (D_0022A0E0[0] != 0) {
        return 1;
    }
    return 0;
}

static __inline__ s64 level_muted(void) {
    s32 muted = 0;
    if (current_level == 0 || current_level >= 0x28) {
        muted = 1;
    }
    return muted;
}

/* Whether a flag of the word is set. */
static __inline__ s32 has_flag(s32 flags, s32 bit) {
    s32 on = (flags & bit) != 0;
    return (u8)on;
}

/* Per-frame sound update: sets reverb and group volumes, estimates the listener velocity, then
   updates each of the 52 voices' position, volume, occlusion and pitch and sends the commands to
   the driver. */
s32 sound_update(void) {
    vu0_q probe;
    vu0_q to_listener;
    s32 i;
    s32 underwater = 0;
    vu0_q velocity;
    f32 water;
    SoundSlot *slots;

    if (is_online_game != 1) {
        underwater = is_wet();
    }
    water = 0.0f;
    if (underwater) {
        water = *(f32 *)(hero_list[0] + 0x2E0);
    }
    slots = sound_system.slots;
    snd_dispatch_callbacks();
    sound_update_group_volumes();
    sound_stream_update_all(&D_002214D0, frame_delta_seconds);
    {
        u8 reverb_flags = sound_system.reverb_flags;
        if (reverb_flags & 8) {
            snd_queue_command_50(2, 0, 0, 0, 0);
        } else if (reverb_flags & 0x13) {
            snd_queue_command_50(2, sound_system.b40, sound_system.sB4, sound_system.b41, sound_system.b42);
        } else if (reverb_flags & 4) {
            snd_queue_command_10(2, sound_system.sB4, 0xC, 3);
        }
    }
    sound_system.reverb_flags = 0;
    if (!(is_online_game != 0 && level_muted()) && (game_state == 0 || game_state == 2) && D_0021EE18 == 0) {
        sound_random_probe_point(&probe, 0);
    }
    {
        s32 j, k, n, h;
        f32 base;
        Hero *hero;
        vu0_q delta;
        n = 0;
        velocity = 0;
        h = sound_system.ring_i + 1;
        h %= 4;
        sound_system.ring_i = h;
        sound_system.ring[h] = camera_position;
        base = 0.0f;
        hero = local_hero_get(0);
        if (hero != 0) {
            base = sqrt_len(vu0_dot_xyz(hero->velocity, hero->velocity));
        }
        j = sound_system.ring_i;
        k = (j + 3) % 4;
        while (k != sound_system.ring_i) {
            f32 len;
            vu0_q from = sound_system.ring[k];
            delta = vu0_sub_xyz(sound_system.ring[j], from);
            len = sqrt_len(sum3(vu0_square(delta)));
            if (!is_less(len, base + 1.0f)) {
                break;
            }
            j = k;
            velocity = vu0_add_xyz(velocity, delta);
            k = (j + 3) % 4;
            n++;
        }
        if (n >= 2) {
            velocity = div_by(velocity, n);
        }
    }
    if (sound_fade_request != 0 || sound_system.sAC > 0) {
        f32 div = 1.0f;
        f32 v = sound_system.vol[0];
        s32 r;
        if (sound_fade_request == 0) {
            if (sound_system.sAC == 2) {
                sound_system.sAC = 3;
                sound_system.sAE = 30;
            }
        } else if (sound_system.sAC == 0) {
            if (sound_fade_request == 2) {
                sound_system.sAC = 2;
            } else {
                sound_system.sAC = 1;
                sound_system.sAE = 30;
            }
        }
        sound_system.sAE--;
        switch (sound_system.sAC) {
        case 3:
            div = sound_system.sAE / 30.0f * 3.0f + 1.0f;
            if (sound_system.sAE <= 0) {
                sound_system.sAC = 0;
            }
            break;
        case 1:
            div = (1.0f - sound_system.sAE / 30.0f) * 3.0f + 1.0f;
            if (sound_system.sAE <= 0) {
                sound_system.sAC = 2;
            }
            break;
        case 2:
            div = 4.0f;
            break;
        }
        v /= div;
        r = v;
        snd_queue_command_09(0, r);
        snd_queue_command_09(3, r);
    } else if (game_state == 2) {
        sound_system.vol[1] = 0;
        snd_queue_command_09(1, 0);
        sound_system.vol[0] >>= 1;
        snd_queue_command_09(0, sound_system.vol[0]);
        sound_system.vol[3] >>= 1;
        snd_queue_command_09(3, sound_system.vol[3]);
    } else {
        if (has_flag(sound_system.update_flags, 2)) {
            s32 v = sound_system.vol[1];
            if (underwater) {
                v = v * 3 / 5;
            }
            sound_system.vol[1] = v;
            snd_queue_command_09(1, v);
        }
        if (has_flag(sound_system.update_flags, 1)) {
            snd_queue_command_09(0, sound_system.vol[0]);
        }
        if (has_flag(sound_system.update_flags, 8)) {
            snd_queue_command_09(3, sound_system.vol[3]);
        }
    }
    if (has_flag(sound_system.update_flags, 0x10)) {
        snd_queue_command_09(4, sound_system.vol[4]);
    }
    if (has_flag(sound_system.update_flags, 4)) {
        if (sound_system.vol[2] < 5) {
            snd_queue_command_60(0, 0);
            snd_queue_command_60(1, 0);
        } else {
            reverb(0, 6, 0x3B, 0x6666, 0x8000, 0x8000);
            reverb(1, 7, 0x3B, 0x8CCC, 0x8000, 0x8000);
        }
        snd_queue_command_09(7, sound_system.vol[2]);
        snd_queue_command_09(6, sound_system.vol[2]);
        snd_queue_command_09(8, sound_system.vol[2]);
    }
    if (has_flag(sound_system.update_flags, 0x20)) {
        snd_queue_command_09(5, sound_system.vol[5]);
    }

    {
        s32 flags[52];
        s32 vols[52];
        f32 approach[52];
        fill_words(flags, 0, 0xD0);
        fill_words(vols, 0, 0xD0);
        fill_words(approach, 0, 0xD0);

        for (i = 0; i < 52; i++) {
            SoundMoby *m;
            s32 moby_gone;
            if (slots[i].state != 7) {
                if (slots[i].handle == 0) {
                    continue;
                }
                if (slots[i].handle == 0xFFFFFFFF) {
                    continue;
                }
            }
            m = slots[i].moby;
            moby_gone = 0;
            if (m != 0 && (m->state == 0xFE || slots[i].moby->state == 0xFD)) {
                moby_gone = 1;
            }
            if (moby_gone) {
                slots[i].moby = 0;
            }
            if (timer_tick(&slots[i].timer) == 0) {
                continue;
            }
            if (slots[i].state == 4 || (slots[i].state != 6 && moby_gone && slots[i].info->loops != 0)) {
                flags[i] = 0x20;
                continue;
            }
            if (game_state == 0 || game_state == 2 || game_state == 6 || game_state == 4 || game_state == 9 || slots[i].state == 7) {
                s32 r;
                vu0_q delta;
                vu0_q offset;
                vu0_q from;
                vu0_q toward;
                if (slots[i].flags & 0x100) {
                    copy(&slots[i].pos, &camera_position);
                }
                if (slots[i].moby != 0 && !has_flag(slots[i].flags, 8)) {
                    if (has_flag(slots[i].flags, 0x40)) {
                        vu0_q p;
                        turn(&p, &slots[i].offs, m->mtx);
                        add_ab(&p, &p, &m->pos);
                        sub_ab(&delta, &p, &slots[i].pos);
                        copy(&slots[i].pos, &p);
                    } else {
                        lower_one(&slots[i].pos);
                        sub_ab(&delta, &slots[i].moby->pos, &slots[i].pos);
                        copy(&slots[i].pos, &slots[i].moby->pos);
                        raise_one(&slots[i].pos);
                    }
                } else {
                    delta = sound_zero_velocity;
                }
                from = slots[i].pos;
                toward = vu0_sub_xyz(camera_position, from);
                to_listener = toward;
                sub_ab(&offset, &delta, &velocity);
                vu0_normalize(&to_listener);
                toward = to_listener;
                approach[i] = dot_xyz(toward, offset);
                if (!has_flag(slots[i].flags, 0x10)) {
                    r = sound_voice_volume(&slots[i], &slots[i].pos, 0, 0);
                    vols[i] = r * slots[i].vol / 1024;
                    if (!has_flag(slots[i].info->flags, 2)) {
                        flags[i] |= 8;
                    }
                } else {
                    vols[i] = slots[i].vol;
                    r = 0x400;
                    if (has_flag(slots[i].flags, 0x200)) {
                        flags[i] |= 8;
                    }
                }
                if (underwater && !has_flag(slots[i].info->flags, 4) && is_less(water, *((f32 *)&slots[i].pos + 2))) {
                    vols[i] /= 2;
                }
                flags[i] |= 1;
                if (r < 0x20 && vols[i] < 0x20 && has_flag(slots[i].flags, 4)) {
                    flags[i] = 0x20;
                    continue;
                }
                if (((u8)slots[i].flags ^ 1) & 1) {
                    flags[i] |= 2;
                    if (!has_flag(slots[i].flags, 0x20) && !has_flag(slots[i].info->flags, 0x10)) {
                        flags[i] |= 4;
                    }
                }
            } else {
                flags[i] = 0x10;
            }
        }

        for (i = 0; i < 52; i++) {
            if (is_online_game == 1 || !(flags[i] & 8)) {
                continue;
            }
            if (slots[i].state == 7) {
                s32 j, k, m, n;
                if ((game_state != 0 && game_state != 2) || D_0021EE18 != 0) {
                    continue;
                }
                n = 0;
                if (game_frame_count != sound_system.sA8) {
                    for (j = 0; j < 6; j++) {
                        sound_random_probe_point(&sound_system.vecs[j], 0);
                    }
                    sound_system.sA8 = game_frame_count;
                }
                for (k = 0, j = 0; k < 36; j++, k += 6) {
                    slots[i].occ_history[k] = sound_trace_occlusion(&slots[i], &sound_system.vecs[j], 0);
                    for (m = 1; m < 6; m++) {
                        slots[i].occ_history[k + m] = slots[i].occ_history[k];
                    }
                    if (slots[i].occ_history[k] != 0) {
                        n += 6;
                    }
                }
                if (n >= 36) {
                    vols[i] = 0;
                } else if (n >= 19) {
                    vols[i] = (36 - n) * vols[i] / 18;
                }
            } else {
                s32 c;
                if ((game_state == 0 || game_state == 2) && D_0021EE18 == 0) {
                    s32 t2;
                    slots[i].occ_index = (slots[i].occ_index + 1) % 36;
                    t2 = (i ^ game_frame_count) & 1;
                    if (!has_flag(slots[i].flags, 4)) {
                        t2 = (i & 3) == (game_frame_count & 3);
                    }
                    if (t2) {
                        slots[i].occ_history[slots[i].occ_index] = sound_trace_occlusion(&slots[i], &probe, 0);
                    } else {
                        slots[i].occ_history[slots[i].occ_index] = slots[i].occ_history[(slots[i].occ_index + 35) % 36];
                    }
                }
                c = fast_count_chars(slots[i].occ_history, 36);
                if (c >= 36) {
                    vols[i] = 0;
                } else if (c >= 19) {
                    vols[i] = (36 - c) * vols[i] / 18;
                }
            }
        }

        for (i = 0; i < 52; i++) {
            s32 h;
            if (flags[i] == 0) {
                continue;
            }
            h = slots[i].handle;
            slots[i].handle = 0xFFFFFFFF;
            if (flags[i] & 0x20) {
                if (slots[i].state == 7) {
                    slots[i].moby = 0;
                    slots[i].s40 = 0;
                    slots[i].state = 0;
                    continue;
                }
                snd_queue_command_15(h);
                slots[i].state = 6;
                snd_queue_command_19(h, sound_voice_start_callback, &sound_system.slots[i]);
                sound_system.slots[i].s5A = sound_system.slots[i].serial;
            } else if (flags[i] & 0x10) {
                snd_queue_command_19(h, sound_voice_start_callback, &sound_system.slots[i]);
                sound_system.slots[i].s5A = sound_system.slots[i].serial;
            } else {
                s32 pan = 0;
                s32 pitch = 0;
                s32 s14 = slots[i].s14;
                s32 mode = 1;
                if ((flags[i] & 2) && !(slots[i].flags & 0x100)) {
                    pan = sound_compute_pan_angle(&slots[i], &slots[i].pos);
                    mode = 7;
                }
                if (flags[i] & 4) {
                    f32 dd;
                    mode |= 8;
                    dd = approach[i];
                    if (has_flag(slots[i].flags, 2)) {
                        dd *= 500.0f;
                    } else {
                        dd *= 300.0f;
                    }
                    pitch = snd_scale_pitch((s32)dd);
                }
                if (s14 != 0) {
                    mode |= 0x10;
                }
                if (slots[i].s18 != 0) {
                    pitch += slots[i].s18;
                    mode |= 8;
                }
                if (underwater && !has_flag(slots[i].info->flags, 8)) {
                    mode |= 8;
                    pitch -= 0x5F4;
                }
                if (slots[i].state != 7) {
                    snd_queue_command_21(h, mode, vols[i] > 0x400 ? 0x400 : vols[i], pan, pitch, s14, sound_voice_start_callback, &sound_system.slots[i]);
                    sound_system.slots[i].s5A = sound_system.slots[i].serial;
                } else {
                    SoundDef *info = slots[i].info;
                    s32 c;
                    if (info == 0 || (c = sound_system.tbl90[info->s1C]) == -1 || c == 0) {
                        slots[i].moby = 0;
                        slots[i].s40 = 0;
                        slots[i].state = 0;
                    } else {
                        slots[i].state = 1;
                        snd_queue_command_11(sound_system.tbl90[info->s1C], info->s1A, vols[i] > 0x400 ? 0x400 : vols[i], pan, pitch, s14,
                                      sound_voice_play_callback, &sound_system.slots[i]);
                    }
                }
            }
        }
    }
    stream_update();
    func_00439410();
    sound_bank_stream_update();
    snd_dispatch_callbacks();
    sound_system.s44 = 0;
    sound_system.update_flags = 0;
    return 0;
}
