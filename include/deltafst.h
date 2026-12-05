#ifndef DELTAFST_H
#define DELTAFST_H

/* Return libdeltafst's version string (example: "0.1.0") */
const char* dfst_version(void);

/* The top-level directory the AI is allowed to touch */
struct dfst_root {
    int fd;
};

/*
 * Open the directory at path as a root. Returns 0 on success, -errno on failure.
 * On failure root->fd is set to -1, so dfst_root_close() is always safe to call.
 */
int dfst_root_init(struct dfst_root* root, const char* path);

/* Close the root. Safe to call more than once. */
void dfst_root_close(struct dfst_root* root);

/*
 * Open relpath relative to the root. Paths that escape the root are rejected.
 * flags are the same as open(2) (O_CREAT is not supported yet).
 * Returns an fd on success, -errno on failure (-EXDEV if the path escapes the root).
 */
int dfst_root_open(const struct dfst_root* root, const char* relpath, int flags);

#endif
