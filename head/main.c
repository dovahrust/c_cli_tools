#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFF_SIZE 4096

int main(const int argc, const char **argv) {
    if (argc != 2) { goto err; }

    const char *src = argv[1];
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