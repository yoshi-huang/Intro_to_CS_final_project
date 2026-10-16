#include "store.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    char line[256];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }

        if (line[0] == '\0') {
            continue;
        }

        if (handle_command(line)) {
            store_free();
            return 0;
        }
    }

    store_free();
    return 0;
}
