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

static inline GSettings *rspamd_settings(void)
{
#ifdef RSPAMD_FLATPAK_EXTENSION
    g_autoptr(GError) error = NULL;
    g_autoptr(GSettingsSchemaSource) source = g_settings_schema_source_new_from_directory(
        "/app/evolution/extensions/rspamd/share/evolution-rspamd/schemas",
        g_settings_schema_source_get_default(), FALSE, &error);
    if (!source) {
        g_warning("Rspamd settings unavailable: %s", error->message);
        return NULL;
    }
    g_autoptr(GSettingsSchema) schema = g_settings_schema_source_lookup(source, PLUGIN_ID, FALSE);
    return schema ? g_settings_new_full(schema, NULL, NULL) : NULL;
#else
    return g_settings_new(PLUGIN_ID);
#endif
}
