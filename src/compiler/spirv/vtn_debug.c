/*
 * Copyright © 2024 Collabora, Ltd.
 * SPDX-License-Identifier: MIT
 *
 * File originally authored by: Faith Ekstrand <faith@gfxstrand.net>
 */

#include "vtn_private.h"

#include "util/u_debug_library.h"

void
spirv_print_asm(FILE *fp, const uint32_t *words, size_t word_count)
{
   void (*print)(FILE *, const uint32_t *, size_t, bool, bool) =
      (void (*)(FILE *, const uint32_t *, size_t, bool, bool))
      util_debug_library_function("mesa_debug_print_spirv");

   if (print)
      print(fp, words, word_count, MESA_SPIRV_DEBUG(COLOR), MESA_SPIRV_DEBUG(OFFSETS));
   else
      fprintf(fp, "Cannot dump SPIR-V assembly without libmesa-debug.\n");
}
