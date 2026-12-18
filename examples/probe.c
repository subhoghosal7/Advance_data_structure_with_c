/** @file probe.c
 * Runnable example for 23_probe. See modules/23_probe/README.md for invariants and costs.
 */
#include "probe.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"

int main(void) {
    Probe *p = probe_create(3, sizeof(int));
    CHECK(p);
    int x = 9;
    CHECK(probe_put(p, 1, &x) == DS_OK && probe_put(p, 4, &x) == DS_OK);
    CHECK(probe_remove(p, 1) == DS_OK && probe_get(p, 4, &x) == DS_OK);
    printf("Key 4 survives deletion of key 1 and holds %d\n", x);
    probe_destroy(p);
    return 0;
}
