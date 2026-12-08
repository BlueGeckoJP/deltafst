#include <errno.h>
#include <fcntl.h>
#include <fnmatch.h>
#include <limits.h>
#include <string.h>
#include <unistd.h>

#include "deltafst.h"
#include "internal.h"

bool dfst_is_excluded(const struct dfst_root* root, const char* relpath)
{
    if (root->excludes == NULL) {
        return false;
    }

    const char* p = relpath;
    while (1) {
        const char* slash = strchr(p, '/');

        size_t name_len;
        if (slash == NULL) {
            name_len = strlen(p);
        } else {
            name_len = slash - p;
        }

        if (name_len >= 1 && name_len <= NAME_MAX) {
            char name[NAME_MAX + 1];
            memcpy(name, p, name_len);
            name[name_len] = '\0';

            for (size_t i = 0; root->excludes[i] != NULL; i++) {
                if (fnmatch(root->excludes[i], name, 0) == 0) {
                    return true;
                }
            }
        }

        if (slash == NULL) {
            break;
        }

        p = slash + 1;
    }

    return false;
}

int dfst_root_init(struct dfst_root* root, const char* path, const char* const* excludes)
{
    root->fd = -1;
    root->excludes = excludes;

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
    if (dfst_is_excluded(root, relpath)) {
        return -ENOENT;
    }

    struct open_how how = {.flags = flags | O_CLOEXEC,
                           .resolve = RESOLVE_BENEATH | RESOLVE_NO_SYMLINKS};

    int fd = openat2(root->fd, relpath, &how, sizeof(how));
    if (fd < 0) {
        return -errno;
    }

    return fd;
}
