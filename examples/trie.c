/** @file trie.c
 * Runnable example for 28_trie. See modules/28_trie/README.md for invariants and costs.
 */
#include "trie.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

int main(void) {
    Trie *t = trie_create();
    CHECK(t);
    CHECK(trie_insert(t, "car") == DS_OK && trie_insert(t, "cat") == DS_OK &&
          trie_insert(t, "dog") == DS_OK);
    printf("Words beginning with ca %zu\n", trie_prefix(t, "ca"));
    trie_destroy(t);
    return 0;
}
