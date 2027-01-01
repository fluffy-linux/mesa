# Copyright 2026 Toushun <toushun@hare.here>
# SPDX-License-Identifier: MIT

libmesa_debug = shared_library(
  'mesa-debug',
  'debug_library.c',
  include_directories : [inc_include, inc_src],
  c_args : [c_msvc_compat_args],
  gnu_symbol_visibility : 'hidden',
  dependencies : [dep_spirv_tools],
  install : true,
)

if with_tests
  debug_library_test = executable(
    'debug_library_test',
    'debug_library_test.c',
    include_directories : [inc_include, inc_src],
    c_args : [c_msvc_compat_args],
    dependencies : [idep_vtn, idep_nir, idep_mesautil],
  )
  test(
    'debug_library',
    debug_library_test,
    args : ['with', dep_spirv_tools.found() ? 'spirv' : 'no-spirv'],
    suite : ['debug_library'],
    depends : libmesa_debug,
    env : ['LD_LIBRARY_PATH=' + meson.current_build_dir()],
  )
  test(
    'debug_library_missing',
    debug_library_test,
    args : ['without'],
    suite : ['debug_library'],
  )
endif
