# QTester104

QTester104 is a desktop tester for **IEC 60870-5-104**, the telecontrol
protocol used for data acquisition and control of electrical substations.

It connects to an RTU (or any IEC 104 server) as the controlling station,
shows the values, quality and time tags it receives, and can send commands back
to the device. The program is part of the OSHMI (Open Substation HMI) project
and normally runs as its protocol module, but it also works as a standalone
protocol tester.

![The RTU tab connected to a live RTU: received frames in the message log and the point table filled by a general interrogation](screenshot.png)

## Features

- One connection per RTU, each in its own tab, from a single configuration file.
- General interrogation (GI), on demand and periodically.
- Point table with address, common address, value, ASDU type, cause of
  transmission, quality flags, number of updates and time tag.
- Sending commands: single, double and regulating step commands, set-points,
  counter interrogation, read, clock synchronization, reset process, test and
  parameter types, with or without the CP56Time2a time tag.
- Select-before-operate (SBO): the execute step is sent automatically when the
  select is positively confirmed with the same value.
- Object addresses in decimal or in the 8-8-8 (three octet) format.
- TLS connections with client certificates and optional server verification.
- Message log with copy to clipboard, and a light/dark application theme.
- Optional OSHMI redundancy bridge over UDP (primary/secondary mode).

## Getting the program

Prebuilt release archives are published on the GitHub Releases page:

- `QTester104-linux-x86_64.tar.gz` — extract and run `QTester104/AppRun`.
  Edit `QTester104/usr/bin/qtester104.ini` to configure it.
- `QTester104-windows-x64.zip` — extract, run `vc_redist.x64.exe`, then
  `QTester104.exe` (see `README-FIRST.txt` in the archive). Edit the adjacent
  `qtester104.ini` to configure it.

Both archives are self-contained: Qt libraries and plugins are bundled. If no
prebuilt package fits your platform, build from source as described below. See
[.github/packaging/README.md](.github/packaging/README.md) for how the release
packages are produced.

## Building from source

Requirements:

- **Qt 6.12 LTS** (6.12.0 or a later 6.12.x) with the Widgets and Network
  modules. `IEC104.pro` stops with an error on older Qt versions.
- A **C++17** compiler and **qmake** (installed with Qt).
- Linux additionally needs the usual OpenGL/X11 development packages for the
  Qt desktop build.

Out-of-source builds are recommended:

```sh
mkdir build && cd build
qmake ../IEC104.pro CONFIG+=release
make -j"$(nproc)"
```

On Windows (Developer Command Prompt for Visual Studio 2022, a Qt 6.12 MSVC
x64 kit on `PATH`):

```bat
mkdir build
cd build
qmake ..\IEC104.pro CONFIG+=release CONFIG-=debug CONFIG-=debug_and_release
nmake
```

The executable is `build/QTester104` (`build\QTester104.exe` on Windows).

## Configuring

The application is configured with an INI file, looked up in this order:

1. the path given as the **first command-line argument**,
2. `qtester104.ini` in the **application directory**,
3. `../conf/qtester104.ini` relative to the current working directory.

Every `[RTUn]` section creates a tab, sorted numerically and titled
`RTUn - IP_ADDRESS`; when there is no such section, a single `RTU1` tab is
created. Only the first tab takes part in the OSHMI redundancy bridge.
`qtester104.ini` in the repository is a sample configuration.

### Global settings

| Section  | Key               | Default | Meaning                                                            |
| -------- | ----------------- | ------- | ------------------------------------------------------------------ |
| `IEC104` | `PRIMARY_ADDRESS` | 1       | Link address (OA) the tester uses as the controlling station.       |
| `I104M`  | `FORCE_PRIMARY`   | 0       | `1` forces this instance to be primary in redundant OSHMI operation. |

### Per-RTU settings (`[RTU1]`, `[RTU2]`, …)

