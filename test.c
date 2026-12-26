#include "report.h"
static const char *lookup(gpointer data, const char *name)
{
    const char **fields = data;
    for (; *fields; fields += 2)
        if (g_str_equal(*fields, name)) return fields[1];
    return NULL;
}
static char *rspamd_render(HeaderLookup lookup, gpointer data)
{
    Appearance a = {FALSE, FALSE, TRUE, "#067647", "#975500", "#b42318"};
    return render_with_options(lookup, data, &a);
}
int main(void)
{
    const char *fields[] = {"X-Spamd-Result",
        "default: False [6.90 / 6.00];\r\n\tRULE(7.00)[<img>]; GOOD(-0.10)[]",
        "X-Spam-Score", "-1", NULL};
    g_autofree char *html = rspamd_render(lookup, fields);
    g_assert_nonnull(strstr(html, "6.90 / 6.00"));
    g_assert_nonnull(strstr(html, "At or above"));
    g_assert_nonnull(strstr(html, "&lt;img&gt;"));
    g_assert_nonnull(strstr(html, "GOOD"));
    g_assert_null(strstr(html, "<img>"));
    g_assert_nonnull(strstr(html, "Bragi Austfjörð · The Hideous One LTD"));
    g_assert_nonnull(strstr(html, "href='https://thehideous.one/'"));
    g_assert_nonnull(strstr(html, "href='https://github.com/TheHideousOne'"));
    Appearance dark = {TRUE, TRUE, FALSE, "#123456", "#234567", "#345678"};
    g_autofree char *custom = render_with_options(lookup, fields, &dark);
    g_assert_nonnull(strstr(custom, "<details open"));
    g_assert_nonnull(strstr(custom, "#252b35"));
    g_assert_nonnull(strstr(custom, "#345678"));
    g_assert_nonnull(strstr(custom, "#123456"));
    g_assert_null(strstr(custom, "<footer"));
    fields[1] = "invalid";
    g_autofree char *fallback = rspamd_render(lookup, fields);
    g_assert_nonnull(strstr(fallback, "-1"));
    fields[2] = NULL;
    g_assert_null(rspamd_render(lookup, fields));
    const char *cases[][5] = {
        {"X-Spam-Status","No, score=-2.3 required=5.0 tests=A",NULL,NULL,"-2.3 / 5.0"},
        {"X-Rspamd-Score","0.5","X-Rspamd-Report","SOME_RULE(0.5)","SOME_RULE"},
        {"X-Spam-Score","0","X-Spam-Report","<script>","&lt;script&gt;"},
        {"X-MailScanner-SpamCheck","SpamAssassin (score=1.5, required 5)",NULL,NULL,"1.5"}
    };
    for (unsigned i=0; i<G_N_ELEMENTS(cases); i++) {
        const char *input[] = {cases[i][0],cases[i][1],cases[i][2],cases[i][3],NULL};
        g_autofree char *out = rspamd_render(lookup, input);
        g_assert_nonnull(out);
        g_assert_nonnull(strstr(out, cases[i][4]));
    }
    return 0;
}
