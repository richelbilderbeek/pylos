# Build

Pylos is programmed in C++17 and [Qt 6](https://www.qt.io).

On Debian or Ubuntu:

```bash
sudo apt install build-essential qt6-base-dev
qmake6 pylos.pro
make
./pylos
```

To build and run the tests:

```bash
qmake6 pylos_test.pro
make
./pylos_test
```

To build the Debian package:

```bash
sudo apt install build-essential debhelper qt6-base-dev
dpkg-buildpackage --build=binary --no-sign
```

To work on the game in Qt Creator, open `pylos.pro`.

See the workflow `.github/workflows/build_game.yaml`
for how the browser and Windows versions are built.