| Key                | Default | Meaning                                                                    |
| ------------------ | ------- | -------------------------------------------------------------------------- |
| `IP_ADDRESS`        | —       | IP address or host name of the RTU. When set, the tab connects on startup. |
| `IP_ADDRESS_BACKUP` | —       | Optional IP address or host name of a backup RTU.                         |
| `TCP_PORT`          | 2404    | TCP port of the RTU.                                                     |
| `SECONDARY_ADDRESS` | 1       | Link address (CA) of the RTU.                                            |
| `ALLOW_COMMANDS`    | 0       | `1` allows commands to be sent to this RTU; `0` blocks all of them.       |
| `GI_PERIOD`         | 330     | Seconds between automatic general interrogations; `0` disables them.     |
| `USE_TLS`           | 0       | `1` connects over TLS; `0` uses plain TCP.                              |
| `CA_CERT_PATH`      | —       | Root CA certificate (PEM) used to verify the server.                     |
| `LOCAL_CERT_PATH`   | —       | Client certificate (PEM).                                                |
| `PRIVATE_KEY_PATH`  | —       | Client private key, unencrypted, PEM or DER (RSA, EC or DSA).            |
| `VERIFY_PEER`       | 0       | `1` verifies the server certificate against `CA_CERT_PATH`.              |
| `TLS_PEER_NAME`     | —       | Name the server certificate must carry when `VERIFY_PEER=1`; defaults to the connected IP or host. |

If `IP_ADDRESS` is empty, that tab starts disconnected.

### TLS

TLS is configured per RTU. With `USE_TLS=1` the tester connects with
`QSslSocket` and presents `LOCAL_CERT_PATH`/`PRIVATE_KEY_PATH` to the server.
Set `VERIFY_PEER=1` to validate the server certificate against
`CA_CERT_PATH` and, if the certificate is not issued for the address used to
connect, set `TLS_PEER_NAME` to the name it carries. The TLS checkbox next to
the Connect button is shown only when `USE_TLS` is enabled, and can be toggled
at runtime.

## Using the tester

**Connecting.** The RTU address, port and link addresses are loaded from the
configuration file; when `IP_ADDRESS` is set the tab connects at startup.
Press **Connect** to connect manually. The connection state and, in redundant
mode, the current Primary/Secondary role are shown in the tab.

**General interrogation.** Press **GI** to send a general interrogation
(`C_IC_NA_1`, group 20) and wait for the data. With `GI_PERIOD` set, general
interrogations are repeated automatically.

**Point table.** The table gets one row per (common address, object address),
with the columns:

| Column    | Content                                                     |
| --------- | ----------------------------------------------------------- |
| `Address` | Information object address, decimal or `low-mid-high` octets. |
| `CA`      | Common address of the ASDU.                                  |
| `Value`   | Last acquired value, or command state for command echoes.    |
| `Type`    | ASDU type identification.                                   |
| `Cause`   | Cause of transmission.                                      |
| `Flags`   | Quality flags, see below.                                   |
| `Count`   | Number of updates received for the point.                    |
| `TimeTag` | Local arrival time, or the ASDU time tag when one is sent.   |

Quality flags:

- `on` / `off` — single point state, or double point state off/on;
- `tra` / `ind` — double point transition / indeterminate state;
- `bl` — blocked;
- `sb` — substituted;
- `nt` — not topical;
- `iv` — invalid;
- `ov` — overflow (measured values);
- `t` — transient (step position);
- `lpc`, `pop`, `se` — parameter change, parameter operation and
  select/execute bits for command echoes.

Uncheck **Point Mapping** to stop updating the table (the log keeps running).
**Copy Map** copies the whole table, tab-separated, to the clipboard.

**Sending commands.**

1. Choose the command type in **Command Type**.
2. Enter the ASDU address (common address) in **ASDU Addr.**
3. Enter the object address in **Command Address** as a decimal number, or
   check **8-8-8 IOA Format** and enter the low, mid and high octets
   separately.
4. Enter the command value in **Command Value** — the state for single, double
   and step commands, the set-point for set-point commands and the QOI/QRP/group
   for interrogation and reset commands.
5. Choose the qualifier in **Command Duration / KPA** (`QU` for commands,
   `KPA` and `FRZ` for the other types where applicable).
6. Check **SBO** to use select-before-operate. The tester then sends the select
   and, after a positive confirmation carrying the same value, sends the
   execute automatically. A negative or mismatching confirmation does not
   execute.

