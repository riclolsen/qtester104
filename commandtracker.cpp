#include "commandtracker.h"

namespace {

// IEC 60870-5-101 causes 44-47: the slave refuses an ASDU addressed to a
// type, cause, common address or object address it does not know
bool isUnknownCause(unsigned cause) {
  return cause >= iec104_class::UNKNOWN_TYPE && cause <= iec104_class::UNKNOWN_IOA;
}

bool sameCommandValue(const iec_obj& a, const iec_obj& b) {
  switch (a.type) {
  case iec104_class::C_SC_NA_1:
  case iec104_class::C_SC_TA_1:
    return a.scs == b.scs;
  case iec104_class::C_DC_NA_1:
  case iec104_class::C_DC_TA_1:
    return a.dcs == b.dcs;
  case iec104_class::C_RC_NA_1:
  case iec104_class::C_RC_TA_1:
    return a.rcs == b.rcs;
  case iec104_class::C_SE_NA_1:
  case iec104_class::C_SE_TA_1:
  case iec104_class::C_SE_NB_1:
  case iec104_class::C_SE_TB_1:
    return short(a.value) == short(b.value);
  case iec104_class::C_SE_NC_1:
  case iec104_class::C_SE_TC_1:
    return float(a.value) == float(b.value);
  default:
    return false; // no select/execute for other types
  }
}

} // namespace

bool CommandTracker::tracksResponse(unsigned type) {
  switch (type) {
  case iec104_class::C_SC_NA_1: case iec104_class::C_SC_TA_1:
  case iec104_class::C_DC_NA_1: case iec104_class::C_DC_TA_1:
  case iec104_class::C_RC_NA_1: case iec104_class::C_RC_TA_1:
  case iec104_class::C_SE_NA_1: case iec104_class::C_SE_TA_1:
  case iec104_class::C_SE_NB_1: case iec104_class::C_SE_TB_1:
  case iec104_class::C_SE_NC_1: case iec104_class::C_SE_TC_1:
  case iec104_class::C_BO_NA_1: case iec104_class::C_BO_TA_1:
  case iec104_class::C_RD_NA_1:
  case iec104_class::P_ME_NA_1: case iec104_class::P_ME_NB_1:
  case iec104_class::P_ME_NC_1: case iec104_class::P_AC_NA_1:
  case iec104_class::C_CI_NA_1: case iec104_class::C_CS_NA_1:
  case iec104_class::C_RP_NA_1: case iec104_class::C_TS_TA_1:
  case iec104_class::C_TS_NA_1: case iec104_class::C_CD_NA_1:
    return true;
  default:
    return false;
  }
}

// the transaction pending on the object, if it has not timed out
CommandTracker::Command* CommandTracker::find(const iec_obj& obj, qint64 nowMs) {
  auto it = pending.find(key(obj));
  if (it == pending.end() || nowMs - it->sentAtMs > timeoutMs)
    return nullptr;
  return &it.value();
}

bool CommandTracker::begin(const iec_obj& cmd, bool fromI104M,
                           bool continuesTransaction, qint64 nowMs) {
  if (!continuesTransaction && find(cmd, nowMs) != nullptr)
    return false;
  // an expired transaction still stored here is replaced: callers report
  // expired ones (takeExpired) before starting a new command
  Command& c = pending[key(cmd)];
  c.cmd = cmd;
  c.fromI104M = fromI104M;
  c.sentAtMs = nowMs;
  return true;
}

CommandTracker::Outcome CommandTracker::onResponse(const iec_obj& resp,
                                                   qint64 nowMs,
                                                   Command* matched) {
  Command* c = find(resp, nowMs);
  if (c == nullptr)
    return Outcome::NotMatched;
  const Command sent = *c;
  if (matched != nullptr)
    *matched = sent;
  const quint64 k = key(resp);

  // refused as unknown: final whatever the select/execute state
  if (isUnknownCause(resp.cause)) {
    pending.remove(k);
    return Outcome::Refused;
  }

  // an activation termination never completes the pending transaction: the
  // confirmation already did, and a late termination of an earlier command
  // must not drop the command now waiting on the same object
  if (resp.cause == iec104_class::ACTTERM)
    return Outcome::Ignored;

  if (resp.se == iec104_class::SELECT) {
    // only the activation confirmation of the select that is pending (same
    // value, still a select) may trigger the execute, and only once
    if (resp.cause != iec104_class::ACTCONFIRM || sent.cmd.se != iec104_class::SELECT)
      return Outcome::Ignored;
    if (resp.pn == iec104_class::POSITIVE) {
      if (sameCommandValue(resp, sent.cmd))
        return Outcome::Execute; // the execute continues this transaction
      pending.remove(k);
      return Outcome::SelectMismatch;
    }
    pending.remove(k); // negative select confirmation
    return Outcome::Forward;
  }

  if (resp.cause == iec104_class::REQUEST || resp.cause == iec104_class::ACTCONFIRM) {
    // final answer for the transaction (activation termination, when the
    // slave sends one, is not needed to free the next command)
    pending.remove(k);
    return Outcome::Forward;
  }
  if (resp.cause == iec104_class::ACTIVATION)
    return Outcome::Forward; // mirrored activation: reported, still pending
  return Outcome::Ignored;
}

bool CommandTracker::onData(const iec_obj& obj, qint64 nowMs) {
  if (obj.cause != iec104_class::REQUEST)
    return false; // spontaneous, cyclic, GI...: not an answer to a read
  const quint64 k = key(iec104_class::C_RD_NA_1, obj.ca, obj.address);
  auto it = pending.find(k);
  if (it == pending.end() || nowMs - it->sentAtMs > timeoutMs)
    return false;
  pending.erase(it);
  return true;
}

bool CommandTracker::cancel(const iec_obj& cmd, qint64 nowMs, Command* cancelled) {
  const Command* c = find(cmd, nowMs);
  if (c == nullptr)
    return false;
  if (cancelled != nullptr)
    *cancelled = *c;
  pending.remove(key(cmd));
  return true;
}

QList<CommandTracker::Command> CommandTracker::takeExpired(qint64 nowMs) {
  QList<Command> expired;
  for (auto it = pending.begin(); it != pending.end();) {
    if (nowMs - it->sentAtMs > timeoutMs) {
      expired.append(it.value());
      it = pending.erase(it);
    } else {
      ++it;
    }
  }
  return expired;
}

QList<CommandTracker::Command> CommandTracker::takeAll() {
  QList<Command> all = pending.values();
  pending.clear();
  return all;
}
