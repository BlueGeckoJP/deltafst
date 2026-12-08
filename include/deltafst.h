#ifndef DELTAFST_H
#define DELTAFST_H

#include <dirent.h>

/* Return libdeltafst's version string (example: "0.1.0") */
const char* dfst_version(void);

/* The top-level directory the AI is allowed to touch */
struct dfst_root {
    int fd;                      /* O_PATH file descriptor of the root directory */
    const char* const* excludes; /* NULL-terminated list of exclude patterns, or NULL */
};

/*
 * Open the directory at path as a root. Returns 0 on success, -errno on failure.
 * On failure root->fd is set to -1, so dfst_root_close() is always safe to call.
 *
 * excludes is a NULL-terminated list of fnmatch(3) patterns, or NULL for none.
 * A path is hidden if any of its components matches a pattern.
 * The list is not copied: it must stay valid until dfst_root_close().
 */
int dfst_root_init(struct dfst_root* root, const char* path, const char* const* excludes);

/* Close the root. Safe to call more than once. */
void dfst_root_close(struct dfst_root* root);

/*
 * Open relpath relative to the root.
 * Paths that escape the root (-EXDEV), go through a symlink (-ELOOP),
 * or match an exclude pattern (-ENOENT) are rejected.
 * flags are the same as open(2) (O_CREAT is not supported yet).
 * Returns an fd on success, -errno on failure.
 */
int dfst_root_open(const struct dfst_root* root, const char* relpath, int flags);

/* An open directory inside a root, for listing its entries */
struct dfst_dir {
    DIR* dir;                     /* from fdopendir(3), or NULL */
    const struct dfst_root* root; /* for exclude patterns */
};

/*
 * Open the directory relpath ("." for the root itself) for listing.
 * The same rules as dfst_root_open() apply. Returns 0 on success, -errno on failure.
 * On failure d->dir is set to NULL, so dfst_dir_close() is always safe to call.
 */
int dfst_dir_open(struct dfst_dir* d, const struct dfst_root* root, const char* relpath);

/*
 * Read the next entry. ".", ".." and excluded entries are skipped.
 * On success *name is the entry name (valid until the next call) and *type is a DT_* value.
 * Returns 1 if an entry was read, 0 at the end, -errno on failure.
 */
int dfst_dir_next(struct dfst_dir* d, const char** name, unsigned char* type);

/* Close the directory. Safe to call more than once. */
void dfst_dir_close(struct dfst_dir* d);

#endif
