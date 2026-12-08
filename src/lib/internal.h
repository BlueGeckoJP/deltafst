#ifndef DFST_INTERNAL_H
#define DFST_INTERNAL_H

#include "deltafst.h"

/* True if any component of relpath matches an exclude pattern of root */
bool dfst_is_excluded(const struct dfst_root* root, const char* relpath);

#endif
