#include <gtk/gtk.h>
#include "preferences.h"

static void save_color(GtkColorButton *button, GSettings *prefs)
{
    GdkRGBA c;
    gtk_color_chooser_get_rgba(GTK_COLOR_CHOOSER(button), &c);
    char hex[8];
    g_snprintf(hex, sizeof hex, "#%02x%02x%02x", (unsigned)(255*c.red+.5),
               (unsigned)(255*c.green+.5), (unsigned)(255*c.blue+.5));
    g_settings_set_string(prefs, g_object_get_data(G_OBJECT(button), "key"), hex);
}

static void refresh_colors(GSettings *prefs, const char *key, GtkWidget *grid)
{
    g_autofree char *theme = g_settings_get_string(prefs, "theme");
    gboolean dark = g_str_equal(theme, "dark");
    for (int i=0; i<3; i++) {
        GtkWidget *button = gtk_grid_get_child_at(GTK_GRID(grid), 1, i+3);
        g_autofree char *hex = score_color(prefs, i, dark);
        GdkRGBA color;
        gdk_rgba_parse(&color, hex);
        gtk_color_chooser_set_rgba(GTK_COLOR_CHOOSER(button), &color);
    }
}

static void reset_colors(GtkButton *button, GSettings *prefs)
{
    for (int i=0; i<3; i++) g_settings_reset(prefs, keys[i]);
}

G_MODULE_EXPORT GtkWidget *e_plugin_lib_get_configure_widget(gpointer plugin)
{
    GSettings *prefs = rspamd_settings();
    if (!prefs) return gtk_label_new("Rspamd settings unavailable");
    GtkWidget *box = gtk_grid_new();
    GtkGrid *grid = GTK_GRID(box);
    g_object_set_data_full(G_OBJECT(box), "prefs", prefs, g_object_unref);
    gtk_grid_set_column_spacing(grid, 16);
    gtk_grid_set_row_spacing(grid, 8);
    gtk_container_set_border_width(GTK_CONTAINER(grid), 10);
    GtkWidget *theme = gtk_combo_box_text_new();
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(theme), "auto", "Follow Evolution");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(theme), "light", "Light");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(theme), "dark", "Dark");
    g_settings_bind(prefs, "theme", theme, "active-id", G_SETTINGS_BIND_DEFAULT);
    gtk_grid_attach(grid, gtk_label_new("Score panel theme"), 0, 0, 1, 1);
    gtk_grid_attach(grid, theme, 1, 0, 1, 1);
    const char *labels[] = {"Expand details automatically", "Show author credits"};
    for (int i=0; i<2; i++) {
        GtkWidget *check = gtk_check_button_new_with_label(labels[i]);
        g_settings_bind(prefs, i ? "credits" : "expand", check, "active", G_SETTINGS_BIND_DEFAULT);
        gtk_grid_attach(grid, check, 0, 1+i, 2, 1);
    }
    const char *levels[] = {"Zero or negative", "Positive below threshold or unrated", "At or above threshold"};
    for (int i=0; i<3; i++) {
        GtkWidget *button = gtk_color_button_new();
        g_object_set_data(G_OBJECT(button), "key", (gpointer) keys[i]);
        g_signal_connect_object(button, "color-set", G_CALLBACK(save_color), prefs, 0);
        GtkWidget *label = gtk_label_new(levels[i]);
        gtk_widget_set_halign(label, GTK_ALIGN_START);
        gtk_grid_attach(grid, label, 0, i+3, 1, 1);
        gtk_grid_attach(grid, button, 1, i+3, 1, 1);
    }
    GtkWidget *reset = gtk_button_new_with_label("Restore theme colors");
    g_signal_connect_object(reset, "clicked", G_CALLBACK(reset_colors), prefs, 0);
    gtk_grid_attach(grid, reset, 0, 6, 2, 1);
    gtk_grid_attach(grid, gtk_label_new("Reopen a message to see changes."), 0, 7, 2, 1);
    g_signal_connect_object(prefs, "changed", G_CALLBACK(refresh_colors), box, 0);
    refresh_colors(prefs, NULL, box);
    gtk_widget_show_all(box);
    return box;
}
