QTester104 - IEC 60870-5-104 protocol tester
Copyright © 2010-present Ricardo L. Olsen.

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.

ABOUT
-----
This software implements an IEC 60870-5-104 protocol tester.
IEC 60870-5-104 is a commonly used protocol for data acquisition and
control of power substations.

The tester connects to an RTU (or any IEC 104 server) as the controlling
station. It can poll substation data and issue commands to the device, and
shows the values, quality and time tags it receives.

The protocol engine (iec104_class, iec104_types.h) needs only Qt Core, for
containers and metatypes; it has no GUI, socket or TLS code. The transport
lives in qiec104, so the engine can be reused in another Qt application
behind a different transport.

The software is part of a full substation HMI project (OSHMI - Open Substation
HMI). It functions as a protocol module for the HMI, but can also be used as a
standalone protocol tester.

The sources build with Qt 6.12 LTS (6.12.0 or later 6.12.x) on any supported
platform. See README.md in the repository for building from source and for an
overview of the code.

RUNNING
-------
Prebuilt packages are published on the GitHub Releases page:

- Linux: extract QTester104-linux-x86_64.tar.gz and run QTester104/AppRun.
  Edit QTester104/usr/bin/qtester104.ini to configure it.
- Windows: extract the entire ZIP, run the included vc_redist.x64.exe to
  install the MSVC runtime, then run QTester104.exe. See README-FIRST.txt
  in the ZIP. Edit the adjacent qtester104.ini to configure it.

Both packages already include the Qt libraries and plugins.

CONFIGURATION FILE
------------------
An optional INI file (qtester104.ini) stores the connection parameters.
It is looked up in this order:

  1. the path given as the first command-line argument,
  2. qtester104.ini in the application directory,
  3. ../conf/qtester104.ini relative to the working directory.

Every [RTUn] section creates a tab of its own, sorted by n and titled
"RTUn - IP_ADDRESS". Only the first tab takes part in the OSHMI redundancy
bridge.

[I104M]
; FORCE_PRIMARY=0   ; 0 (default): normal operation mode
                    ; 1: force to be primary when in redundant mode

[IEC104]
PRIMARY_ADDRESS=1   ; link address (OA) of the primary station (computer)

[RTU1]                  ; one section per IEC104 client tab
SECONDARY_ADDRESS=2     ; link address (CA) of the RTU
IP_ADDRESS=192.168.1.1   ; IP address or host name of the RTU; when set,
                        ; the tab connects automatically on startup
; IP_ADDRESS_BACKUP=192.168.1.2  ; IP address of the backup RTU
TCP_PORT=2404           ; protocol port (default 2404)
ALLOW_COMMANDS=1        ; 1=allow sending commands, 0=do not send commands
; GI_PERIOD=330         ; seconds between automatic general interrogations
                        ; (default 330, 0=disable)

[RTU2]                  ; optional second IEC104 client in its own tab
SECONDARY_ADDRESS=3
IP_ADDRESS=192.168.1.3
ALLOW_COMMANDS=0
TCP_PORT=2404

; TLS settings, per RTU section
USE_TLS=0                                     ; 1=use TLS, 0=use plain TCP
CA_CERT_PATH=c:/temp/ca.crt                    ; root CA certificate, PEM
LOCAL_CERT_PATH=c:/temp/client.crt              ; client certificate, PEM
PRIVATE_KEY_PATH=c:/temp/client_unencrypted.key  ; client key, unencrypted,
                                                ; PEM or DER (RSA, EC or DSA)
VERIFY_PEER=0                                  ; 1=verify the server
                                               ; certificate against CA_CERT_PATH,
                                               ; 0=do not check it
TLS_PEER_NAME=                                ; name the server certificate
                                               ; must carry when VERIFY_PEER=1
                                               ; (default: the IP/host joined)

The TLS checkbox next to the Connect button appears only when USE_TLS is
enabled, and can be toggled at runtime.

USING THE TESTER
----------------
Press Connect to connect to the RTU (the tab connects by itself at startup
when IP_ADDRESS is set). The connection state, and the Primary/Secondary role
in redundant mode, are shown in the tab.

Press GI to send a General Interrogation (C_IC_NA_1, group 20). With GI_PERIOD
set, general interrogations are repeated automatically.

At the right panel is a table with one row per received point:

  Address | CA | Value | Type | Cause | Flags | Count | TimeTag