Commands are only sent when `ALLOW_COMMANDS=1`. Addresses must be valid (0 to
16777215, or 0 to 255 per octet in 8-8-8 format); invalid addresses are
reported in the log and not sent. Commands to different objects may be
outstanding at the same time; a new command to an object that still has a
command awaiting its response is refused (ANOTHER COMMAND TO THIS OBJECT IS IN
PROGRESS). A command is answered by its activation confirmation, by the
slave refusing it as unknown (causes 44 to 47), or, for a read command, by the
requested data (cause 5); an activation termination arriving later doesn't
end the next command to that object. A command that gets no response within
30 seconds is reported as timed out. At most 12 I-frames (the IEC-104 default
`k`) are sent without acknowledgement; while that window is full, commands and
interrogations are refused and logged (K WINDOW FULL).

**Log and theme.** The message log shows the protocol frames and errors.
**Copy Log** copies it to the clipboard, and **AutoScroll** keeps the newest
messages visible. **Change application theme** switches between the light and
dark themes for every tab.

## ASDU types

Type identifications handled by the tester, numbered as in `iec104_class.h`;
the payload layouts are in `iec104_types.h`. Monitoring types are decoded
into the point table, command types can be sent from **Command Type** and
their echoes update the table, and the system types drive interrogation and
time synchronization.

**Monitoring (RTU to tester)** — all decoded:

| Type | Identification | Content                                                       |
| ---: | -------------- | ------------------------------------------------------------- |
|    1 | `M_SP_NA_1`    | Single point.                                                 |
|    3 | `M_DP_NA_1`    | Double point.                                                 |
|    5 | `M_ST_NA_1`    | Step position.                                                |
|    7 | `M_BO_NA_1`    | 32-bit bitstring.                                             |
|    9 | `M_ME_NA_1`    | Normalized measured value.                                    |
|   11 | `M_ME_NB_1`    | Scaled measured value.                                        |
|   13 | `M_ME_NC_1`    | Short floating point measured value.                          |
|   15 | `M_IT_NA_1`    | Integrated totals.                                            |
|   20 | `M_PS_NA_1`    | Packed single point with status change detection.             |
|   21 | `M_ME_ND_1`    | Normalized measured value without quality descriptor.         |
|   30 | `M_SP_TB_1`    | Single point with CP56Time2a time tag.                        |
|   31 | `M_DP_TB_1`    | Double point with CP56Time2a time tag.                        |
|   32 | `M_ST_TB_1`    | Step position with CP56Time2a time tag.                       |
|   33 | `M_BO_TB_1`    | 32-bit bitstring with CP56Time2a time tag.                    |
|   34 | `M_ME_TD_1`    | Normalized measured value with CP56Time2a time tag.           |
|   35 | `M_ME_TE_1`    | Scaled measured value with CP56Time2a time tag.               |
|   36 | `M_ME_TF_1`    | Short floating point measured value with CP56Time2a time tag. |
|   37 | `M_IT_TB_1`    | Integrated totals with CP56Time2a time tag.                  |
|   38 | `M_EP_TD_1`    | Event of protection equipment with CP56Time2a time tag.       |
|   39 | `M_EP_TE_1`    | Start events of protection equipment with CP56Time2a time tag. |
|   40 | `M_EP_TF_1`    | Output circuit information of protection equipment with CP56Time2a time tag. |

**IEC 60870-5-101 monitoring types with CP24Time2a time tag** — not allowed in
IEC-104, decoded to test devices that send them anyway. CP24Time2a carries only
the minute and milliseconds: the hour and date are taken from the local clock
(a minute later than the current one is placed in the previous hour), and the
log notes it. The point table shows the type received; OSHMI gets the CP56Time2a
equivalent in brackets.

