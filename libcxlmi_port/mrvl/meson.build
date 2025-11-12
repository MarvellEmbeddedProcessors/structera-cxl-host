inc_mrvl = include_directories('.', 'cxlmi')

sources_mrvl = [ 
    'cxlmi/mrvl_commands.c'
]

sources_rel = []
foreach src : sources
    sources_rel += '../src/' + src
endforeach

cxlmi_mrvl = library('cxlmi_mrvl',
    sources_rel,
    sources_mrvl,
    include_directories: [inc_mrvl, inc],
    dependencies: [libdbus_dep],
    link_with: [libccan],
    install: true,
    version: meson.project_version(),
    soversion: '0',
)

libcxlmi_mrvl_dep = declare_dependency(
    include_directories: inc_mrvl,
    link_with: cxlmi_mrvl,
)

install_headers('libcxlmi_mrvl.h', install_mode: mode)