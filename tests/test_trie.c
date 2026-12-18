/** @file test_trie.c
 * Regression tests for 28_trie. See modules/28_trie/README.md for invariants and costs.
 */
#include "trie.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <assert.h>

int main(void) {
    Trie *t = trie_create();
    assert(t);
    assert(trie_insert(t, "a") == DS_OK && trie_insert(t, "an") == DS_OK &&
           trie_insert(t, "ant") == DS_OK);
    assert(trie_insert(t, "an") == DS_DUPLICATE);
    assert(trie_remove(t, "an") == DS_OK && !trie_contains(t, "an") &&
           trie_contains(t, "ant"));
    assert(trie_prefix(t, "a") == 2 && trie_prefix(t, "") == 2);
    assert(trie_insert(t, "3") == DS_INVALID);
    assert(trie_remove(t, "an") == DS_MISSING);
    trie_destroy(t);
    return 0;
}
