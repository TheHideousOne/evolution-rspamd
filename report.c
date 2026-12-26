#include "report.h"

#define NUMBER "[+-]?[0-9]{1,8}(?:\\.[0-9]{1,8})?"
#define PAIR "(" NUMBER ")\\s*/\\s*(" NUMBER ")"
static const struct {
    const char *name, *pattern, *report;
} sources[] = {
    {"X-Spamd-Result", "\\[\\s*" PAIR "\\s*\\]", NULL},
    {"X-Spam-Score", "^\\s*(" NUMBER ")(?:\\s*/\\s*(" NUMBER "))?(?=\\s|$)", "X-Spam-Report"},
    {"X-Rspamd-Score", "^\\s*(" NUMBER ")(?:\\s*/\\s*(" NUMBER "))?(?=\\s|$)", "X-Rspamd-Report"},
    {"X-Spam-Status", "\\b(?:score|hits)=(" NUMBER ")(?=\\s|,|$)(?:.*?required=(" NUMBER "))?", NULL},
    {"X-MailScanner-SpamCheck", "\\bscore[ =]+(" NUMBER ")(?=\\s|,|\\)|$)", NULL}
};

static char *header(HeaderLookup lookup, gpointer data, const char *name)
{
    const char *raw = lookup(data, name);
    if (!raw || strlen(raw) > 65536)
        return NULL;
    char *clean = g_utf8_make_valid(raw, -1);
    return g_strdelimit(clean, "\r\n\t", ' ');
}

static void append_rules(GString *html, const char *report, const Appearance *a)
{
    g_autoptr(GRegex) rule = g_regex_new(
        "(?:^|[\\s;,])([A-Za-z0-9_.:-]{1,100})\\s*\\((" NUMBER ")\\)"
        "(?:\\[([^]]{0,1024})\\])?", 0, 0, NULL);
    g_autoptr(GMatchInfo) match = NULL;
    g_regex_match(rule, report, 0, &match);
    unsigned count = 0;
    while (g_match_info_matches(match) && count < 150) {
        g_autofree char *name = g_match_info_fetch(match, 1);
        g_autofree char *weight = g_match_info_fetch(match, 2);
        g_autofree char *options = g_match_info_fetch(match, 3);
        double value = g_ascii_strtod(weight, NULL);
        const char *color = value > 0 ? a->high : value < 0 ? a->low : "inherit";
        g_autofree char *row = g_markup_printf_escaped(
            "<div><b style=\"color:%s\">%s</b> &nbsp; %s &nbsp; %s</div>",
            color, weight, name, options ? options : "");
        g_string_append(html, row);
        count++;
        g_match_info_next(match, NULL);
    }
    if (g_match_info_matches(match))
        g_string_append(html, "<div>Additional rules omitted</div>");
    if (!count) {
        g_autofree char *escaped = g_markup_escape_text(report, -1);
        g_string_append(html, escaped);
    }
}

char *render_with_options(HeaderLookup lookup, gpointer data, const Appearance *a)
{
    for (unsigned i = 0; i < G_N_ELEMENTS(sources); i++) {
        g_autofree char *raw = header(lookup, data, sources[i].name);
        if (!raw) continue;
        g_autoptr(GRegex) regex = g_regex_new(sources[i].pattern, G_REGEX_CASELESS, 0, NULL);
        g_autoptr(GMatchInfo) match = NULL;
        if (!g_regex_match(regex, raw, 0, &match)) continue;
        g_autofree char *score = g_match_info_fetch(match, 1);
        g_autofree char *limit = g_regex_get_capture_count(regex) > 1 ?
            g_match_info_fetch(match, 2) : NULL;
        double value = g_ascii_strtod(score, NULL);
        gboolean known = limit && *limit;
        gboolean over = known && value >= g_ascii_strtod(limit, NULL);
        const char *accent = over ? a->high : value > 0 ? a->medium : a->low;
        g_autofree char *report = sources[i].report ? header(lookup, data, sources[i].report) : NULL;
        GString *html = g_string_new(NULL);
        g_string_append_printf(html,
            "<details%s style=\"background:%s;color:%s;border-left:4px solid %s;"
            "padding:8px 12px;margin:6px 0;overflow-wrap:anywhere\">"
            "<summary style=\"cursor:pointer\"><b>Spam score &nbsp; %s%s%s</b>%s"
            " &nbsp; <small>%s</small></summary>",
            a->expand ? " open" : "", a->dark ? "#252b35" : "#f3f5f8",
            a->dark ? "#edf2fa" : "#243047", accent, score, known ? " / " : "", known ? limit : "",
            over ? " &nbsp; At or above threshold" : "", sources[i].name);
        append_rules(html, report ? report : raw, a);
        if (a->credits) g_string_append(html,
            "<footer style='margin-top:8px;padding-top:6px;border-top:1px solid #ccd3de'>"
            "<small>Evolution Rspamd by Bragi Austfjörð · The Hideous One LTD · "
            "<a style='color:inherit' href='https://thehideous.one/'>Website</a> · "
            "<a style='color:inherit' href='https://github.com/TheHideousOne'>GitHub</a></small>"
            "</footer>");
        g_string_append(html, "</details>");
        return g_string_free(html, FALSE);
    }
    return NULL;
}
