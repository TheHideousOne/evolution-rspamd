#pragma once
#include <gio/gio.h>
#define PLUGIN_ID "one.thehideous.rspamd"
static inline gboolean score_enabled(void)
{
    g_autoptr(GSettings) evo = g_settings_new("org.gnome.evolution");
    g_auto(GStrv) disabled = g_settings_get_strv(evo, "disabled-eplugins");
    return !g_strv_contains((const gchar *const *) disabled, PLUGIN_ID);
}
static const char *const keys[] = {"low", "medium", "high"};
static const char *const palette[2][3] = {
    {"#067647", "#975500", "#b42318"},
    {"#62dda5", "#ffcb72", "#ff9289"}
};
static inline char *score_color(GSettings *prefs, int index, gboolean dark)
{
    char *hex = g_settings_get_string(prefs, keys[index]);
    if (strlen(hex) == 7 && hex[0] == '#' && strspn(hex + 1, "0123456789abcdefABCDEF") == 6)
        return hex;
    g_free(hex);
    return g_strdup(palette[dark][index]);
}
