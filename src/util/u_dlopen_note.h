/*
 * Copyright 2026 Toushun <toushun@hare.here>
 * SPDX-License-Identifier: MIT
 */

#ifndef U_DLOPEN_NOTE_H
#define U_DLOPEN_NOTE_H

#include <stdint.h>

/**
 * Lists a library that is opened late in an ELF note, so that what packages a
 * driver can tell without running it: see
 * https://uapi-group.org/specifications/specs/elf_dlopen_metadata/.
 *
 * One a file, outside all functions.  All four are string literals; priority is
 * "required", "recommended" or "suggested".
 */
#ifdef __ELF__
#define U_DLOPEN_NOTE(feature, description, priority, soname)               \
   static const struct {                                                     \
      uint32_t namesz, descsz, type;                                         \
      char name[4];                                                          \
      char desc[(sizeof U_DLOPEN_JSON(feature, description, priority,        \
                                      soname) + 3) / 4 * 4];                 \
   } dlopen_note                                                             \
      __attribute__((used, section(".note.dlopen"), aligned(4))) = {         \
         4,                                                                  \
         sizeof U_DLOPEN_JSON(feature, description, priority, soname),       \
         0x407c0c0a,                                                         \
         "FDO",                                                              \
         U_DLOPEN_JSON(feature, description, priority, soname),              \
      }
#define U_DLOPEN_JSON(feature, description, priority, soname)                \
   "[{\"feature\":\"" feature "\",\"description\":\"" description "\","      \
   "\"priority\":\"" priority "\",\"soname\":[\"" soname "\"]}]"
#else
#define U_DLOPEN_NOTE(feature, description, priority, soname)                \
   struct u_no_dlopen_note
#endif

#endif /* U_DLOPEN_NOTE_H */