Address is the information object address, CA the common address of the ASDU,
Value the last acquired value (or the command state for command echoes), Type
the ASDU type and Cause the cause of transmission. Count is the number of
updates received for the point, and TimeTag is the local arrival time, or the
ASDU time tag when the message carries one.

The quality flags are:

  on / off / tra (double point transition) / ind (double point indefinite) /
  bl (blocked) / sb (substituted) / nt (not topical) / iv (invalid) /
  ov (overflow) / t (reg. step transition)

Uncheck Point Mapping to stop updating the table; Copy Map copies the table,
tab-separated, to the clipboard.

To send a command, choose the command type in Command Type, enter the ASDU
address (common address) in ASDU Addr., enter the object address in Command
Address as a decimal number, or check 8-8-8 IOA Format and enter the low, mid
and high octets, and enter the value in Command Value (the state for single,
double and step commands, the set-point for set-point commands, the QOI/QRP or
group for interrogation and reset commands). Command Duration / KPA sets QU,
KPA or FRZ as applicable to the chosen type.

Check SBO to use select-before-operate: the tester sends the select and, when
it is positively confirmed with the same value, sends the execute
automatically. A negative or mismatching confirmation does not execute.

Commands are sent only when ALLOW_COMMANDS=1. One command transaction is
tracked at a time, and a command left unanswered for 30 seconds is reported
as timed out. Invalid addresses are reported in the log and not sent.

Copy Log copies the message log to the clipboard and AutoScroll keeps the
newest messages visible. Change application theme switches between the light
and dark themes for every tab.

ASDU TYPES
----------
The type identifications handled by the tester, numbered as in
iec104_class.h; the payload layouts are in iec104_types.h. Monitoring types
are decoded into the point table, command types are sent from Command Type,
and the system types drive interrogation and time synchronization.

Monitoring, decoded: 1 M_SP_NA_1 (single point), 3 M_DP_NA_1 (double point),
5 M_ST_NA_1 (step position), 7 M_BO_NA_1 (32-bit bitstring), 9 M_ME_NA_1
(normalized), 11 M_ME_NB_1 (scaled), 13 M_ME_NC_1 (short floating point),
15 M_IT_NA_1 (integrated totals), 20 M_PS_NA_1 (packed single point with
status change detection), 21 M_ME_ND_1 (normalized without quality), and the
time-tagged versions 30 M_SP_TB_1, 31 M_DP_TB_1, 32 M_ST_TB_1, 33 M_BO_TB_1,
34 M_ME_TD_1, 35 M_ME_TE_1, 36 M_ME_TF_1, 37 M_IT_TB_1, 38 M_EP_TD_1,
39 M_EP_TE_1 and 40 M_EP_TF_1, all with CP56Time2a.

Commands, selectable: 45 C_SC_NA_1, 46 C_DC_NA_1, 47 C_RC_NA_1, 48 C_SE_NA_1,
49 C_SE_NB_1, 50 C_SE_NC_1, 58 C_SC_TA_1, 59 C_DC_TA_1, 60 C_RC_TA_1,
61 C_SE_TA_1, 62 C_SE_TB_1, 63 C_SE_TC_1, 101 C_CI_NA_1, 102 C_RD_NA_1,
103 C_CS_NA_1, 105 C_RP_NA_1, 107 C_TS_TA_1, 110 P_ME_NA_1, 111 P_ME_NB_1,
112 P_ME_NC_1 and 113 P_AC_NA_1.

System: 70 M_EI_NA_1 (end of initialization, logged when the RTU restarts)
and 100 C_IC_NA_1 (general interrogation, group 20, sent by GI and repeated
when GI_PERIOD is set).

Types 51 C_BO_NA_1 and 64 C_BO_TA_1 are decoded when received but are not
offered in Command Type. Types 104 C_TS_NA_1, 106 C_CD_NA_1 and 120-126 F_*
are recognized by name in the log, but their payloads are not decoded.

OSHMI INTEGRATION
-----------------
The first tab (the lowest RTUn) can act as the protocol module of the OSHMI
HMI. It sends received points to the HMI over UDP port 8099 and accepts
commands from the HMI over UDP port 8098.

By default the command socket listens on localhost only. To run a redundant
pair, set [REDUNDANCY] OTHER_HMI_IP in ../conf/hmi.ini. The tester then also
accepts commands from the other machine and uses its keep-alive messages to
decide whether it is the primary or the secondary instance; only the primary
connects to the RTU. [I104M] FORCE_PRIMARY=1 forces the primary role.

To start hidden when run by the HMI, set [RUN] HIDE=1 in ../conf/hmi.ini.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