| Type | Identification | Content                                                   |
| ---: | -------------- | --------------------------------------------------------- |
|    2 | `M_SP_TA_1`    | Single point with CP24Time2a time tag (`M_SP_TB_1`).      |
|    4 | `M_DP_TA_1`    | Double point with CP24Time2a time tag (`M_DP_TB_1`).      |
|    6 | `M_ST_TA_1`    | Step position with CP24Time2a time tag (`M_ST_TB_1`).     |
|    8 | `M_BO_TA_1`    | 32-bit bitstring with CP24Time2a time tag (`M_BO_TB_1`).  |
|   10 | `M_ME_TA_1`    | Normalized value with CP24Time2a time tag (`M_ME_TD_1`).  |
|   12 | `M_ME_TB_1`    | Scaled value with CP24Time2a time tag (`M_ME_TE_1`).      |
|   14 | `M_ME_TC_1`    | Floating point value with CP24Time2a time tag (`M_ME_TF_1`). |
|   16 | `M_IT_TA_1`    | Integrated totals with CP24Time2a time tag (`M_IT_TB_1`). |
|   17 | `M_EP_TA_1`    | Event of protection equipment (`M_EP_TD_1`).              |
|   18 | `M_EP_TB_1`    | Start events of protection equipment (`M_EP_TE_1`).       |
|   19 | `M_EP_TC_1`    | Output circuit information of protection equipment (`M_EP_TF_1`). |

**Commands (tester to RTU)** — selectable in **Command Type**:

| Type | Identification | Content                                                     |
| ---: | -------------- | ----------------------------------------------------------- |
|   45 | `C_SC_NA_1`    | Single command.                                             |
|   46 | `C_DC_NA_1`    | Double command.                                             |
|   47 | `C_RC_NA_1`    | Regulating step command.                                    |
|   48 | `C_SE_NA_1`    | Set-point, normalized value.                                |
|   49 | `C_SE_NB_1`    | Set-point, scaled value.                                    |
|   50 | `C_SE_NC_1`    | Set-point, short floating point value.                      |
|   58 | `C_SC_TA_1`    | Single command with CP56Time2a time tag.                     |
|   59 | `C_DC_TA_1`    | Double command with CP56Time2a time tag.                     |
|   60 | `C_RC_TA_1`    | Regulating step command with CP56Time2a time tag.            |
|   61 | `C_SE_TA_1`    | Set-point, normalized value, with CP56Time2a time tag.       |
|   62 | `C_SE_TB_1`    | Set-point, scaled value, with CP56Time2a time tag.           |
|   63 | `C_SE_TC_1`    | Set-point, short floating point value, with CP56Time2a tag.  |
|   51 | `C_BO_NA_1`    | 32-bit bitstring command; value in decimal or `0x` hex.      |
|   64 | `C_BO_TA_1`    | 32-bit bitstring command with CP56Time2a time tag.           |
|  100 | `C_IC_NA_1`    | Interrogation command; the value is the QOI (20 station, 21–36 groups). |
|  101 | `C_CI_NA_1`    | Counter interrogation command.                              |
|  102 | `C_RD_NA_1`    | Read command.                                               |
|  103 | `C_CS_NA_1`    | Clock synchronization command.                              |
|  104 | `C_TS_NA_1`    | Test command, pattern 0x55AA (IEC-101 only, see below).     |
|  105 | `C_RP_NA_1`    | Reset process command; the value is the QRP (1 general reset, 2 event buffer). |
|  106 | `C_CD_NA_1`    | Delay acquisition command (IEC-101 only, see below).        |
|  107 | `C_TS_TA_1`    | Test command with CP56Time2a time tag.                       |
|  110 | `P_ME_NA_1`    | Parameter of measured value, normalized value.               |
|  111 | `P_ME_NB_1`    | Parameter of measured value, scaled value.                   |
|  112 | `P_ME_NC_1`    | Parameter of measured value, short floating point value.     |
|  113 | `P_AC_NA_1`    | Parameter activation.                                      |

**System**

| Type | Identification | Content                                                        |
| ---: | -------------- | -------------------------------------------------------------- |
|   70 | `M_EI_NA_1`    | End of initialization, logged with its cause (local power on, local manual reset, remote reset) and whether local parameters changed. |
|  100 | `C_IC_NA_1`    | General interrogation, QOI 20: sent by **GI**, repeated when `GI_PERIOD` is set. Also in **Command Type** for any QOI. |

