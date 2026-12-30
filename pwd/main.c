#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char **argv) {
    bool try_get_from_env;
    char buff[8192];

    try_get_from_env = true;

    for (int i = 1; i < argc; i += 1) {
        if (strcmp(argv[i], "--help") == 0) {
            fputs(
                "-L: try to print the value of $PWD (default)\n"
                "-P: print the physical directory\n",
                stdout
            );
            goto done;
        }

        if (strcmp(argv[i], "-L") == 0) {
            try_get_from_env = true;
        } else if (strcmp(argv[i], "-P") == 0) {
            try_get_from_env = false;
        } else {
            fprintf(stderr, "invalid arg: %s\n", argv[i]);
            goto err;
        }
    }

    if (try_get_from_env) {
        const char *pwd = getenv("PWD");
        if (pwd != NULL) {
            fputs(pwd, stdout);
            fputc('\n', stdout);
            goto done;
        }
    }

    if (getcwd(buff, sizeof(buff)) == NULL) { goto err_print_default_msg; }

    fputs(buff, stdout);
    fputc('\n', stdout);

done:
    return EXIT_SUCCESS;

err_print_default_msg:
    fprintf(stderr, "error\n");
err:
    return EXIT_FAILURE;
}