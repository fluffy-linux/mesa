/*
 * Copyright 2026 Toushun <toushun@hare.here>
 * SPDX-License-Identifier: MIT
 */

#include "u_debug_library.h"

#include <stdint.h>

#include "log.h"
#include "u_call_once.h"

#define DEBUG_LIBRARY UTIL_DL_PREFIX "mesa-debug" UTIL_DL_EXT

/* List the library in an ELF note, so that what packages a driver can tell
 * without running it; see
 * https://uapi-group.org/specifications/specs/elf_dlopen_metadata/.
 */
#ifdef __ELF__
#define DLOPEN_NOTE \
   "[{\"feature\":\"debug\",\"description\":\"Reports for debugging\"," \
   "\"priority\":\"suggested\",\"soname\":[\"" DEBUG_LIBRARY "\"]}]"
static const struct {
   uint32_t namesz, descsz, type;
   char name[4];
   char desc[(sizeof DLOPEN_NOTE + 3) / 4 * 4];
} dlopen_note
   __attribute__((used, section(".note.dlopen"), aligned(4)))
   = { 4, sizeof DLOPEN_NOTE, 0x407c0c0a, "FDO", DLOPEN_NOTE };
#endif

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
