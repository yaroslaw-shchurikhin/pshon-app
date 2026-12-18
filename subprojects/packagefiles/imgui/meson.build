project('imgui', 'cpp', meson_version : '>=1.3', version : '1.92.8', default_options : ['warning_level=0'])
sources = ['imgui.cpp', 'imgui_draw.cpp', 'imgui_tables.cpp', 'imgui_widgets.cpp']
deps = []
if get_option('example')
  sources += ['backends/imgui_impl_opengl3.cpp', 'backends/imgui_impl_sdl3.cpp']
  deps += dependency('sdl3', version : '>=3.2')
  if host_machine.system() == 'darwin'
    deps += dependency('appleframeworks', modules : ['OpenGL'])
  else
    deps += dependency('gl')
  endif
endif
inc = include_directories('.', 'backends')
lib = static_library('imgui', sources, include_directories : inc, dependencies : deps)
imgui_dep = declare_dependency(link_with : lib, dependencies : deps, include_directories : inc)
