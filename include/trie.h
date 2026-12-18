/** @file trie.h
 * Public interface for 28_trie. See modules/28_trie/README.md for invariants and costs.
 */
#ifndef DS_TRIE_H
#define DS_TRIE_H
#include "ds.h"
typedef struct Trie Trie;
// Lowercase ASCII words of up to 255 letters. The root represents the empty prefix.
Trie *trie_create(void);
void trie_destroy(Trie *t);
bool trie_contains(const Trie *t, const char *word);
size_t trie_prefix(const Trie *t, const char *prefix);
DsStatus trie_insert(Trie *t, const char *word);
DsStatus trie_remove(Trie *t, const char *word);
#endif
