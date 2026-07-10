project('phosh-weather-status-icon', 'c',
  version: '0.1.0',
  meson_version: '>=0.59.0',
  default_options: ['warning_level=1'],
)

gnome = import('gnome')

gtk_dep      = dependency('gtk+-3.0', version: '>=3.22')
glib_dep     = dependency('glib-2.0', version: '>=2.68')
gobject_dep  = dependency('gobject-2.0')
gio_dep      = dependency('gio-2.0')
libphosh_dep = dependency('libphosh-0.45')
gweather_dep = dependency('gweather4')
geoclue_dep  = dependency('libgeoclue-2.0')

# Must match the directory phosh's own plugin-loader scans (PHOSH_PLUGINS_DIR,
# baked into phosh at its own build time as ${prefix}/${libdir}/phosh/plugins).
# Configure this project with the same --prefix phosh itself used (/usr on
# FuriOS) or the plugin will be installed somewhere phosh never looks.
plugins_dir = get_option('prefix') / get_option('libdir') / 'phosh' / 'plugins'

plugin_dep = declare_dependency(
  dependencies: [gtk_dep, glib_dep, gobject_dep, gio_dep, libphosh_dep, gweather_dep, geoclue_dep],
)

name = 'weather-status-icon'

resources = gnome.compile_resources(
  'phosh-plugin-weather-status-icon-resources',
  'phosh-plugin-weather-status-icon.gresources.xml',
  c_name: 'phosh_plugin_weather_status_icon',
)

sources = files(
  'phosh-plugin-weather-status-icon.c',
  'weather-status-icon.c',
)

shared_module(
  'phosh-plugin-' + name,
  sources,
  resources,
  c_args: [
    '-DG_LOG_DOMAIN="phosh-plugin-@0@"'.format(name),
    '-DPLUGIN_NAME="@0@"'.format(name),
  ],
  dependencies: plugin_dep,
  install: true,
  install_dir: plugins_dir,
)

pluginconf = configuration_data()
pluginconf.set('name', name)
pluginconf.set('plugins_dir', plugins_dir)

configure_file(
  input: name + '.plugin.in',
  output: name + '.plugin',
  configuration: pluginconf,
  install: true,
  install_dir: plugins_dir,
)
