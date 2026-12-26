/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004CA5D0 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"


typedef struct SslCipher {
    s32 valid;
    char *name;
    unsigned long id;
    unsigned long algorithms;
    unsigned long algorithm2;
    unsigned long mask;
} SslCipher;

typedef struct CipherStack {
    s32 num;
    char **data;
} CipherStack;

typedef struct SslMethod {
    u8 pad[0x44];
    s32 (*num_ciphers)(void);
    SslCipher *(*get_cipher)(u32);
} SslMethod;

typedef struct CipherNode {
    SslCipher *cipher;
    s32 active;
    s32 dead;
    struct CipherNode *next;
    struct CipherNode *prev;
} CipherNode;

typedef struct CipherRule {
    char *name;
    s32 type;
    unsigned long algorithms;
    unsigned long mask;
    s32 exact;
    unsigned long id;
} CipherRule;

extern s32 libc_strncmp(char *, char *, s32);
extern s32 libc_strlen(char *);
extern void *crypto_malloc(s32);
extern void crypto_free(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern char *libc_strcat(char *, char *);
extern s32 libc_strcmp(char *, char *);
extern void libc_memset(void *, s32, s32);
extern void ssl_load_cipher_methods(void);
extern s32 ssl_test_algorithms(s32);
extern CipherStack *sk_new(void *);
extern s32 sk_push(CipherStack *, void *);
extern s32 sk_find(CipherStack *, void *);
extern void sk_free(CipherStack *);
extern CipherStack *sk_dup(CipherStack *);
extern void sk_compare_func_install(CipherStack *, void *);
extern void ssl_move_cipher_to_tail(CipherNode **, CipherNode *, CipherNode **);
extern s32 ssl_cipher_list_compare();
extern s32 ssl_cipher_sort_key_compare();
extern s32 ssl_cipher_id_compare[];
extern char str_default_5[];
extern char ssl_default_cipher_list[];
extern char ssl_cipher_list_separator[];
extern s32 ssl_cipher_methods_need_load __attribute__((section(".data")));
extern s32 ssl_cipher_methods[];
extern s32 ssl_digest_methods[];
extern SslCipher ssl_cipher_aliases[];

/* from OpenSSL 0.9.4's ssl_create_cipher_list (ssl/ssl_ciph.c), with this build's changes */
CipherStack *ssl_create_cipher_list(SslMethod *ssl_method, CipherStack **cipher_list, CipherStack **cipher_list_by_id, char *rule_str) {
    SslCipher *cipher;
    char *cursor;
    CipherStack *ret = 0, *result_list = 0;
    char buf[40];
    char *expanded_str = 0;
    unsigned long mask, algorithms, matched, id;
    s32 i, j, k, num = 0, next_char, multi;
    unsigned long al;
    CipherStack *by_name = 0;
    CipherStack *by_id = 0;
    s32 current_x, num_x;
    CipherRule *rules = 0;
    CipherNode *list = 0, *head = 0, *tail = 0, *node, *last, *next_node;
    s32 list_num;
    s32 type;
    s32 exact;
    s32 rule_type;
    char *name;
    SslCipher key, *found;

    if (rule_str == 0) return 0;

    if (libc_strncmp(rule_str, str_default_5, 7) == 0) {
        i = libc_strlen(rule_str) + 2 + 47;
        if ((expanded_str = crypto_malloc(i)) == 0) {
            ERR_put_error(0x14, 0xA6, 0x21, 0, 0);
            goto err;
        }
        __builtin_memcpy(expanded_str, ssl_default_cipher_list, 48);
        libc_strcat(expanded_str, ssl_cipher_list_separator);
        libc_strcat(expanded_str, &rule_str[7]);
        rule_str = expanded_str;
    }
    if (ssl_cipher_methods_need_load) ssl_load_cipher_methods();

    mask = 8;
    mask |= (ssl_test_algorithms(2) == 0) ? 0x40 : 0;
    mask |= (ssl_test_algorithms(1) == 0) ? 0x216 : 0;
    mask |= (ssl_test_algorithms(4) == 0) ? 0x10000 : 0;
    mask |= (ssl_test_algorithms(8) == 0) ? 0x100 : 0;

    mask |= (ssl_cipher_methods[0] == 0) ? 0x400 : 0;
    mask |= (ssl_cipher_methods[1] == 0) ? 0x800 : 0;
    mask |= (ssl_cipher_methods[2] == 0) ? 0x1000 : 0;
    mask |= (ssl_cipher_methods[3] == 0) ? 0x2000 : 0;
    mask |= (ssl_cipher_methods[4] == 0) ? 0x4000 : 0;
    mask |= (ssl_cipher_methods[5] == 0) ? 0x8000 : 0;

    mask |= (ssl_digest_methods[0] == 0) ? 0x20000 : 0;
    mask |= (ssl_digest_methods[1] == 0) ? 0x40000 : 0;

    num = ssl_method->num_ciphers();

    if ((ret = sk_new(0)) == 0) goto err;
    if ((by_name = sk_new(ssl_cipher_list_compare)) == 0) goto err;
    if ((by_id = sk_new(ssl_cipher_sort_key_compare)) == 0) goto err;

    if ((list = crypto_malloc(sizeof(CipherNode) * num + 1)) == 0) goto err;

    list_num = 0;
    for (i = 0; i < num; i++) {
        cipher = ssl_method->get_cipher(i);
        if ((cipher != 0) && cipher->valid && !(cipher->algorithms & mask)) {
            list[list_num].cipher = cipher;
            list[list_num].next = 0;
            list[list_num].prev = 0;
            list[list_num].active = 0;
            list_num++;
            if (!sk_push(by_name, cipher)) goto err;
            if (!sk_push(by_id, cipher)) goto err;
        }
    }

    for (i = 1; i < list_num - 1; i++) {
        list[i].prev = &list[i - 1];
        list[i].next = &list[i + 1];
    }
    if (list_num > 0) {
        head = &list[0];
        head->next = &list[1];
        head->prev = 0;
        tail = &list[list_num - 1];
        if (list_num < 2)
            tail->prev = 0;
        else
            tail->prev = &list[list_num - 2];
        tail->next = 0;
    }

    ssl_cipher_aliases[0].algorithms = ~mask;

    k = 37;
    for (j = 0; j < k; j++) {
        al = ssl_cipher_aliases[j].algorithms;
        if ((al & mask) == al) continue;
        if (!sk_push(by_name, &ssl_cipher_aliases[j])) goto err;
    }

    num = 1;
    for (cursor = rule_str; *cursor; cursor++)
        if (*cursor == ':' || *cursor == ' ' || *cursor == ';' || *cursor == ',')
            num++;
    rules = crypto_malloc(sizeof(CipherRule) * num);
    if (rules == 0) goto err;
    libc_memset(rules, 0, sizeof(CipherRule) * num);

    cursor = rule_str;
    current_x = 0;

    for (;;) {
        next_char = *cursor;

        if (next_char == '\0') break;

        if (next_char == '-') {
            rule_type = 3; cursor++;
        } else if (next_char == '+') {
            rule_type = 4; cursor++;
        } else if (next_char == '!') {
            rule_type = 2; cursor++;
        } else {
            rule_type = 1;
        }

        if (next_char == ':' || next_char == ' ' || next_char == ';' || next_char == ',') {
            cursor++;
            continue;
        }

        for (;;) {
            next_char = *cursor;
            i = 0;
            while (((next_char >= 'A') && (next_char <= 'Z')) ||
                   ((next_char >= '0') && (next_char <= '9')) ||
                   ((next_char >= 'a') && (next_char <= 'z')) ||
                   (next_char == '-')) {
                buf[i] = next_char;
                next_char = *(++cursor);
                i++;
                if (i >= 38) break;
            }
            buf[i] = '\0';

            if (next_char == '+') {
                multi = 1;
                cursor++;
                if (!(((*cursor >= 'A') && (*cursor <= 'Z')) ||
                      ((*cursor >= '0') && (*cursor <= '9')) ||
                      ((*cursor >= 'a') && (*cursor <= 'z')) ||
                      (*cursor == '-'))) {
                    while (!(*cursor == ':' || *cursor == ' ' || *cursor == ';' || *cursor == ',') && *cursor != '\0') cursor++;
                    goto end_loop;
                }
            } else {
                multi = 0;
                if (!((*cursor == ':' || *cursor == ' ' || *cursor == ';' || *cursor == ',') || *cursor == '\0') || i == 0) {
                    while (!(*cursor == ':' || *cursor == ' ' || *cursor == ';' || *cursor == ',') && *cursor != '\0') cursor++;
                    goto end_loop;
                }
            }

            key.name = buf;
            j = sk_find(by_name, &key);
            if (j < 0) {
                char *p = buf;
                unsigned long v = 0;
                if (buf[0] == '0' && buf[1] == 'x') p = buf + 2;
                while (*p) {
                    v <<= 4;
                    if (*p >= '0' && *p <= '9') v += *p - '0';
                    else if (*p >= 'A' && *p <= 'F') v += *p - 'A' + 10;
                    else if (*p >= 'a' && *p <= 'f') v += *p - 'a' + 10;
                    else goto end_loop;
                    p++;
                }
                key.id = v;
                j = sk_find(by_id, &key);
                if (j < 0) goto end_loop;
                found = (SslCipher *)by_id->data[j];
                rules[current_x].id = found->id;
            } else {
                found = (SslCipher *)by_name->data[j];
                rules[current_x].id = 0;
            }
            rules[current_x].type = rule_type;
            rules[current_x].name = found->name;
            rules[current_x].algorithms |= found->algorithms;
            rules[current_x].mask |= found->mask;
            rules[current_x].exact = (found->valid == 1);
            if (!multi || rules[current_x].exact) break;
        }
        current_x++;
        if (next_char == '\0') break;
end_loop:
        while ((*cursor != '\0') && (*cursor == ':' || *cursor == ' ' || *cursor == ';' || *cursor == ','))
            cursor++;
    }

    num_x = current_x;
    current_x = 0;

    for (j = 0; j < num_x; j++) {
        algorithms = rules[j].algorithms;
        type = rules[j].type;
        mask = rules[j].mask;
        name = rules[j].name;
        exact = rules[j].exact;
        id = rules[j].id;

        node = head;
        next_node = head;
        last = tail;
        for (;;) {
            if ((node == 0) || (node == last)) break;
            node = next_node;
            next_node = node->next;

            found = node->cipher;
            if (exact && libc_strcmp(name, found->name)) continue;
            if (id && found->id != id) continue;
            matched = mask & found->algorithms;
            if ((matched == 0) || ((matched & algorithms) != matched)) continue;

            if (type == 1) {
                if (!node->active) {
                    ssl_move_cipher_to_tail(&head, node, &tail);
                    node->active = 1;
                }
            } else if (type == 4) {
                if (node->active) {
                    ssl_move_cipher_to_tail(&head, node, &tail);
                }
            } else if (type == 3)
                node->active = 0;
            if (type == 2) {
                if (head == node)
                    head = node->next;
                else
                    node->prev->next = node->next;
                if (tail == node)
                    tail = node->prev;
                node->active = 0;
                if (node->next != 0)
                    node->next->prev = node->prev;
                if (node->prev != 0)
                    node->prev->next = node->next;
                node->next = 0;
                node->prev = 0;
            }
        }
    }

    for (node = head; node != 0; node = node->next) {
        if (node->active) {
            sk_push(ret, node->cipher);
        }
    }

    if (cipher_list != 0) {
        if (*cipher_list != 0)
            sk_free(*cipher_list);
        *cipher_list = ret;
        if (ret == 0) goto err;
    }

    if (cipher_list_by_id != 0) {
        if (*cipher_list_by_id != 0)
            sk_free(*cipher_list_by_id);
        if ((*cipher_list_by_id = sk_dup(ret)) == 0) goto err;
        sk_compare_func_install(*cipher_list_by_id, ssl_cipher_id_compare);
    }

    result_list = ret;
    ret = 0;
err:
    if (expanded_str) crypto_free(expanded_str);
    if (rules != 0) crypto_free(rules);
    if (ret != 0) sk_free(ret);
    if (by_name != 0) sk_free(by_name);
    if (by_id != 0) sk_free(by_id);
    if (list != 0) crypto_free(list);
    return result_list;
}
