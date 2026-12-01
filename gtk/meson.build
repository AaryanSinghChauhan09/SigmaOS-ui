# libsigmaos-gtk: SigmaOS UI for GTK 4 (and, through GObject Introspection, Python, GJS, Vala and
# Rust). Built into build/gtk by gtk/build.
project('sigmaos-gtk', 'c',
  version: '0.1.0',
  license: 'MIT',
  meson_version: '>= 1.1',
  default_options: ['c_std=gnu11', 'warning_level=2', 'buildtype=debugoptimized'])

api = '1'
fs = import('fs')
gnome = import('gnome')
pkgconfig = import('pkgconfig')
python = find_program('python3')
cc = meson.get_compiler('c')

add_project_arguments(
  cc.get_supported_arguments(['-Wno-unused-parameter', '-Wno-missing-field-initializers', '-Wno-sign-compare',
                              '-Wno-cast-function-type', '-Werror=implicit-function-declaration']),
  language: 'c')

gtk_dep = dependency('gtk4', version: '>= 4.14')
adw_dep = dependency('libadwaita-1', version: '>= 1.6')
json_dep = dependency('json-glib-1.0')
theme_dep = dependency('sigmaos-theme')
gio_unix_dep = dependency('gio-unix-2.0')
m_dep = cc.find_library('m', required: false)

# Where libsigmaos-theme lives, so uninstalled binaries find it without LD_LIBRARY_PATH.
theme_libdir = theme_dep.get_variable(pkgconfig: 'libdir')

list = {}
foreach what : ['src', 'headers', 'sections', 'tests']
  list += { what: run_command(python, 'gen.py', 'list', what, check: true).stdout().strip().split('\n') }
endforeach

version_h = configure_file(
  output: 'sigmaos-version.h',
  configuration: { 'VERSION': meson.project_version() },
  input: 'src/sigmaos-version.h.in')

public_headers = files(list['headers'])
umbrella = custom_target('sigmaos-gtk.h',
  output: 'sigmaos-gtk.h',
  input: public_headers,
  command: [python, files('gen.py'), 'umbrella', '@OUTPUT@', '@INPUT@'],
  install: true,
  install_dir: get_option('includedir') / 'sigmaos-gtk-' + api)
types_c = custom_target('sigmaos-types.c',
  output: 'sigmaos-types.c',
  input: public_headers,
  command: [python, files('gen.py'), 'types', '@OUTPUT@', '@INPUT@'])

deps = [gtk_dep, adw_dep, json_dep, theme_dep, gio_unix_dep, m_dep]
inc = include_directories('src', '.')

lib = shared_library('sigmaos-gtk-' + api,
  files(list['src']), umbrella, types_c, version_h,
  dependencies: deps,
  include_directories: inc,
  c_args: ['-DSIGMAOS_GTK_COMPILATION', '-DG_LOG_DOMAIN="sigmaos-gtk"'],
  gnu_symbol_visibility: 'default',
  version: '0.1.0',
  soversion: '0',
  build_rpath: theme_libdir,
  install: true)

sigmaos_gtk_dep = declare_dependency(
  link_with: lib,
  include_directories: inc,
  sources: [umbrella, version_h],
  dependencies: [gtk_dep, adw_dep, json_dep, theme_dep])

install_headers(public_headers, version_h, subdir: 'sigmaos-gtk-' + api)

pkgconfig.generate(lib,
  name: 'sigmaos-gtk-' + api,
  filebase: 'sigmaos-gtk-' + api,
  description: 'SigmaOS UI for GTK 4: the live SigmaOS theme and the component kit',
  subdirs: 'sigmaos-gtk-' + api,
  requires: ['gtk4', 'libadwaita-1', 'json-glib-1.0', 'sigmaos-theme'])

# GObject Introspection: SigmaOS-1.gir and .typelib, when g-ir-scanner is here.
scanner = find_program('g-ir-scanner', required: get_option('introspection'))
have_gi = scanner.found()
if have_gi
  gir = gnome.generate_gir(lib,
    sources: [public_headers, files(list['src']), umbrella, version_h],
    namespace: 'SigmaOS',
    nsversion: api,
    identifier_prefix: 'SigmaOS',
    symbol_prefix: 'sigmaos',
    export_packages: 'sigmaos-gtk-' + api,
    includes: ['Gtk-4.0'],
    header: 'sigmaos-gtk.h',
    extra_args: ['-DSIGMAOS_GTK_COMPILATION', '--quiet', '--warn-all'],
    dependencies: deps,
    install: true)
  vapigen = find_program('vapigen', required: false)
  if vapigen.found()
    gnome.generate_vapi('sigmaos-gtk-' + api,
      sources: gir[0],
      packages: ['gtk4'],
      install: true)
  endif
endif

# The gallery, the tests and the live test: build/gtk/sigmaos-gtk-*.
sections_c = custom_target('gallery-sections.c',
  output: 'gallery-sections.c',
  input: files(list['sections']),
  command: [python, files('gen.py'), 'sections', '@OUTPUT@', '@INPUT@'])

support = static_library('sigmaos-gtk-support',
  'gallery/headless.c', 'tests/drive.c',
  dependencies: [sigmaos_gtk_dep, gtk_dep],
  include_directories: include_directories('gallery', 'tests'))

executable('sigmaos-gtk-gallery',
  'gallery/main.c', 'gallery/gallery.c', files(list['sections']), sections_c,
  dependencies: [sigmaos_gtk_dep, gtk_dep, m_dep],
  include_directories: include_directories('gallery', 'tests'),
  link_with: support,
  build_rpath: theme_libdir,
  install: true)

executable('sigmaos-gtk-headless',
  'gallery/headless-run.c',
  dependencies: [gtk_dep],
  include_directories: include_directories('gallery'),
  link_with: support,
  build_rpath: theme_libdir,
  install: true)

executable('sigmaos-gtk-tests',
  'tests/main.c', files(list['tests']),
  dependencies: [sigmaos_gtk_dep, gtk_dep, m_dep],
  include_directories: include_directories('gallery', 'tests'),
  link_with: support,
  build_rpath: theme_libdir)

executable('sigmaos-gtk-live-test',
  'tests/live.c',
  dependencies: [sigmaos_gtk_dep, gtk_dep, m_dep],
  include_directories: include_directories('gallery', 'tests'),
  link_with: support,
  build_rpath: theme_libdir)

summary({ 'introspection': have_gi, 'libsigmaos-theme': theme_libdir })
