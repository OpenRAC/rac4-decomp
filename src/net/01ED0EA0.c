/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Type1;
typedef struct {
    Type1 f0[8];
    s32 f40;
    s32 f44;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    void *f10;
} Type3;

typedef struct {
    u8 *f0;
    s32 f4;
    s32 f8;
    s8 fC;
    void *f10;
} Type4;

typedef struct {
    u8 pad0[0x50];
    s32 f50;
    s32 f54;
    void (*f58)(Type3 *);
    void *f5C;
    s32 f60[2];
    s32 (*f68)(Type4 *);
    void *f6C;
    s32 f70[2];
    u8 f78;
    u8 pad79[0x1B];
    u8 *f94;
    s32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
} Type5;

typedef struct {
    u8 pad0[0x474];
    void *f474;
} Type6;

typedef struct {
    s32 f0[28];
    s32 (*f70)(s32, u8, u32 *);
    s32 f74;
    s32 (*f78)(s32, u8, s32, u16, s32, Type2 *);
} Type7;

typedef struct {
    s32 (*f0)(s32, s32, s32, s32, s32, u8 *);
} Type8;

extern Type7 *D_00167F3C;
extern Type8 *D_00167F50;
extern s32 func_01EA42D8(s32);
extern void func_01EA4F08(s8, u16 *);
extern Type5 *func_01ED2458(Type6 *);

static __inline__ void set_sound(Type3 *sound, s32 a, s32 b, s32 c, void *d) {
    sound->f0 = a;
    sound->f4 = b;
    sound->f8 = c;
    sound->f10 = d;
    sound->fC = 0;
}

/* Makes a list that names one piece of memory. */
static __inline__ void one_piece(Type2 *list, u8 *data, s32 size) {
    list->f44 = 0;
    list->f40 = 0;
    list->f0[list->f44].p = data;
    list->f0[list->f44].n = size;
    list->f40 += size;
    list->f44++;
}

/* Sends what the local player recorded: asks the voice object for encoded sound, or for raw data when it has no
   encoder, and sends it in pieces of 0x1F8 bytes, the first and the last one marked. Returns 0 or an error code. */
s32 func_01ED0EA0(Type6 *game) {
    Type2 list;
    Type3 sound;
    Type4 raw;
    u16 word;
    u32 players;
    Type5 *voice;
    s32 sent = 0;
    s32 result;
    s32 size;
    s32 end;
    s32 flags;
    s32 count;

    voice = func_01ED2458(game);
    if (voice == 0) {
        return 0x1E;
    }
    result = func_01EA42D8(D_00167F3C->f70(game->f474, voice->f78, &players));
    if (result != 0) {
        return result;
    }
    if (voice->f58 != 0 && players >= 2) {
        set_sound(&sound, voice->fA0, voice->fA4, voice->fA8, voice->f5C);
        voice->f58(&sound);
        if (sound.fC == 0) {
            goto done;
        }
        size = D_00167F50->f0(voice->f50, voice->f54, voice->fA0, voice->fA4, voice->fA8, voice->f94);
        if (size <= 0) {
            return 0;
        }
        do {
            if (sent == 0) {
                flags = 1;
                end = 0x1F8;
            } else {
                end = sent + 0x1F8;
                flags = end < size ? 0 : 2;
            }
            count = size < end ? size - sent : 0x1F8;
            flags |= 8;
            one_piece(&list, voice->f94 + sent, count);
            sent += count;
            result = func_01EA42D8(D_00167F3C->f78(game->f474, voice->f78, 1, 0, flags, &list));
            if (result != 0) {
                return result;
            }
        } while (sent < size);
    } else if (voice->f68 != 0 && players >= 2) {
        raw.f0 = voice->f94;
        raw.f4 = voice->f98;
        raw.fC = 0;
        raw.f10 = voice->f6C;
        raw.f8 = 0;
        voice->f68(&raw);
        size = (s32)raw.f8;
        if (size <= 0) {
            return 0;
        }
        func_01EA4F08(raw.fC, &word);
        while (sent < size) {
            if (sent == 0) {
                flags = 3;
                end = 0x1F8;
            } else {
                end = sent + 0x1F8;
                flags = end < size ? 0 : 4;
            }
            count = size < end ? size - sent : 0x1F8;
            flags |= 8;
            one_piece(&list, voice->f94 + sent, count);
            sent += count;
            result = func_01EA42D8(D_00167F3C->f78(game->f474, voice->f78, 2, word, flags, &list));
            if (result != 0) {
                return result;
            }
        }
    }
done:
    return 0;
}
