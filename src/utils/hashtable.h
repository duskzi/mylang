#ifndef MYLANG_HASH_H
#define MYLANG_HASH_H

#include <stdint.h>



uint32_t fnv1a(char *word);

void hmap_init(hm_t *hm, void *data);
void hmap_set(hm_t *hm, char *key, void *value);
void *hmap_get(hm_t *hm, char *key);
void hmap_rm(hm_t *hm, char *key);

#endif /* MYLANG_HASH_H */ 