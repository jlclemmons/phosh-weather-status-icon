/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <gio/gio.h>

#include "weather-status-icon.h"

/*
 * Not shipped by libphosh-0.45-dev's public headers (it's generated
 * in-tree from plugins/phosh-plugin.h.in), so we mirror the literal
 * string phosh's plugin loader registers status-icon plugins under.
 */
#define PHOSH_PLUGIN_EXTENSION_POINT_STATUS_ICON_WIDGET "phosh-status-icon-widget"

char **g_io_phosh_plugin_weather_status_icon_query (void);


void
g_io_module_load (GIOModule *module)
{
  g_type_module_use (G_TYPE_MODULE (module));

  g_io_extension_point_implement (PHOSH_PLUGIN_EXTENSION_POINT_STATUS_ICON_WIDGET,
                                   PHOSH_TYPE_WEATHER_STATUS_ICON,
                                   PLUGIN_NAME,
                                   10);
}


void
g_io_module_unload (GIOModule *module)
{
}


char **
g_io_phosh_plugin_weather_status_icon_query (void)
{
  char *extension_points[] = {PHOSH_PLUGIN_EXTENSION_POINT_STATUS_ICON_WIDGET, NULL};

  return g_strdupv (extension_points);
}
