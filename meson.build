project(
  'deltafst',
  'c',
  version: '0.1.0',
  meson_version: '>=1.4',
  default_options: [
    'c_std=gnu23',
    'warning_level=2',
    'buildtype=debug',
  ],
)

add_project_arguments('-D_GNU_SOURCE', language: 'c')

inc = include_directories('include')

libdeltafst = static_library(
  'deltafst',
  'src/lib/deltafst.c',
  'src/lib/root.c',
  'src/lib/dir.c',
  include_directories: inc,
  c_args: ['-DDFST_VERSION="@0@"'.format(meson.project_version())],
)

executable(
  'deltafst',
  'src/cli/main.c',
  include_directories: inc,
  link_with: libdeltafst,
)

executable(
  'deltafst-mcp',
  'src/mcp/main.c',
  include_directories: inc,
  link_with: libdeltafst,
)

test_root = executable(
  'test_root',
  'tests/test_root.c',
  include_directories: inc,
  link_with: libdeltafst,
)
test(
  'root',
  test_root,
  args: [meson.current_source_dir() / 'tests' / 'fixtures' / 'root'],
)

test_dir = executable(
  'test_dir',
  'tests/test_dir.c',
  include_directories: inc,
  link_with: libdeltafst,
)
test(
  'dir',
  test_dir,
  args: [meson.current_source_dir() / 'tests' / 'fixtures' / 'root'],
)