The confirmations of the station commands (counter interrogation, clock
synchronization, reset process and the test commands) are decoded, logged and
tracked like the other commands: a command without an answer in 30 seconds is
reported as timed out. A test command activation from the RTU is confirmed
with its own test sequence counter and time tag.

Types 104 `C_TS_NA_1` and 106 `C_CD_NA_1` belong to IEC 60870-5-101 and are
not part of IEC-104: they are offered to check how an RTU rejects them (cause
44, unknown type) or handles them. The file transfer types 120–127 `F_*` are
recognized by name in the log, but their payloads are not decoded.

## OSHMI integration

The first tab (the lowest `RTUn`) can act as the protocol module of OSHMI
(Open Substation HMI): it forwards received points to the HMI and accepts
commands from it:

- received points are sent over UDP to port **8099**;
- commands are accepted on UDP port **8098**.

By default the command socket listens on localhost only. To run a redundant
pair, set `[REDUNDANCY] OTHER_HMI_IP` in `../conf/hmi.ini`; the tester then
also accepts commands from the other machine and uses its keep-alive messages
to decide whether it is the primary or the secondary instance (only the primary
connects to the RTU). `[I104M] FORCE_PRIMARY=1` forces the primary role. To
start hidden when run by the HMI, set `[RUN] HIDE=1` in the same file.

The I104M messages use two UDP port constants defined in `mainwindow.h` and are
logged in the message log.

## Tests

Protocol behaviour tests for the base classes live in
`tests/protocol_tests/`. They drive `iec104_class` over an in-memory byte
stream instead of a real connection and check `QIec104`'s data hand-off and
connect control; the connection check uses an unroutable address, so no live
RTU is needed.

```sh
mkdir build-tests && cd build-tests
qmake ../tests/protocol_tests/protocol_tests.pro CONFIG+=release
make -j"$(nproc)"
./protocol_tests
```

Each check prints `PASS` or `FAIL`; the exit code is the number of failures.
On a headless Linux machine, run it with `QT_QPA_PLATFORM=offscreen`.

## Repository layout

| Path                            | Content                                                  |
| ------------------------------- | -------------------------------------------------------- |
| `IEC104.pro`                    | qmake project of the application.                        |
| `main.cpp`                      | Entry point and metatype registration.                   |
| `appwindow.*`                   | Tab container; one tab per `[RTUn]` section.              |
| `mainwindow.*`                  | RTU tab: UI logic, configuration, commands.              |
| `mainwindow.ui`                 | Qt Designer form.                                        |
| `commandtracker.*`              | Pairs command responses with pending commands.            |
| `iec104_class.*`                | Protocol engine; pure C++, no platform or GUI dependencies. |
| `qiec104.*`                     | Qt transport: TCP/TLS socket and worker thread.           |
| `iec104_types.h`                | Protocol structures and ASDU types.                       |
| `logmsg.*`                      | Log message buffers.                                     |
| `qtester104.ini`                | Sample configuration.                                    |
| `tests/protocol_tests/`         | Protocol behaviour tests.                                |
| `.github/packaging/`            | Release packaging, start-up smoke tests.                 |
| `.github/workflows/release.yml` | Release build workflow.                                  |

The protocol engine (`iec104_class`, `iec104_types.h`) needs only Qt Core, for
containers and metatypes; it has no GUI, socket or TLS code. The transport
lives in `qiec104`, so the engine can be reused in another Qt application
behind a different transport.

## License

Copyright © 2010-present Ricardo L. Olsen.

QTester104 is free software, distributed under the GNU General Public License
v3.0 (see [`LICENSE`](LICENSE)); the source file headers carry the GPL v2 or
later notice.

The software is provided "as is", without warranty of any kind, express or
implied, including but not limited to the warranties of merchantability,
fitness for a particular purpose and noninfringement. In no event shall the
authors or copyright holders be liable for any claim, damages or other
liability, whether in an action of contract, tort or otherwise, arising from,
out of or in connection with the software or the use or other dealings in the
software.

## Contributing

Bug reports, patches and comments are welcome — please open an issue or a pull
request. See [CONTRIBUTING.md](CONTRIBUTING.md) for what a report should
include, how to run the tests and the code conventions.
