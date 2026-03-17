project('argus', 'c',
  version : '0.1.0',
  license : 'LGPL-3.0-or-later',
  default_options : [
    'c_std=c11',
    'warning_level=2',
  ])

cc = meson.get_compiler('c')
m_dep = cc.find_library('m', required: true)

inc = include_directories('include')

sources = files(
  'src/file.c',
  'src/slice.c',
  'src/entropy.c',
  'src/signature.c',
  'src/pattern.c',
  'src/strings.c',
  'src/hexedit.c',
)

shared_lib = shared_library('argus',
  sources,
  include_directories : inc,
  dependencies : [m_dep],
  version : meson.project_version(),
  install : true,
)

if get_option('static')
  static_library('argus',
    sources,
    include_directories : inc,
    dependencies : [m_dep],
    install : true,
  )
endif

install_headers(
  'include/argus/argus.h',
  'include/argus/file.h',
  'include/argus/slice.h',
  'include/argus/endian.h',
  'include/argus/entropy.h',
  'include/argus/signature.h',
  'include/argus/pattern.h',
  'include/argus/strings.h',
  'include/argus/hexedit.h',
  subdir : 'argus',
)

subdir('tests')

pkgconfig = import('pkgconfig')
pkgconfig.generate(shared_lib,
  name : 'libargus',
  filebase : 'argus',
  description : 'Binary and hex file analysis library',
  subdirs : 'argus',
  libraries : ['-lm'],
)
