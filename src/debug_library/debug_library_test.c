/*
 * Copyright 2026 Toushun <toushun@hare.here>
 * SPDX-License-Identifier: MIT
 */

/* What the drivers print with libmesa-debug, and without it. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "compiler/spirv/nir_spirv.h"
#include "util/macros.h"
#include "util/u_debug_library.h"

static int
check(const char *what, const char *is, const char *wanted)
{
   if (strstr(is, wanted))
      return 0;
   fprintf(stderr, "%s: \"%s\", not \"%s\"\n", what, is, wanted);
   return 1;
}

int
main(int argc, char **argv)
{
   /* a module's header, and no instruction */
   static const uint32_t module[] = { 0x07230203, 0x00010000, 0, 1, 0 };
   char line[64] = "";
   char *text;
   size_t size;
   FILE *f;
   int failed = 0;

   if (argc < 2)
      return 1;

   f = util_debug_popen("echo from a command");
   if (f) {
      if (!fgets(line, sizeof(line), f) || pclose(f) != 0)
         return 1;
   }

   f = open_memstream(&text, &size);
   spirv_print_asm(f, module, ARRAY_SIZE(module));
   fclose(f);

   if (!strcmp(argv[1], "without")) {
      failed += check("command", line[0] ? "a line" : "nothing", "nothing");
      failed += check("SPIR-V", text, "without libmesa-debug");
   } else {
      failed += check("command", line, "from a command");
      failed += check("SPIR-V", text, !strcmp(argv[2], "spirv") ? "; SPIR-V" : "build against");
   }
   free(text);
   return failed;
}
