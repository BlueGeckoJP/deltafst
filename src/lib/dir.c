#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

#include "deltafst.h"
#include "internal.h"

int dfst_dir_open(struct dfst_dir* d, const struct dfst_root* root, const char* relpath)
{
    d->dir = NULL;
    d->root = root;

    int fd = dfst_root_open(root, relpath, O_RDONLY | O_DIRECTORY);
    if (fd < 0) {
        return fd;
    }

    DIR* dir = fdopendir(fd);
    if (dir == NULL) {
        int err = errno;
        close(fd);
        return -err;
    }
    d->dir = dir;

    return 0;
}

int dfst_dir_next(struct dfst_dir* d, const char** name, unsigned char* type)
{
    if (d->dir == NULL) {
        return -EBADF;
    }

    while (1) {
        errno = 0;
        struct dirent* dt = readdir(d->dir);
        if (dt == NULL) {
            if (errno == 0) {
                return 0;
            } else {
                return -errno;
            }
        }

        if (strcmp(dt->d_name, ".") == 0 || strcmp(dt->d_name, "..") == 0) {
            continue;
        }

        if (dfst_is_excluded(d->root, dt->d_name)) {
            continue;
        }

        *name = dt->d_name;
        *type = dt->d_type;

        return 1;
    }
}

void dfst_dir_close(struct dfst_dir* d)
{
    if (d->dir != NULL) {
        closedir(d->dir);
    }

    d->dir = NULL;
}
