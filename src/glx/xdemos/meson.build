inc_xdemos = include_directories('.')

glxinfo_files = files(
  'glxinfo.c',
  'glinfo_common.c',
)

x11_dep = dependency('x11', required: true)

executable('glxinfo', glxinfo_files,
  install : true,
  #c_args : gl_lib_cargs,
  link_args : [ld_args_bsymbolic, ld_args_gc_sections, extra_ld_args_libgl, '-lm'],
  link_with : [libgl, glx_gallium_link],
  include_directories : [ inc_src, inc_include, inc_mesa, inc_glx],
  dependencies : [x11_dep]
)

executable('glxgears', 'glxgears.c',
  install : true,
  #c_args : gl_lib_cargs,
  link_args : [ld_args_bsymbolic, ld_args_gc_sections, extra_ld_args_libgl, '-lm'],
  link_with : [libgl, glx_gallium_link],
  include_directories : [inc_src, inc_include, inc_mesa, inc_glx],
  dependencies : [x11_dep]
)

man_dir = get_option('prefix') + '/share/man/man1'
install_data(['glxinfo.1', 'glxgears.1'],
             install_dir : man_dir
)

