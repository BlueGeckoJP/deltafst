#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

#include "deltafst.h"
#include "test.h"

int main(int argc, char** argv)
{
    if (argc != 2) {
        fprintf(stderr, "usage: test_root <fixture root>\n");
        return 2;
    }

    struct dfst_root root;
    CHECK(dfst_root_init(&root, argv[1]) == 0);

    int fd = dfst_root_open(&root, "memo.txt", O_RDONLY);
    CHECK(fd >= 0);
    if (fd >= 0) {
        close(fd);
    }

    fd = dfst_root_open(&root, "in/x.txt", O_RDONLY);
    CHECK(fd >= 0);
    if (fd >= 0) {
        close(fd);
    }

    fd = dfst_root_open(&root, "../secret.txt", O_RDONLY);
    CHECK(fd == -EXDEV);
    if (fd >= 0) {
        close(fd);
    }

    fd = dfst_root_open(&root, "out", O_RDONLY);
    CHECK(fd == -EXDEV);
    if (fd >= 0) {
        close(fd);
    }

    fd = dfst_root_open(&root, "/etc/hostname", O_RDONLY);
    CHECK(fd == -EXDEV);
    if (fd >= 0) {
        close(fd);
    }

    fd = dfst_root_open(&root, "nope.txt", O_RDONLY);
    CHECK(fd == -ENOENT);
    if (fd >= 0) {
        close(fd);
    }

    dfst_root_close(&root);

    struct dfst_root root2;
    int err = dfst_root_init(&root2, "/nonexistent-dfst-dir");
    CHECK(err == -ENOENT && root2.fd == -1);

    dfst_root_close(&root2);
    dfst_root_close(&root2);

    fd = dfst_root_open(&root2, "memo.txt", O_RDONLY);
    CHECK(fd == -EBADF);
    if (fd >= 0) {
        close(fd);
    }

    if (test_failures > 0) {
        return 1;
    }

    return 0;
}
