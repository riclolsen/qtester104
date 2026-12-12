// Protocol behaviour tests for QTester104.
//
// Drives iec104_class with an in-memory "socket" (no network) and checks how
// received frames, sent commands and timers are handled; QIec104 is checked
// for its data hand-off and connection control. Exit code = number of failures.

#include "commandtracker.h"
#include "iec104_class.h"
#include "qiec104.h"

#include <QApplication>
#include <cstdio>
#include <ctime>
#include <deque>
#include <string>
#include <vector>

namespace {

int failures = 0;

void check(bool ok, const char* what) {
  std::printf("%s %s\n", ok ? "PASS" : "FAIL", what);
  if (!ok)
    failures++;
}

using Bytes = std::vector<unsigned char>;

// iec104_class over an in-memory byte stream
struct FakeLink : iec104_class {
  std::deque<unsigned char> in;
  std::vector<Bytes> out;
  std::vector<iec_obj> responses;
  std::vector<iec_obj> data;
  int disconnects = 0;
  bool acceptData = true;

  FakeLink() {
    setSecondaryAddress(1);
    onConnectTCP();
    out.clear(); // drop the STARTDTACT sent on connect
  }
  void waitBytes(int, int) override {}
  void connectTCP() override {}
  void disconnectTCP() override { disconnects++; }
  int readTCP(char* b, int n) override {
    int k = 0;
    while (k < n && !in.empty()) {
      b[k++] = char(in.front());
      in.pop_front();
    }
    return k;
  }
  void sendTCP(char* d, int n) override { out.emplace_back(d, d + n); }
  int bytesAvailableTCP() override { return int(in.size()); }
  void commandActRespIndication(iec_obj* o) override { responses.push_back(*o); }
  void dataIndication(iec_obj* o, unsigned n) override { data.insert(data.end(), o, o + n); }
  bool canAcceptData() override { return acceptData; }

