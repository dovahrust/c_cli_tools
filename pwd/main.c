#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(const int argc, const char **argv) {
    char buff[8192];

    if (getcwd(buff, sizeof(buff)) == NULL) { goto err; }

    puts(buff);

    return EXIT_SUCCESS;

err:
    fprintf(stderr, "error\n");
    return EXIT_FAILURE;
}