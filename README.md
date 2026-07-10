# phosh-weather-status-icon

A [Phosh](https://phosh.mobi/) top-bar status-icon plugin that shows current
weather conditions and temperature, using GeoClue for location and
[libgweather](https://gitlab.gnome.org/GNOME/libgweather) for conditions --
the same stack GNOME Weather itself uses, rather than talking to a weather
API directly.

It falls back to whatever location is already saved in GNOME Weather for an
instant reading, while GeoClue resolves a live GPS/WiFi fix in the
background and supersedes it once available. The icon and temperature sit
to the left of the Location/Battery indicators in the top bar.

## Requirements

- Phosh >= 0.55 with the `status-icon` plugin type (`libphosh-0.45`).
- `arm64` or `amd64`.

## Installing a release

Grab the `.deb` for your architecture from the
[releases page](https://git.antisocialparadise.net/jeff/phosh-weather-status-icon/releases)
and install it:

```sh
sudo apt install ./phosh-weather-status-icon_<version>_<arch>.deb
```

Then enable the plugin and restart Phosh:

```sh
gsettings set mobi.phosh.shell.plugins status-icons "['weather-status-icon']"
systemctl restart phosh   # or reboot
```

If you already have other status-icon plugins enabled, add
`'weather-status-icon'` to the existing list instead of replacing it.

## Building from source

### Build dependencies

```sh
sudo apt install meson ninja-build pkg-config \
    libgtk-3-dev libglib2.0-dev \
    libphosh-0.45-dev libgweather-4-dev libgeoclue-2-dev
```

### Plain meson build (for iterating locally)

```sh
meson setup builddir --prefix=/usr
meson compile -C builddir
sudo meson install -C builddir
```

`--prefix=/usr` matters: Phosh's plugin loader only scans one hardcoded
directory (`<prefix>/<libdir>/phosh/plugins`), baked in at Phosh's own build
time -- normally `/usr/lib/<triplet>/phosh/plugins`. Installing to any other
prefix means Phosh will never find the plugin.

### Building a .deb package

```sh
sudo apt install build-essential debhelper devscripts
dpkg-buildpackage -us -uc -b
```

The resulting `.deb` is written one directory up (`../`).

## Enabling the plugin

```sh
gsettings set mobi.phosh.shell.plugins status-icons "['weather-status-icon']"
systemctl restart phosh
```

## Uninstalling

```sh
sudo apt remove phosh-weather-status-icon
```

(and remove `'weather-status-icon'` from the `status-icons` gsettings list.)

## License

GPL-3.0-or-later
