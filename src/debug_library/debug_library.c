/*
 * Copyright 2026 Toushun <toushun@hare.here>
 * SPDX-License-Identifier: MIT
 */

/* libmesa-debug, which the drivers open to write a report: see
 * src/util/u_debug_library.h.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "util/macros.h"

#ifdef HAVE_SPIRV_TOOLS
#include <spirv-tools/libspirv.h>
#endif /* HAVE_SPIRV_TOOLS */

PUBLIC FILE *
mesa_debug_popen(const char *command);

PUBLIC void
mesa_debug_print_spirv(FILE *fp, const uint32_t *words, size_t word_count,
                       bool color, bool offsets);

FILE *
mesa_debug_popen(const char *command)
{
   return popen(command, "r");
}

void
mesa_debug_print_spirv(FILE *fp, const uint32_t *words, size_t word_count,
                       bool color, bool offsets)
{
#ifdef HAVE_SPIRV_TOOLS
   spv_context ctx = spvContextCreate(SPV_ENV_UNIVERSAL_1_6);

   spv_binary_to_text_options_t options =
      SPV_BINARY_TO_TEXT_OPTION_INDENT |
      SPV_BINARY_TO_TEXT_OPTION_FRIENDLY_NAMES;

   if (color)
      options |= SPV_BINARY_TO_TEXT_OPTION_COLOR;

   if (offsets)
      options |= SPV_BINARY_TO_TEXT_OPTION_SHOW_BYTE_OFFSET;

   spv_text text = NULL;
   spv_diagnostic diagnostic = NULL;
   spv_result_t res = spvBinaryToText(ctx, words, word_count, options,
                                      &text, &diagnostic);
   if (res == SPV_SUCCESS) {
      fprintf(fp, "SPIR-V assembly:\n");
      fwrite(text->str, 1, text->length, fp);
   } else {
      fprintf(fp, "Failed to disassemble SPIR-V:\n");
      spvDiagnosticPrint(diagnostic);
      spvDiagnosticDestroy(diagnostic);
   }

   spvTextDestroy(text);
#else
   fprintf(fp, "Cannot dump SPIR-V assembly. "
               "You need to build against SPIR-V tools.\n");
#endif /* HAVE_SPIRV_TOOLS */
}
