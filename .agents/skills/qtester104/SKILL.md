---
name: qtester104
description: Configure and operate the QTester104 IEC 60870-5-104 tester - write the INI file, connect to an RTU, run a general interrogation, read the point table, and send commands with select-before-operate.
---

# Operating QTester104

Use this skill to set up and drive QTester104 against an IEC 60870-5-104
RTU or server. For building from source, the repository layout and the
OSHMI integration, read `README.md`; this file only covers configuration
and day-to-day operation.

## 1. Get a working copy

Use a prebuilt archive from the GitHub Releases page when one fits the
platform:

- Linux: extract `QTester104-linux-x86_64.tar.gz`, then run
  `QTester104/AppRun`.
- Windows: extract the whole `QTester104-windows-x64.zip`, run the included
  `vc_redist.x64.exe`, then `QTester104.exe`.

Both archives bundle the Qt libraries and plugins, so do not copy the
executable away from its folder. Build from source only when no package
fits the platform; see `README.md` for the qmake commands.

## 2. Write the configuration file

The application reads one INI file, looked up in this order:

1. the path passed as the first command-line argument,
2. `qtester104.ini` in the application directory,
3. `../conf/qtester104.ini` relative to the current working directory.

To pin a session to one file, always pass the path explicitly. A sample
file ships in the repository as `qtester104.ini`.

Minimum file for one RTU:

```ini
[IEC104]
PRIMARY_ADDRESS=1

[RTU1]
SECONDARY_ADDRESS=1
IP_ADDRESS=192.168.1.10
TCP_PORT=2404
ALLOW_COMMANDS=0
```

Add one `[RTU2]`, `[RTU3]`, ... section per extra RTU; each section gets
its own tab, ordered by the number in the name.

Key points:

- `IP_ADDRESS` empty means the tab starts disconnected; set it to connect
  at startup.
- `ALLOW_COMMANDS` defaults to `0`. Commands are silently refused unless
  the target RTU's section sets it to `1`.
- `GI_PERIOD` defaults to 330 seconds and `0` disables the periodic
  general interrogation.
- `PRIMARY_ADDRESS` is the tester's own link address (OA);
  `SECONDARY_ADDRESS` is the RTU's common address (CA).
- `FORCE_PRIMARY=1` under `[I104M]` is only for redundant OSHMI
  operation.

### TLS

TLS is per RTU. Set `USE_TLS=1`, plus `LOCAL_CERT_PATH` and
`PRIVATE_KEY_PATH` (unencrypted key, PEM or DER). For server
verification also set `VERIFY_PEER=1`, `CA_CERT_PATH`, and `TLS_PEER_NAME`
when the certificate is not issued for the address used to connect.
The TLS checkbox appears next to **Connect** only when `USE_TLS=1`.

## 3. Connect and take data

1. Start the application. Tabs with `IP_ADDRESS` connect by themselves.
2. Otherwise press **Connect**. The tab shows the connection state, and in
   redundant mode the current Primary/Secondary role.
3. Press **GI** to send a general interrogation (`C_IC_NA_1`, group 20).
   Wait for the activation confirmation and the data; the log reports
   `INTERROGATION ACT CON`, each frame, and `INTERROGATION ACT TERM` with
   the total object count.

The message log shows every protocol frame and every error. **Copy Log**
copies it to the clipboard and **AutoScroll** keeps the newest line
visible.

## 4. Read the point table

The table gets one row per (common address, object address):

| Column    | Meaning                                                        |
| --------- | -------------------------------------------------------------- |
| `Address` | Information object address, decimal or `low-mid-high` octets.  |
| `CA`      | Common address of the ASDU.                                    |
| `Value`   | Last value, or command state for command echoes.              |
| `Type`    | ASDU type identification.                                      |
| `Cause`   | Cause of transmission.                                         |
| `Flags`   | Quality flags.                                                 |
| `Count`   | Number of updates received for the point.                      |
| `TimeTag` | Local arrival time, or the ASDU time tag when one is sent.     |

Quality flags to expect: `on`/`off`, `tra` and `ind` (double point
transition and indeterminate), `bl`, `sb`, `nt`, `iv`, `ov`, `t`, and
`lpc`/`pop`/`se` on command echoes. Use **Copy Map** to copy the table as
tab-separated text; uncheck **Point Mapping** to freeze it while the log
keeps running.

## 5. Send a command

1. Pick the type in **Command Type**. The picker offers 45-50, 58-63,
   101, 102, 103, 105, 107 and 110-113.
2. Enter the common address in **ASDU Addr.** and the object address in
   **Command Address**, either as one decimal number or, with **8-8-8 IOA
   Format** checked, as three octets.
3. Enter the value in **Command Value**: the state for single, double and
   step commands, the set-point for set-point commands, and the
   QOI/QRP/group for the interrogation and reset types.
4. Set **Command Duration / KPA**: `QU` for commands, `KPA`/`FRZ` where
   the type uses them.
5. Check **SBO** for select-before-operate. The select is sent first; the
   execute follows only on a positive confirmation that carries the same
   value. A negative or mismatching confirmation blocks the execute.

Rules the tester enforces:

- The target section must have `ALLOW_COMMANDS=1`.
- Addresses must be valid: 0-16777215 decimal, or 0-255 per octet in
  8-8-8 format. Invalid addresses are logged and not sent.
- Commands to different objects may be outstanding at the same time; a new
  command to an object whose previous command is still unanswered is refused.
- A command with no response within 30 seconds is logged as timed out.
- At most 12 I-frames (`k`) go out unacknowledged; beyond that, commands are
  refused with K WINDOW FULL in the log.

Watch the log for the select confirmation, the execute confirmation and
then the command echo row in the point table.

## 6. Quick checks when something does not work

- Nothing connects: confirm `IP_ADDRESS` is set for that section, the RTU
  is reachable, and `TCP_PORT` matches (2404 by default).
- TLS handshake fails: check the certificate paths, and with
  `VERIFY_PEER=1` the CA file and `TLS_PEER_NAME`.
- Commands are ignored: `ALLOW_COMMANDS` is probably `0` for that RTU,
  the address is invalid, or the command is waiting on a confirmation.
- Table does not update: **Point Mapping** is unchecked.
- Use **Change application theme** to switch between the light and dark
  themes; the choice applies to every tab.
