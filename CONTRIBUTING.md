# Contributing to QTester104

Bug reports, patches and comments are welcome — please open an issue or a pull
request. The project is maintained in spare time, so a report that already
answers the questions below can usually be handled in one go.

## Reporting a bug

Please include:

- the version, from `QTESTER_VERSION` in `mainwindow.h`, shown with the
  copyright notice at the top of every tab;
- how the program was obtained or built: the Linux or Windows release archive,
  or the Qt version, compiler and platform used to build it;
- what you did, what you expected and what happened instead;
- the part of the message log around the problem (use **Copy Log**), with the
  frames that came in or went out;
- the relevant sections of the configuration file.

Remove substation addresses, host names and certificate paths from what you
attach, and do not post captures or certificates from a production network.
Problems that need a live device are easiest to reproduce against a spare RTU or
a simulator; if you have neither, say so and describe the frames instead.

## Building and running the tests

Building from source is described in [README.md](README.md). The protocol tests
build separately and need no RTU:

```sh
mkdir build-tests && cd build-tests
qmake ../tests/protocol_tests/protocol_tests.pro CONFIG+=release
make -j"$(nproc)"
./protocol_tests
```

Each check prints `PASS` or `FAIL` and the exit code is the number of failures.
On a headless machine, run it with `QT_QPA_PLATFORM=offscreen`.

A change to `iec104_class` — parameter decoding, time tags, counters,
connection handling — belongs with a check in
`tests/protocol_tests/protocol_tests.cpp`, which drives the engine over an
in-memory stream. The only automated build is the release workflow, which runs
for tags and checks that both packages start; it does not run these tests, so
run them before opening a pull request.

## Changing the code

- Keep the engine free of the GUI: `iec104_class` and `iec104_types.h` use only
  Qt Core, while sockets, threads and TLS stay in `qiec104`. That separation is
  what lets the engine run behind another transport.
- Follow the style of the surrounding code: braces on the same line and lines
  wrapped near 80 columns, up to about 100 where it reads better. Indentation
  is two spaces in the newer code and four in older parts of the files; match
  the function you are editing rather than reformatting it.
- Comments are written in English and explain why a piece of code exists or why
  it is done that way.
- Configuration keys are read in `mainwindow.cpp` and `appwindow.cpp`. A new
  key belongs in the settings tables of `README.md` and in the sample
  `qtester104.ini`, with the default taken from the code.
- Keep a patch focused on one problem or feature. Mixed changes are hard to
  review and to test separately.

## Releasing

Release archives are built by the `Build release binaries` workflow when a tag
is pushed; see [.github/packaging/README.md](.github/packaging/README.md). A
pull request does not need a version bump: the maintainer sets
`QTESTER_VERSION` and the tag at release time.

## License

QTester104 is distributed under the GNU General Public License v3.0, and the
source file headers carry the GPL v2 or later notice. By submitting a
contribution you agree to license it under the same terms.
