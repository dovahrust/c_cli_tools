#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFF_SIZE 4096

int main(const int argc, const char **argv) {
    if (argc < 3) {
        goto err;
    }

    const char *src = argv[1];
    const char *tgt = argv[2];
    char buff[BUFF_SIZE];
    ssize_t bytes_read;
    int src_fd;
    int tgt_fd;
    size_t iter = 0;

    if ((src_fd = open(src, O_RDONLY)) < 0) {
        goto err;
    }

    if ((tgt_fd = open(tgt, O_WRONLY | O_CREAT | O_TRUNC, 0666)) < 0) {
        goto err_close_src;
    }

    while ((bytes_read = read(src_fd, buff, BUFF_SIZE)) > 0) {
        iter += 1;
        ssize_t bytes_write = 0;
        while (bytes_write < bytes_read) {
            // w can be less than or equal to bytes_read
            ssize_t w = write(tgt_fd, buff + bytes_write, bytes_read - bytes_write);
            if (w < 0 ) {
                goto err_close_tgt;
            }
            bytes_write += w;
        }
    }

    if (bytes_read < 0) { goto err_close_tgt; }

    if (close(tgt_fd) < 0) { goto err_close_src; }
    if (close(src_fd) < 0) { goto err; }

    return EXIT_SUCCESS;
err_close_tgt:
    close(tgt_fd);
err_close_src:
    close(src_fd);
err:
    printf("error\n");
    return EXIT_FAILURE;
}