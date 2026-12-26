MODULE = module-rspamd.so
MODULEDIR ?= $(shell pkg-config --variable=moduledir evolution-shell-3.0)
PLUGINDIR ?= $(shell pkg-config --variable=privlibdir evolution-shell-3.0)/plugins
SCHEMADIR ?= /usr/share/glib-2.0/schemas
SCHEMA = one.thehideous.rspamd.gschema.xml
CFLAGS ?= -O2 -Wall
all: $(MODULE)

$(MODULE): module.c config.c report.c report.h preferences.h
	pkg-config --exists evolution-mail-3.0
	$(CC) $(CFLAGS) -DLIBICAL_GLIB_UNSTABLE_API -fPIC -shared -o $@ module.c config.c report.c $(shell pkg-config --cflags --libs evolution-mail-3.0)

check: test.c report.c report.h
	$(CC) $(CFLAGS) -o test-report test.c report.c $(shell pkg-config --cflags --libs glib-2.0)
	./test-report
	glib-compile-schemas --strict --dry-run .

install: $(MODULE) rspamd.eplug.in $(SCHEMA)
	test -n "$(MODULEDIR)"
	glib-compile-schemas --strict --dry-run .
	install -Dm644 $(SCHEMA) "$(DESTDIR)$(SCHEMADIR)/$(SCHEMA)"
	if test -z "$(DESTDIR)"; then glib-compile-schemas "$(SCHEMADIR)"; fi
	install -d "$(DESTDIR)$(PLUGINDIR)"
	sed 's|@MODULE@|$(MODULEDIR)/$(MODULE)|g' rspamd.eplug.in > "$(DESTDIR)$(PLUGINDIR)/one.thehideous.rspamd.eplug"
	chmod 644 "$(DESTDIR)$(PLUGINDIR)/one.thehideous.rspamd.eplug"
	install -Dm755 $(MODULE) "$(DESTDIR)$(MODULEDIR)/$(MODULE)"

uninstall:
	test -n "$(MODULEDIR)"
	rm -f "$(DESTDIR)$(MODULEDIR)/$(MODULE)"

	rm -f "$(DESTDIR)$(PLUGINDIR)/one.thehideous.rspamd.eplug" "$(DESTDIR)$(SCHEMADIR)/$(SCHEMA)"
	if test -z "$(DESTDIR)"; then glib-compile-schemas "$(SCHEMADIR)"; fi

clean:
	rm -f $(MODULE) test-report
.PHONY: all check install uninstall clean
