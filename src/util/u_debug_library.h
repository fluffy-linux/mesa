/*
 * Copyright 2026 Toushun <toushun@hare.here>
 * SPDX-License-Identifier: MIT
 */

#ifndef U_DEBUG_LIBRARY_H
#define U_DEBUG_LIBRARY_H

#include <stdio.h>

#include "u_dl.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * A function of libmesa-debug, or NULL if the library isn't there.
 *
 * What the drivers only need to write a report (a shell for the commands of
 * which they print the output, SPIRV-Tools) is in that library, opened when the
 * first report wants it: src/debug_library.
 */
util_dl_proc
util_debug_library_function(const char *name);

/**
 * popen(command, "r"), by libmesa-debug, or NULL.
 */
FILE *
util_debug_popen(const char *command);

#ifdef __cplusplus
}
#endif

#endif /* U_DEBUG_LIBRARY_H */