  void feed(const Bytes& f) {
    in.insert(in.end(), f.begin(), f.end());
    packetReadyTCP();
  }
  void startDT() { feed({0x68, 4, 0x0b, 0, 0, 0}); } // STARTDTCON
  void ticks(int n) {
    for (int i = 0; i < n; i++)
      onTimerSecond();
  }
};

Bytes iframe(unsigned short ns, const Bytes& asdu) {
  Bytes f{0x68, static_cast<unsigned char>(4 + asdu.size()),
          static_cast<unsigned char>(ns & 0xff), static_cast<unsigned char>(ns >> 8), 0, 0};
  f.insert(f.end(), asdu.begin(), asdu.end());
  return f;
}

Bytes sframe(unsigned short nr) {
  return {0x68, 4, 0x01, 0, static_cast<unsigned char>(nr & 0xff), static_cast<unsigned char>(nr >> 8)};
}

// C_SC_NA_1 activation confirmation for object 100, select
const Bytes scConfirm{45, 1, 7, 0, 1, 0, 100, 0, 0, 0x81};

iec_obj singleCommand(unsigned address) {
  iec_obj c{};
  c.type = iec104_class::C_SC_NA_1;
  c.address = address;
  c.scs = 1;
  return c;
}

void commandTests() {
  FakeLink p;
  iec_obj c = singleCommand(100);
  check(!p.sendCommand(&c) && p.out.empty(), "command refused before STARTDTCON");
  p.startDT();
  p.setCommandsEnabled(false);
  check(!p.sendCommand(&c) && p.out.empty(), "command refused when commands are disabled");
  p.setCommandsEnabled(true);
  check(p.sendCommand(&c) && p.out.size() == 1, "command sent when enabled and ready");

  iec_obj big = singleCommand(0x1000001); // would wrap to address 1
  p.out.clear();
  check(!p.sendCommand(&big) && p.out.empty(), "address above 24 bits refused, not truncated");
  iec_obj maxAddr = singleCommand(0xFFFFFF);
  check(p.sendCommand(&maxAddr) && p.out.size() == 1, "address 16777215 accepted");

  iec_obj bits{};
  bits.type = iec104_class::C_BO_TA_1;
  bits.address = 200;
  bits.value = 0xA5A5A5A5u;
  p.out.clear();
  check(p.sendCommand(&bits) && p.out.size() == 1 && p.out[0].size() == 6 + 6 + 3 + 4 + 7,
        "C_BO_TA_1 sent with the right length");

  FakeLink g;
  g.solicitGI();
  g.solicitInterrogation(21);
  check(g.out.empty(), "GI and group interrogation refused before STARTDTCON");
  g.startDT();
  g.solicitGI();
  check(g.out.size() == 1, "GI sent after STARTDTCON");
  g.solicitInterrogation(21, 0x0203);
  check(g.out.size() == 2 && g.out[1][6] == 100 && g.out[1][10] == 0x03 && g.out[1][11] == 0x02 &&
            g.out[1][15] == 21,
        "group interrogation sent to the given common address");
  g.solicitInterrogation(20);
  check(g.out.size() == 3 && g.out[2][10] == 1 && g.out[2][11] == 0,
        "interrogation without a common address uses the link address");
}

void receiveTests() {
  FakeLink p;
  p.startDT();
  p.feed(iframe(0, scConfirm));
  check(p.responses.size() == 1, "valid command confirmation delivered");
  p.feed(iframe(2, {45, 1, 7, 0, 1, 0})); // header only, no object
  check(p.responses.size() == 1, "truncated command frame not replayed from stale bytes");

  // C_SC_TA_1 confirmation, time 2026-08-07 06:05:01.234
  p.feed(iframe(4, {58, 1, 7, 0, 1, 0, 101, 0, 0, 0x81, 0xd2, 0x04, 5, 6, 7, 8, 26}));
  check(p.responses.size() == 2 && p.responses[1].timetag.year == 26 &&
            p.responses[1].timetag.msec == 1234 && p.responses[1].timetag.mday == 7,
        "time tag of a timed command confirmation kept");

  p.feed(iframe(6, {51, 1, 7, 0, 1, 0, 200, 0, 0, 0xa5, 0xa5, 0xa5, 0xa5}));
  check(p.responses.size() == 3 && uint32_t(p.responses[2].value) == 0xA5A5A5A5u,
        "C_BO_NA_1 confirmation parsed");

  p.feed(iframe(8, {45, 0, 7, 0, 1, 0, 100, 0, 0, 0x81})); // zero objects
  check(p.responses.size() == 3 && p.disconnects == 0, "ASDU with zero objects ignored");
  p.feed(iframe(10, {45, 2, 7, 0, 1, 0, 100, 0, 0, 0x81, 101, 0, 0, 0x81}));
  check(p.responses.size() == 3, "command ASDU with two objects ignored");

  // monitored data: unset fields are zero, step position is signed
  FakeLink d;
  d.startDT();
  d.feed(iframe(0, {1, 2, 20, 0, 1, 0, 10, 0, 0, 1, 11, 0, 0, 0}));
  check(d.data.size() == 2 && d.data[0].sp == 1 && d.data[1].sp == 0 &&
            d.data[0].timetag.year == 0 && d.data[0].timetag.msec == 0,
        "M_SP_NA_1 parsed with unset fields zeroed");
  d.data.clear();
  d.feed(iframe(2, {5, 2, 20, 0, 1, 0, 20, 0, 0, 0x7F, 0, 21, 0, 0, 0x3F, 0}));
  check(d.data.size() == 2 && d.data[0].value == -1 && d.data[1].value == 63,
        "M_ST_NA_1 step position decoded as signed (-1, 63)");
  d.data.clear();
  d.feed(iframe(4, {32, 1, 20, 0, 1, 0, 22, 0, 0, 0x40, 0, 0, 0, 0, 0, 1, 1, 26}));
  check(d.data.size() == 1 && d.data[0].value == -64, "M_ST_TB_1 step position -64");
}

void framingTests() {
  FakeLink s;
  s.startDT();
  s.feed(iframe(2, scConfirm)); // first frame starting at N(S)=1
  check(s.disconnects == 0 && s.responses.size() == 1, "first I-frame at N(S)=1 accepted");
  s.feed(iframe(2, scConfirm));
  check(s.disconnects == 1 && s.responses.size() == 1, "repeated N(S)=1 is a sequence error");

  FakeLink f;
  f.startDT();
  Bytes bad = iframe(0, scConfirm);
  bad[2] = 0x01; // S-format control field, with an ASDU
  f.feed(bad);
  check(f.responses.empty() && f.disconnects == 1, "S-format frame carrying data rejected");
  FakeLink u;
  u.startDT();
  u.feed({0x68, 4, 0x00, 0, 0, 0}); // I-format without ASDU
  check(u.disconnects == 1, "I-format frame without ASDU rejected");

  FakeLink r;
  r.startDT();
  const Bytes frame = iframe(0, scConfirm);
  r.feed(Bytes(frame.begin(), frame.begin() + 8));
  check(r.responses.empty(), "partial frame waits for the rest");
  r.feed(Bytes(frame.begin() + 8, frame.end()));
  check(r.responses.size() == 1, "partial frame resumed on the next read");

  FakeLink b;
  b.startDT();
  b.acceptData = false;
  b.feed(iframe(0, scConfirm));
  check(b.responses.empty() && !b.in.empty(), "reading pauses while the consumer is full");
  b.acceptData = true;
  b.packetReadyTCP();
  check(b.responses.size() == 1 && b.in.empty(), "reading resumes with the bytes left");
}

void acknowledgeTests() {
  {
    FakeLink a;
    a.startDT();
    iec_obj c = singleCommand(5);
    a.sendCommand(&c);
    a.ticks(14);
    check(a.disconnects == 0, "no t1 timeout before 15 s");
    a.ticks(1);
    check(a.disconnects == 1, "unacknowledged I-frame closes the link after t1");
  }
  {
    FakeLink a;
    a.startDT();
    iec_obj c = singleCommand(5);
    a.sendCommand(&c);
    a.ticks(10);
    a.feed(sframe(2)); // acknowledges it
    a.ticks(10);       // would have timed out at 15
    check(a.disconnects == 0, "acknowledged I-frame keeps the link");
  }
  {
    FakeLink a;
    a.startDT();
    iec_obj c = singleCommand(5);
    a.sendCommand(&c);
    a.sendCommand(&c);
    a.feed(sframe(2)); // first acknowledged: t1 restarts for the second
    for (int i = 0; i < 12; i++) {
      a.onTimerSecond();
      a.feed(sframe(2)); // same N(R) again: no progress
    }
    a.ticks(3);
    check(a.disconnects == 1, "repeated ack without progress doesn't stop t1");
  }
  {
    FakeLink a;
    a.startDT();
    a.feed(sframe(4)); // nothing was sent
    check(a.disconnects == 1, "N(R) acknowledging unsent frames closes the link");
  }
}

void windowTests() {
  FakeLink w;
  w.startDT();
  iec_obj c = singleCommand(5);
  for (int i = 0; i < 12; i++)
    w.sendCommand(&c);
  check(w.out.size() == 12, "k=12 unacknowledged I-frames sent");
  check(!w.sendCommand(&c) && w.out.size() == 12, "13th I-frame held back by the k window");
  w.solicitGI();
  check(w.out.size() == 12, "GI held back by the k window too");
  w.feed(sframe(2)); // first frame acknowledged
  check(w.sendCommand(&c) && w.out.size() == 13, "acknowledgement reopens the k window");
}

void testFrameTests() {
  // the GI requested 15 s after STARTDTCON is acknowledged, then the link
  // stays idle for t3 and a TESTFRACT goes out
  auto idleUntilTest = [](FakeLink& t) {
    t.startDT();
    t.ticks(15);
    t.feed(sframe(2));
    t.ticks(20);
  };
  {
    FakeLink t;
    idleUntilTest(t);
    check(t.out.size() == 2 && t.out[1][2] == 0x43, "TESTFRACT sent after t3 idle");
    for (int i = 0; i < 15; i++) {
      t.feed(sframe(2)); // traffic, but no TESTFRCON
      t.onTimerSecond();
    }
    check(t.disconnects == 1, "other traffic doesn't replace the missing TESTFRCON");
  }
  {
    FakeLink t;
    idleUntilTest(t);
    t.feed({0x68, 4, 0x83, 0, 0, 0}); // TESTFRCON
    t.ticks(15);
    check(t.disconnects == 0, "TESTFRCON stops the t1 timeout");
  }
}

// response to a command: same type and object, given cause, P/N and S/E
iec_obj reply(const iec_obj& cmd, unsigned cause, bool negative = false) {
  iec_obj r = cmd;
  r.cause = cause;
  r.pn = negative ? iec104_class::NEGATIVE : iec104_class::POSITIVE;
  return r;
}

void trackerTests() {
  using O = CommandTracker::Outcome;
  CommandTracker::Command m;
  iec_obj a = singleCommand(100);
  a.ca = 1;
  iec_obj b = singleCommand(200);
  b.ca = 1;

  {
    CommandTracker t(30000);
    check(t.begin(a, false, false, 0) && t.begin(b, false, false, 0),
          "commands to two objects outstanding together");
    check(!t.begin(a, false, false, 10), "second command to a busy object refused");
    iec_obj a2 = a;
    a2.ca = 2;
    check(t.begin(a2, false, false, 10), "same address at another CA is another object");
    check(t.onResponse(reply(b, iec104_class::ACTCONFIRM), 20, &m) == O::Forward &&
              m.cmd.address == 200,
          "confirmations in reverse order matched to their command");
    check(t.onResponse(reply(a, iec104_class::ACTCONFIRM), 30, &m) == O::Forward &&
              t.begin(a, false, false, 40),
          "confirmation frees the object");
  }
  {
    // A confirmed, B started on the same object, then A's late termination
    CommandTracker t(30000);
    t.begin(a, true, false, 0);
    t.onResponse(reply(a, iec104_class::ACTCONFIRM), 10, &m);
    check(t.begin(a, true, false, 20), "next command to the object after the confirmation");
    check(t.onResponse(reply(a, iec104_class::ACTTERM), 30, &m) == O::Ignored,
          "late activation termination ignored");
    check(t.onResponse(reply(a, iec104_class::ACTCONFIRM), 40, &m) == O::Forward &&
              m.fromI104M,
          "the next command still gets its own confirmation");
  }
  {
    CommandTracker t(30000);
    iec_obj sel = a;
    sel.se = iec104_class::SELECT;
    t.begin(sel, true, false, 0);
    check(t.onResponse(reply(sel, iec104_class::ACTCONFIRM), 10, &m) == O::Execute,
          "positive select confirmation asks for the execute");
    iec_obj exe = sel;
    exe.se = iec104_class::EXECUTE;
    check(t.begin(exe, true, true, 10), "execute continues the select transaction");
    check(t.onResponse(reply(exe, iec104_class::ACTCONFIRM), 20, &m) == O::Forward,
          "execute confirmation completes it");
    iec_obj other = sel;
    other.scs = 0;
    t.begin(sel, false, false, 30);
    check(t.onResponse(reply(other, iec104_class::ACTCONFIRM), 40, &m) == O::SelectMismatch &&
              t.isEmpty(),
          "select confirmed with another value not executed");
  }
  {
    CommandTracker t(30000);
    t.begin(a, true, false, 0);
    check(t.onResponse(reply(a, 47, true), 10, &m) == O::Refused && t.isEmpty(),
          "unknown object address (COT 47) ends the transaction");
  }
  {
    CommandTracker t(30000);
    iec_obj rd{};
    rd.type = iec104_class::C_RD_NA_1;
    rd.ca = 1;
    rd.address = 300;
    t.begin(rd, false, false, 0);
    iec_obj value{};
    value.type = iec104_class::M_SP_NA_1;
    value.ca = 1;
    value.address = 300;
    value.cause = iec104_class::SPONTANEOUS;
    check(!t.onData(value, 10) && !t.isEmpty(), "spontaneous data doesn't answer a read");
    value.cause = iec104_class::REQUEST;
    check(t.onData(value, 20) && t.isEmpty(), "requested data completes the read");
  }
  {
    CommandTracker t(30000);
    t.begin(a, true, false, 0);
    t.begin(b, false, false, 20000);
    check(t.takeExpired(30000).isEmpty(), "nothing expires within the timeout");
    const auto expired = t.takeExpired(30001);
    check(expired.size() == 1 && expired[0].cmd.address == 100 && expired[0].fromI104M,
          "each command times out on its own");
    check(t.onResponse(reply(a, iec104_class::ACTCONFIRM), 30002, &m) == O::NotMatched,
          "a reply after the timeout is not matched");
    t.begin(a, true, false, 30010);
    check(t.takeAll().size() == 2 && t.isEmpty(), "connection loss takes every command");
  }
  {
    CommandTracker t(30000);
    iec_obj ci{};
    ci.type = iec104_class::C_CI_NA_1;
    ci.ca = 1;
    iec_obj cs = ci;
    cs.type = iec104_class::C_CS_NA_1;
    check(CommandTracker::tracksResponse(iec104_class::C_RP_NA_1) &&
              CommandTracker::tracksResponse(iec104_class::C_TS_TA_1),
          "station commands are tracked");
    check(t.begin(ci, false, false, 0) && t.begin(cs, false, false, 0),
          "station commands of different types outstanding together");
    check(!t.begin(ci, false, false, 10), "second counter interrogation refused while pending");
    check(t.onResponse(reply(cs, iec104_class::ACTCONFIRM), 20, &m) == O::Forward &&
              m.cmd.type == iec104_class::C_CS_NA_1,
          "clock sync confirmation matched");
  }
  {
    CommandTracker t(30000);
    t.begin(a, true, false, 0);
    iec_obj other = a;
    other.type = iec104_class::C_DC_NA_1;
    check(!t.cancel(other, 10, &m), "cancel needs the same type");
    check(t.cancel(a, 10, &m) && m.fromI104M && t.isEmpty(), "command not sent is cancelled");
  }
}

// true when a log message containing text was pushed (drains the log)
bool logged(FakeLink& l, const char* text) {
  bool found = false;
  while (l.mLog.haveMsg())
    if (l.mLog.pullMsg().find(text) != std::string::npos)
      found = true;
  return found;
}

void legacyTypeTests() {
  FakeLink p;
  p.startDT();
  // M_SP_TA_1 (2): SIQ on, CP24Time2a 12.345 s at minute 0, invalid
  p.feed(iframe(0, {2, 1, 3, 0, 1, 0, 10, 0, 0, 0x01, 0x39, 0x30, 0x80}));
  check(p.data.size() == 1 && p.data[0].type == 2 && p.data[0].address == 10 &&
            p.data[0].sp == 1 && p.data[0].timetag.msec == 12345 &&
            p.data[0].timetag.min == 0 && p.data[0].timetag.iv == 1,
        "M_SP_TA_1 decoded with its own type and time tag");
  std::time_t now = std::time(nullptr);
  std::tm local{};
#ifdef _WIN32
  localtime_s(&local, &now);
#else
  localtime_r(&now, &local);
#endif
  check(p.data[0].timetag.year == unsigned(local.tm_year % 100),
        "CP24Time2a completed with the local date");

  // M_ME_TB_1 (12), sequence of two scaled values from address 20
  p.feed(iframe(2, {12, 0x82, 3, 0, 1, 0, 20, 0, 0,
                    0xE8, 0x03, 0x00, 0x00, 0x00, 0x05,
                    0x18, 0xFC, 0x40, 0x00, 0x00, 0x05}));
  check(p.data.size() == 3 && p.data[1].address == 20 && p.data[1].value == 1000 &&
            p.data[2].address == 21 && p.data[2].value == -1000 && p.data[2].nt == 1 &&
            p.data[2].timetag.min == 5 && p.data[2].type == 12,
        "M_ME_TB_1 sequence decoded");

  // M_EP_TA_1 (17): SEP, CP16 elapsed time 300 ms, CP24 time
  p.feed(iframe(4, {17, 1, 3, 0, 1, 0, 30, 0, 0, 0x02, 0x2C, 0x01, 0x00, 0x00, 0x07}));
  check(p.data.size() == 4 && p.data[3].type == 17 && p.data[3].elapsed_time.milliseconds == 300 &&
            p.data[3].timetag.min == 7,
        "M_EP_TA_1 decoded");

  p.feed(iframe(6, {2, 2, 3, 0, 1, 0, 10, 0, 0, 0x01, 0x39, 0x30, 0x80})); // 2 declared, 1 sent
  check(p.data.size() == 4 && p.disconnects == 0, "short CP24 ASDU ignored");
}

void stationCommandTests() {
  FakeLink p;
  p.startDT();
  p.mLog.activateLog();

  p.feed(iframe(0, {70, 1, 4, 0, 1, 0, 0, 0, 0, 0x82}));
  check(logged(p, "COI 2 (REMOTE RESET), AFTER A CHANGE OF LOCAL PARAMETERS"),
        "end of initialization cause decoded");

  p.feed(iframe(2, {105, 1, 7, 0, 1, 0, 0, 0, 0, 1}));
  check(p.responses.size() == 1 && p.responses[0].type == 105 && p.responses[0].value == 1 &&
            p.responses[0].cause == 7 && p.responses[0].address == 0,
        "reset process confirmation delivered");

  p.feed(iframe(4, {101, 1, 7, 0, 1, 0, 0, 0, 0, 0x45})); // FRZ 1, RQT 5
  check(p.responses.size() == 2 && p.responses[1].type == 101 && p.responses[1].value == 5 &&
            p.responses[1].frz == 1,
        "counter interrogation confirmation delivered");

  p.feed(iframe(6, {103, 1, 7, 0, 1, 0, 0, 0, 0, 0xd2, 0x04, 5, 6, 7, 8, 26}));
  check(p.responses.size() == 3 && p.responses[2].type == 103 &&
            p.responses[2].timetag.msec == 1234 && p.responses[2].timetag.year == 26,
        "clock sync confirmation delivered");

  p.feed(iframe(8, {107, 1, 7, 0, 1, 0, 0, 0, 0, 0x34, 0x12, 0xd2, 0x04, 5, 6, 7, 8, 26}));
  check(p.responses.size() == 4 && p.responses[3].type == 107 && p.responses[3].value == 0x1234,
        "test command confirmation delivered with its TSC");

  p.feed(iframe(10, {104, 1, 7, 0, 1, 0, 0, 0, 0, 0xAA, 0x55}));
  check(p.responses.size() == 5 && p.responses[4].type == 104 && p.responses[4].value == 0x55AA,
        "IEC-101 test command confirmation delivered");

  p.feed(iframe(12, {106, 1, 7, 0, 1, 0, 0, 0, 0, 0x10, 0x27}));
  check(p.responses.size() == 6 && p.responses[5].type == 106 && p.responses[5].value == 10000,
        "delay acquisition confirmation delivered");

  // test command activation from the slave: confirmation mirrors TSC and time
  p.out.clear();
  p.feed(iframe(14, {107, 1, 6, 0, 1, 0, 0, 0, 0, 0x78, 0x56, 0xd2, 0x04, 5, 6, 7, 8, 26}));
  check(p.responses.size() == 6 && !p.out.empty() && p.out[0].size() == 24 &&
            p.out[0][8] == 7 && p.out[0][15] == 0x78 && p.out[0][16] == 0x56 &&
            p.out[0][17] == 0xd2 && p.out[0][23] == 26,
        "test command activation confirmed with its own TSC and time");

  FakeLink s;
  s.startDT();
  iec_obj ts{};
  ts.type = iec104_class::C_TS_NA_1;
  check(s.sendCommand(&ts) && s.out.size() == 1 && s.out[0].size() == 17 &&
            s.out[0][6] == 104 && s.out[0][15] == 0xAA && s.out[0][16] == 0x55,
        "C_TS_NA_1 sent with the 0x55AA pattern");
  iec_obj cd{};
  cd.type = iec104_class::C_CD_NA_1;
  check(s.sendCommand(&cd) && s.out.size() == 2 && s.out[1].size() == 17 && s.out[1][6] == 106,
        "C_CD_NA_1 sent");
}

void logTests() {
  TLogMsg log;
  log.activateLog();
  log.setMaxMsg(3);
  for (int i = 0; i < 10; i++)
    log.pushMsg("x");
  for (int i = 0; i < 3; i++)
    log.pullMsg();
  log.pushMsg("after");
  const std::string notice = log.pullMsg();
  check(notice.find("7 MESSAGES DROPPED") != std::string::npos && log.pullMsg() == "after",
        "log overflow is reported");
}

// QIec104 with access to its protected data hand-off
struct TestWorker : QIec104 {
  using QIec104::canAcceptData;
  using QIec104::dataIndicationBatch;
};

void workerTests() {
  TestWorker w;
  int notifications = 0;
  QObject::connect(&w, &QIec104::signal_dataAvailable, [&] { notifications++; });

  QVector<iec_obj> batch(10);
  w.dataIndicationBatch(batch);
  QVector<iec_obj> batch2(5);
  w.dataIndicationBatch(batch2);
  check(notifications == 1, "one notification until the data is taken");
  const auto taken = w.takePendingData();
  check(taken.size() == 2 && taken[0].size() == 10 && taken[1].size() == 5,
        "batches taken in order");

  QVector<iec_obj> flood(QIec104::kMaxPendingObjects);
  w.dataIndicationBatch(flood);
  check(!w.canAcceptData(), "reading pauses at the backlog limit");
  w.takePendingData();
  check(w.canAcceptData(), "reading allowed again once taken");

  // a connection attempt in progress is cancelled when connecting is disabled
  char ip[] = "10.255.255.1"; // not routable: stays in ConnectingState
  w.setSecondaryIP(ip);
  w.enable_connect();
  w.tcps->connectToHost(QString::fromLatin1(ip), 2404);
  w.disable_connect();
  check(w.tcps->state() == QAbstractSocket::UnconnectedState,
        "disable_connect cancels a connection in progress");
}

} // namespace

int main(int argc, char** argv) {
  QApplication app(argc, argv);
  commandTests();
  receiveTests();
  framingTests();
  acknowledgeTests();
  windowTests();
  testFrameTests();
  trackerTests();
  legacyTypeTests();
  stationCommandTests();
  logTests();
  workerTests();
  std::printf("%d failure(s)\n", failures);
  return failures;
}
