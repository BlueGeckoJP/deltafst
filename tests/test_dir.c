#include <asm-generic/errno-base.h>
#include <asm-generic/errno.h>
#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "deltafst.h"
#include "test.h"

#define MAX_ENTRIES 16

struct entry {
    char name[NAME_MAX + 1];
    unsigned char type;
};

static int list_dir(const struct dfst_root* root, const char* relpath, struct entry* out, int max)
{
    struct dfst_dir d;
    int r = dfst_dir_open(&d, root, relpath);
    if (r != 0) {
        return r;
    }

    const char* name;
    unsigned char type;
    int count = 0;
    while ((r = dfst_dir_next(&d, &name, &type)) > 0) {
        if (count == max) {
            dfst_dir_close(&d);
            return -ENOBUFS;
        }

        strcpy(out[count].name, name);
        out[count].type = type;
        count++;
    }

    dfst_dir_close(&d);

    if (r < 0) {
        return r;
    }
    return count;
}

static const struct entry* find(const struct entry* e, int n, const char* name)
{
    for (int i = 0; i < n; i++) {
        if (strcmp(name, e[i].name) == 0) {
            return &e[i];
        }
    }

    return NULL;
}

int main(int argc, char** argv)
{
    if (argc != 2) {
        fprintf(stderr, "usage: test_dir <fixture root>\n");
        return 2;
    }

    struct dfst_root root;
    CHECK(dfst_root_init(&root, argv[1], default_excludes) == 0);

    struct entry e[MAX_ENTRIES];
    int n = list_dir(&root, ".", e, MAX_ENTRIES);
    CHECK(n == 4);
    CHECK(find(e, n, "memo.txt") != NULL);
    CHECK(find(e, n, ".ssh") == NULL);
    CHECK(find(e, n, "cert.pem") == NULL);

    const struct entry* sub = find(e, n, "sub");
    CHECK(sub != NULL && sub->type == DT_DIR);
    const struct entry* in = find(e, n, "in");
    CHECK(in != NULL && in->type == DT_LNK);
    const struct entry* out = find(e, n, "out");
    CHECK(out != NULL && out->type == DT_LNK);

    n = list_dir(&root, "sub", e, MAX_ENTRIES);
    CHECK(n == 1);
    CHECK(find(e, n, "x.txt") != NULL);
    CHECK(find(e, n, ".env") == NULL);

    CHECK(list_dir(&root, ".ssh", e, MAX_ENTRIES) == -ENOENT);
    CHECK(list_dir(&root, "memo.txt", e, MAX_ENTRIES) == -ENOTDIR);
    CHECK(list_dir(&root, "in", e, MAX_ENTRIES) == -ELOOP);

    dfst_root_close(&root);

    CHECK(dfst_root_init(&root, argv[1], empty_excludes) == 0);
    n = list_dir(&root, ".", e, MAX_ENTRIES);
    CHECK(n == 6);

    struct dfst_dir d;
    int r = dfst_dir_open(&d, &root, ".");
    CHECK(r == 0);
    dfst_dir_close(&d);
    dfst_dir_close(&d);
    CHECK(dfst_dir_next(&d, NULL, NULL) == -EBADF);

    dfst_root_close(&root);
    return test_failures > 0;
}
