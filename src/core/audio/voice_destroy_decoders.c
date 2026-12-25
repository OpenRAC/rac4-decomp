/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_release_synths(u32 **arg0, u32 **arg1, u32 **arg2);
extern void (*voice_free_memory[])(s32);
extern u16 voice_instance_count[];

/* Checks three decoder handles, releases their states and buffers and frees them; returns 0 or
   an error code. */
s32 voice_destroy_decoders(void **first, void **second, void **third) {
    u8 *s0;
    u8 *s1;
    u8 *s2;
    u8 *v1;
    u8 *v0;
    void *p;
    s64 t0;
    s64 a3;
    u8 t1;

    if (first == NULL || second == NULL || third == NULL) {
        return 0x181A;
    }
    v1 = *first;
    if (v1 == NULL) {
        return 0x17D4;
    }
    t0 = *(s64 *)v1;
    if (t0 != 0xFACE) {
        return 0x17D4;
    }
    t1 = v1[0x18];
    if (t1 != 0xB) {
        return 0x17E3;
    }
    v0 = *second;
    if (v0 == NULL) {
        return 0x17D4;
    }
    a3 = *(s64 *)v0;
    if (a3 != t0) {
        return 0x17D4;
    }
    v1 = *third;
    if (v1[0x18] != t1) {
        return 0x17E3;
    }
    if (v1 == NULL) {
        return 0x17D4;
    }
    if (*(s64 *)v1 != a3) {
        return 0x17D4;
    }
    voice_instance_count[0] -= 1;
    s0 = *first;
    s1 = *second;
    s2 = *third;
    *(s64 *)s0 = 0;
    *(s64 *)s1 = 0;
    *(s64 *)s2 = 0;
    voice_release_synths((u32 **)(s0 + 0x1C), (u32 **)(s1 + 0x1C), (u32 **)(s2 + 0x1C));
    p = *(void **)(s0 + 0x30);
    if (p != NULL) {
        voice_free_memory[0]((s32)p);
        *(void **)(s0 + 0x30) = NULL;
    }
    p = *(void **)(s0 + 0x34);
    if (p != NULL) {
        voice_free_memory[0]((s32)p);
        *(void **)(s0 + 0x34) = NULL;
    }
    p = *(void **)(s1 + 0x30);
    if (p != NULL) {
        voice_free_memory[0]((s32)p);
        *(void **)(s1 + 0x30) = NULL;
    }
    p = *(void **)(s1 + 0x34);
    if (p != NULL) {
        voice_free_memory[0]((s32)p);
        *(void **)(s1 + 0x34) = NULL;
    }
    p = *(void **)(s2 + 0x30);
    if (p != NULL) {
        voice_free_memory[0]((s32)p);
        *(void **)(s2 + 0x30) = NULL;
    }
    p = *(void **)(s2 + 0x34);
    if (p != NULL) {
        voice_free_memory[0]((s32)p);
        *(void **)(s2 + 0x34) = NULL;
    }
    if (s0 != NULL) {
        voice_free_memory[0]((s32)s0);
    }
    if (s1 != NULL) {
        voice_free_memory[0]((s32)s1);
    }
    if (s2 != NULL) {
        voice_free_memory[0]((s32)s2);
    }
    return 0;
}
