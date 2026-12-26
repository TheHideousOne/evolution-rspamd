#pragma once
#include <glib.h>
typedef const char *(*HeaderLookup)(gpointer data, const char *name);
typedef struct {
    gboolean dark, expand, credits;
    const char *low, *medium, *high;
} Appearance;
char *render_with_options(HeaderLookup lookup, gpointer data, const Appearance *a);
