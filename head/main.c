#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFF_SIZE 4096


int main(int argc, char **argv) {
    struct stat sb;
    char *src = NULL;

    for (int i = 1; i < argc; i += 1) {
        if (stat(argv[i], &sb) != -1) {
            if (S_ISREG(sb.st_mode)) {
                src = argv[i];
                break;
            } else if (S_ISDIR(sb.st_mode)) {
                fprintf(stderr, "%s: is a directory\n", argv[i]);
                goto err;
            } else {
                fprintf(stderr, "not a regular file\n");
                goto err;
            }
        }
    }

    if (src == NULL) {
        fprintf(stderr, "no input\n");
        goto err;
    }

    char buff[BUFF_SIZE];
    ssize_t bytes_read;
    int src_fd;
    size_t nl_cnt = 0;

    if ((src_fd = open(src, O_RDONLY)) < 0) { goto err; }


    while ((bytes_read = read(src_fd, buff, BUFF_SIZE)) > 0) {
        for (ssize_t i = 0; i < bytes_read; i += 1) {
            putchar(buff[i]);
            if (buff[i] == '\n') {
                nl_cnt  += 1;

                if (nl_cnt == 5) { goto done; }
            }
        }
    }

    if (bytes_read < 0) { goto err_close_src; }

done:

    if (close(src_fd) < 0) { goto err; }

    return EXIT_SUCCESS;

err_close_src:
    close(src_fd);
err:
    fprintf(stderr, "error\n");
    return EXIT_FAILURE;
}