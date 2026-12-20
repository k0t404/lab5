#include "console.h"

#include <stdio.h>
#include <stdlib.h>

static int sort_command(SortFunction sort)
{
    int n;
    if (scanf("%d", &n) != 1 || n < 0) {
        return EXIT_FAILURE;
    }

    int *array = calloc((size_t)n + 1, sizeof(*array));
    if (!array) {
        perror("calloc");
        return EXIT_FAILURE;
    }

    array[0] = n;
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &array[i + 1]) != 1) {
            free(array);
            return EXIT_FAILURE;
        }
    }

    int *sorted = sort(array);
    for (int i = 0; i < n; ++i) {
        printf("%s%d", i ? " " : "", sorted[i + 1]);
    }
    putchar('\n');
    free(array);
    return EXIT_SUCCESS;
}

int run_console(struct Contract *contract, void (*switch_library)(struct Contract *))
{
    int command;
    while (scanf("%d", &command) == 1) {
        if (command == 0 && switch_library) {
            switch_library(contract);
        } else if (command == 1) {
            int a, b;
            if (scanf("%d%d", &a, &b) != 2 || a <= 0 || b <= 0) {
                return EXIT_FAILURE;
            }
            printf("%d\n", contract->gcf(a, b));
        } else if (command == 2) {
            if (sort_command(contract->sort) != EXIT_SUCCESS) {
                return EXIT_FAILURE;
            }
        } else {
            fputs("Unknown command.\n", stderr);
        }
    }
    return feof(stdin) ? EXIT_SUCCESS : EXIT_FAILURE;
}
