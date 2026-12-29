#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <unistd.h>

int main(const int argc, const char **argv) {
    const char *path = argc > 1 ? argv[1] : ".";

    DIR *dir =  opendir(path);

    if (dir == NULL) { goto err; }

    struct dirent *ent;

    while ((ent = readdir(dir)) != NULL) {
        puts(ent->d_name);
    }

    closedir(dir);

    return EXIT_SUCCESS;

err:
    fprintf(stderr, "error\n");
    return EXIT_FAILURE;
}