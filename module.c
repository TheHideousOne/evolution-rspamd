#include "preferences.h"
#include <em-format/e-mail-formatter-extension.h>
#include <em-format/e-mail-part-headers.h>
#include "report.h"

typedef EMailFormatterExtension RspamdFormatter;
typedef EMailFormatterExtensionClass RspamdFormatterClass;
G_DEFINE_DYNAMIC_TYPE(RspamdFormatter, rspamd_formatter, E_TYPE_MAIL_FORMATTER_EXTENSION)

static const char *lookup(gpointer part, const char *name)
{
    return camel_medium_get_header(CAMEL_MEDIUM(part), name);
}

static gboolean format_report(EMailFormatterExtension *extension,
    EMailFormatter *formatter, EMailFormatterContext *context,
    EMailPart *part, GOutputStream *stream, GCancellable *cancel)
{
    if (context->mode != E_MAIL_FORMATTER_MODE_NORMAL &&
        context->mode != E_MAIL_FORMATTER_MODE_ALL_HEADERS)
        return FALSE;
    if (!score_enabled()) return FALSE;
    CamelMimePart *mime = e_mail_part_ref_mime_part(part);
    if (mime) {
        g_autoptr(GSettings) prefs = rspamd_settings();
        if (!prefs) { g_object_unref(mime); return FALSE; }
        g_autofree char *theme = g_settings_get_string(prefs, "theme");
        const GdkRGBA *bg = e_mail_formatter_get_color(formatter, E_MAIL_FORMATTER_COLOR_BODY);
        gboolean dark = g_str_equal(theme, "dark") ||
            (g_str_equal(theme, "auto") && bg && (bg->red + bg->green + bg->blue < 1.5));
        g_autofree char *low = score_color(prefs, 0, dark);
        g_autofree char *medium = score_color(prefs, 1, dark);
        g_autofree char *high = score_color(prefs, 2, dark);
        Appearance a = {dark, g_settings_get_boolean(prefs, "expand"),
                        g_settings_get_boolean(prefs, "credits"), low, medium, high};
        g_autofree char *html = render_with_options(lookup, mime, &a);
        if (html)
            g_output_stream_write_all(stream, html, strlen(html), NULL, cancel, NULL);
        g_object_unref(mime);
    }
    /* Continue the formatter chain so Evolution draws its standard headers. */
    return FALSE;
}

static void rspamd_formatter_class_init(RspamdFormatterClass *klass)
{
    static const char *types[] = { E_MAIL_PART_HEADERS_MIME_TYPE, NULL };
    klass->mime_types = types;
    klass->priority = G_PRIORITY_HIGH;
    klass->format = format_report;
}
static void rspamd_formatter_class_finalize(RspamdFormatterClass *klass) {}
static void rspamd_formatter_init(RspamdFormatter *self) {}

G_MODULE_EXPORT void e_module_load(GTypeModule *module)
{
    rspamd_formatter_register_type(module);
}
G_MODULE_EXPORT void e_module_unload(GTypeModule *module) {}
