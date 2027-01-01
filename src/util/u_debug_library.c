/*
 * Copyright 2026 Toushun <toushun@hare.here>
 * SPDX-License-Identifier: MIT
 */

#include "u_debug_library.h"

#include "log.h"
#include "u_call_once.h"
#include "u_dlopen_note.h"

#define DEBUG_LIBRARY UTIL_DL_PREFIX "mesa-debug" UTIL_DL_EXT

U_DLOPEN_NOTE("debug", "Reports for debugging", "suggested", DEBUG_LIBRARY);

static struct util_dl_library *library;

static void
open_library(void)
{
   library = util_dl_open(DEBUG_LIBRARY);
   if (!library)
      mesa_logw("the report lacks what " DEBUG_LIBRARY " writes: %s",
                util_dl_error());
}

util_dl_proc
util_debug_library_function(const char *name)
{
   static util_once_flag once = UTIL_ONCE_FLAG_INIT;

   util_call_once(&once, open_library);
   return library ? util_dl_get_proc_address(library, name) : NULL;
}

FILE *
util_debug_popen(const char *command)
{
   FILE *(*debug_popen)(const char *) =
      (FILE *(*)(const char *))util_debug_library_function("mesa_debug_popen");

   return debug_popen ? debug_popen(command) : NULL;
}
