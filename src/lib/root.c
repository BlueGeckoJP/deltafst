#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

#include "deltafst.h"

int dfst_root_init(struct dfst_root* root, const char* path)
{
    root->fd = -1;
    int fd = open(path, O_PATH | O_DIRECTORY | O_CLOEXEC);
    if (fd < 0) {
        return -errno;
    }

    root->fd = fd;
    return 0;
}

void dfst_root_close(struct dfst_root* root)
{
    if (root->fd >= 0) {
        close(root->fd);
    }

    root->fd = -1;
}

int dfst_root_open(const struct dfst_root* root, const char* relpath, int flags)
{
    struct open_how how = {.flags = flags | O_CLOEXEC, .resolve = RESOLVE_BENEATH};

    int fd = openat2(root->fd, relpath, &how, sizeof(how));
    if (fd < 0) {
        return -errno;
    }

    return fd;
}
