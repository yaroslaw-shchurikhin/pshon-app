project('pshon-app', 'cpp', version : '1.0.0', meson_version : '>=1.3', default_options : ['cpp_std=c++20', 'warning_level=3'])
inc = include_directories('include')
pshon_app_dep = declare_dependency(include_directories : inc)
meson.override_dependency('pshon-app', pshon_app_dep)
with_ui = get_option('imgui').enabled() or get_option('example')
if with_ui
  ui = dependency('imgui', fallback : ['imgui', 'imgui_dep'])
  lib = static_library('pshon_app_imgui', 'src/imgui.cpp', dependencies : ui, include_directories : inc)
  pshon_app_imgui_dep = declare_dependency(link_with : lib, dependencies : [ui, pshon_app_dep])
  meson.override_dependency('pshon-app-imgui', pshon_app_imgui_dep)
endif
if get_option('example')
  executable('desktop', 'examples/desktop.cpp', dependencies : pshon_app_imgui_dep)
endif
if not get_option('tests').disable_auto_if(meson.is_subproject()).disabled()
  dt = dependency('doctest', fallback : ['doctest', 'doctest_dep'])
  thread_args = []
  if host_machine.system() == 'darwin'
    cpp = meson.get_compiler('cpp')
    probe = '''#include <thread>
  #include <stop_token>
  int main() { std::jthread worker([](std::stop_token) {}); }'''
    if not cpp.links(probe, args: ['-std=c++20'], name: 'C++20 cancellation')
      if not cpp.links(probe, args: ['-std=c++20', '-fexperimental-library'], name: 'libc++ experimental cancellation')
        error('C++20 jthread and stop_token support is required')
      endif
      thread_args = ['-fexperimental-library']
    endif
  endif
  test('pump', executable('pump_tests', 'tests/pump.cpp', cpp_args: thread_args, link_args: thread_args,
    dependencies : [dt, pshon_app_dep, dependency('threads')]))
  if with_ui
    test('session', executable('session_tests', 'tests/session.cpp', dependencies : [dt, pshon_app_imgui_dep]))
  endif
endif
