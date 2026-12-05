#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "deltafst.h"

static const char* const default_excludes[] = {".ssh", ".gnupg", ".env", NULL};

static const char* errmsg(int err)
{
    if (err == -EXDEV) {
        return "path escapes the root";
    }
    if (err == -ELOOP) {
        return "path goes through a symlink";
    }

    return strerror(-err);
}

static int cmd_cat(const char* root_path, const char* relpath)
{
    struct dfst_root root;

    int err = dfst_root_init(&root, root_path, default_excludes);
    if (err != 0) {
        fprintf(stderr, "deltafst: %s: %s\n", root_path, errmsg(err));
        return 1;
    }

    int fd = dfst_root_open(&root, relpath, O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "deltafst: %s: %s\n", relpath, errmsg(fd));
        dfst_root_close(&root);
        return 1;
    }

    char buf[8192];
    ssize_t n;
    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        fwrite(buf, 1, n, stdout);
    }
    if (n == -1) {
        fprintf(stderr, "deltafst: %s: %s\n", relpath, strerror(errno));
        close(fd);
        dfst_root_close(&root);
        return 1;
    }

    close(fd);
    dfst_root_close(&root);

    return 0;
}

int main(int argc, char** argv)
{
    if (argc == 4 && strcmp(argv[1], "cat") == 0) {
        return cmd_cat(argv[2], argv[3]);
    }

    fprintf(stderr, "usage: deltafst cat <root> <path>\n");
    return 2;
}
