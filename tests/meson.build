m_dep = meson.get_compiler('c').find_library('m', required: true)
inc = include_directories('../include')

test_srcs = {
    'endian'    : 'test_endian.c',
    'slice'     : 'test_slice.c',
    'entropy'   : 'test_entropy.c',
    'signature' : 'test_signature.c',
    'pattern'   : 'test_pattern.c',
    'strings'   : 'test_strings.c',
    'hexedit'   : 'test_hexedit.c',
    'file'      : 'test_file.c',
}

foreach name, src : test_srcs
    exe = executable('test_' + name,
        src,
        include_directories : inc,
        link_with : shared_lib,
        dependencies : [m_dep],
    )
    test(name, exe)
endforeach
