# Evolution Rspamd

**v0.2.1** · [Debian amd64](evolution-rspamd_0.2.1_amd64.deb) · [Flatpak x86_64](org.gnome.Evolution.Extension.rspamd-0.2.1-x86_64.flatpak)

[Original native Debian archive](evolution-rspamd-native-deb.zip) · Includes the original source, build script, README, compiled module, test executable and Debian package.

The native sources and Debian build script here match the supplied v0.2.1 archive. The Flatpak build script, manifest and settings patch were reconstructed using the supplied bundle. A matching Flatpak rebuild has not been verified.

See how your mail server scored a message without leaving GNOME Evolution. Expand **Spam score** above the sender to see which rules raised or lowered the score.

[Installation](#installation) · [Try it](#try-it) · [Troubleshooting](#troubleshooting) · [Contributing](#contributing)

### Example from the [sample message](sample.eml)

<details open>
<summary><strong>Spam score &nbsp; 4.20 / 6.00</strong> &nbsp; X-Spamd-Result</summary>

| Points | Rule | Details |
| ---: | --- | --- |
| +4.50 | DEMO_POSITIVE | example.org |
| −0.30 | DEMO_NEGATIVE | |

</details>

The total is **4.20**, below the server’s threshold of **6.00**. Positive rule weights appear in red and negative weights in green. If the server supplies only a score, the plugin shows what’s available.

The plugin reads existing message headers locally. It never sends messages for analysis, moves mail or trains a filter. You don’t need to install Rspamd or SpamAssassin on your desktop.

## Installation

Choose the installer matching your Evolution installation. Snap is unsupported.

| System | Installation method |
| --- | --- |
| Debian 13, amd64, Evolution 3.56.2 | Use the Debian package or build from source |
| Ubuntu with native Evolution | Build from source. Ubuntu compatibility is unverified |
| Other Debian releases or architectures | Build from source. Compatibility depends on Evolution’s formatter API |

Check your version and architecture with `evolution --version` and `dpkg --print-architecture`. Choose one installation method and quit Evolution before installing.

### Debian 13 package

Download the Debian package above and run this command in its directory. The same command upgrades v0.1.x and v0.2.0.

```bash
sudo apt install ./evolution-rspamd_0.2.1_amd64.deb
```

### Flatpak extension

For Evolution 3.62.2 stable on x86_64, download the bundle and both companion files into one directory. Run these checks from that directory. Install only if both checks pass. Use the same installation scope as Evolution.

```bash
bundle=org.gnome.Evolution.Extension.rspamd-0.2.1-x86_64.flatpak
sha256sum -c "$bundle.sha256" &&
  test "$(flatpak info --show-commit org.gnome.Evolution//stable)" = "$(cat "$bundle.parent-commit")" &&
  flatpak install --bundle "$bundle"
```

A parent commit mismatch means this build targets another Evolution revision. Remove with `flatpak uninstall org.gnome.Evolution.Extension.rspamd`.

### Rebuilding packages

Both scripts use the C sources in this directory. Build in a clean working copy. For Debian install the native build dependencies below and run `bash build-deb.sh` on amd64 with Evolution 3.56.2. This replaces the .deb in the current directory. For Flatpak install patch, flatpak-builder, the matching Evolution stable Flatpak and org.gnome.Sdk//51, then run `bash build-flatpak.sh` on x86_64. The Flatpak script applies flatpak-settings.patch to a temporary copy of the native source and writes the bundle to `dist/`.

### Ubuntu and Debian source build

Download this repository using **Code → Download ZIP** and extract it. Open a terminal in the directory containing [Makefile](Makefile).

```bash
sudo apt update
sudo apt install evolution evolution-dev build-essential pkg-config libglib2.0-dev
make check
make
sudo make install
```

Continue only if each step succeeds. Keep the source directory for removal. After a major Evolution upgrade, rebuild against the matching development headers with `make clean`, `make` and `sudo make install`.

## Plug-in Manager

After restarting Evolution, open **Edit → Plugins → Rspamd Spam Score**. The checkbox controls score display. The Overview tab lists the author and project links.

Under **Configuration**, choose Follow Evolution, Light or Dark. Customize the three score indicator colors or restore the theme defaults. Positive and negative rules use the high and low colors. Custom colors apply to both themes. You can also expand details automatically or hide the author footer.

Settings save automatically. Switch messages or reopen the message to refresh it.

## Try it

Restart Evolution. The module loads automatically. Open [sample.eml](sample.eml) with Evolution or, for the Debian package, run the following command.

```bash
evolution /usr/share/doc/evolution-rspamd/sample.eml
```

Expand **Spam score** and look for the two demonstration rules shown above.

## Troubleshooting

**The sample works but some messages have no score.** Select a message and press **Ctrl+U** to inspect its source. The plugin uses the first readable score in this order.

| Score header | Details when available |
| --- | --- |
| `X-Spamd-Result` | Rspamd symbols, weights and options |
| `X-Spam-Score` | `X-Spam-Report` |
| `X-Rspamd-Score` | `X-Rspamd-Report` |
| `X-Spam-Status` | Score and optional threshold |
| `X-MailScanner-SpamCheck` | Numeric score |

Messages without a recognized score stay unchanged. Headers over 64 KiB are skipped and the panel displays up to 150 rules.

**I want detailed Rspamd rules.** Mail administrators can enable `extended_spam_headers = true;` in `local.d/milter_headers.conf`. See the [Rspamd milter headers documentation](https://docs.rspamd.com/modules/milter_headers/). Check a newly delivered message for `X-Spamd-Result`. Treat scores as untrusted unless your gateway removes forged headers.

**The sample has no score.** Quit Evolution completely, reopen it and check whether the module is loaded while the inbox is visible.

```bash
pid=$(pgrep -n -x evolution) && grep -F module-rspamd.so "/proc/$pid/maps"
```

If the command prints nothing, check that you started the native Evolution package and installed the module for that version.

## Uninstall

Quit Evolution. For the Debian package, run `sudo apt remove evolution-rspamd`. For a source build, run `sudo make uninstall` in the original source directory. Then restart Evolution.

## Contributing

Ubuntu and Debian compatibility reports are welcome. In a GitHub issue, include your distribution release, Evolution version, architecture, installation method and whether the sample works. Remove private addresses, message IDs and other sensitive data before sharing any header examples.

For parser changes, add a case to [test.c](test.c) and run `make check`.

## Credits

**Bragi Austfjörð** · TheHideousOne LTD  
[thehideous.one](https://thehideous.one/) · [GitHub @TheHideousOne](https://github.com/TheHideousOne)

Inspired by [Rspamd-spamness for Thunderbird](https://github.com/moisseev/rspamd-spamness). This independent plugin uses GNOME Evolution’s native mail formatter.
