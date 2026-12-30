#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int main(int argc, char **argv) {
    bool print_bn;
    bool first;
    int i;

    i = 1;
    print_bn = true;

    while (i < argc) {
        if (strcmp(argv[i], "-n") == 0) {
            print_bn = false;
            i += 1;
        } else {
            break;
        }
    }

    first = true;
    while (i < argc) {
        if (!first) {
            fputc(' ', stdout);
        }

        first = false;
        fputs(argv[i], stdout);
        i += 1;
    }

    if (print_bn) { fputc('\n', stdout); }

    return EXIT_SUCCESS;
}