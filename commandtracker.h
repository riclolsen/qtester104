#ifndef COMMANDTRACKER_H
#define COMMANDTRACKER_H

// Pairs IEC 60870-5-104 command responses with the commands that caused them.
//
// One transaction is tracked per command type and object (common address +
// information object address): commands to different objects may be
// outstanding at the same time, a second command of the same type to an
// object still waiting for its answer is refused. Station commands (counter
// interrogation, clock sync, reset process, test) use object address 0, so
// the type keeps them apart. Pure logic, no Qt event loop or UI: times are
// passed in (ms from any monotonic clock) so tests can drive it directly.

#include "iec104_class.h"

#include <QHash>
#include <QList>

class CommandTracker {
public:
  struct Command {
    iec_obj cmd{};
    bool fromI104M = false; // requested by OSHMI, which waits for an answer
    qint64 sentAtMs = 0;
  };

  // what the caller has to do with a response
  enum class Outcome {
    NotMatched,     // no pending command for it: display only
    Ignored,        // belongs to a pending command but changes nothing
    Execute,        // positive select confirmation: send the execute
    SelectMismatch, // select confirmed with another value: not executed
    Refused,        // slave doesn't know the type, cause, CA or address
    Forward,        // answer to report (positive or negative)
  };

  explicit CommandTracker(qint64 timeoutMs = 30000) : timeoutMs(timeoutMs) {}

  // command types whose response comes back with the command's own type and
  // object address, so the transaction can be tracked
  static bool tracksResponse(unsigned type);

  // registers a command about to be sent; false when the object already has
  // a pending transaction (unless this continues it: execute after select)
  bool begin(const iec_obj& cmd, bool fromI104M, bool continuesTransaction, qint64 nowMs);

  // a command response from the slave; *matched receives the command it
  // answers (for every outcome except NotMatched)
  Outcome onResponse(const iec_obj& resp, qint64 nowMs, Command* matched);

  // monitoring data: data sent with COT=REQUEST answers a pending read
  // command (C_RD_NA_1) of that object; true when it completed one
  bool onData(const iec_obj& obj, qint64 nowMs);

  // the command was not transmitted: drops its transaction; true (and
  // *cancelled filled) when one was pending
  bool cancel(const iec_obj& cmd, qint64 nowMs, Command* cancelled);

  // removes and returns the transactions left unanswered past the timeout
  QList<Command> takeExpired(qint64 nowMs);

  // removes and returns every transaction (connection lost)
  QList<Command> takeAll();

  bool isEmpty() const { return pending.isEmpty(); }

private:
  static quint64 key(unsigned type, unsigned ca, unsigned address) {
    return (quint64(type & 0xFF) << 48) | (quint64(ca & 0xFFFF) << 32) | address;
  }
  static quint64 key(const iec_obj& o) { return key(o.type, o.ca, o.address); }
  Command* find(const iec_obj& obj, qint64 nowMs);

  qint64 timeoutMs;
  QHash<quint64, Command> pending;
};

#endif // COMMANDTRACKER_H
