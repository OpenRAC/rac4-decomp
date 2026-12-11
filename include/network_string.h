#ifndef RAC4_NETWORK_STRING_H
#define RAC4_NETWORK_STRING_H

#include "common.h"

typedef struct {
    char *first;
    char *second;
} NetworkStringPair;

typedef struct NetworkStringTable {
    NetworkStringPair entries[64];
    s32 count;
} NetworkStringTable;

s32 func_01EEDFE0(char *text);
char *func_01EEDCD0(char *destination, char *source, u32 size);
void func_01F041A0(NetworkStringPair *entry, char *key, char *value);
char *func_01F0410C(const NetworkStringPair *entry);
s32 func_01F0414C(const NetworkStringPair *entry, const char *key);
void func_01F0435C(NetworkStringTable *table, char *key, char *value);
char *func_01F0443C(NetworkStringTable *table, const char *key);

#endif
