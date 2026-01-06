#include "text_parser.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

namespace aps {
namespace {

std::string trim(const std::string& s) {
  size_t b = 0;
  while (b < s.size() && std::isspace(static_cast<unsigned char>(s[b]))) ++b;
  size_t e = s.size();
  while (e > b && std::isspace(static_cast<unsigned char>(s[e - 1]))) --e;
  return s.substr(b, e - b);
}

std::string strip_comment(const std::string& s) {
  auto pos = s.find('#');
  if (pos == std::string::npos) return s;
  return s.substr(0, pos);
}

struct TokenStream {
  std::vector<std::string> toks;
  size_t i = 0;

  bool empty() const { return i >= toks.size(); }
  const std::string& peek() const {
    if (empty()) throw std::runtime_error("Unexpected end of tokens");
    return toks[i];
  }
  std::string next() {
    if (empty()) throw std::runtime_error("Unexpected end of tokens");
    return toks[i++];
  }
  bool eat(const std::string& s) {
    if (!empty() && toks[i] == s) {
      ++i;
      return true;
    }
    return false;
  }
  int64_t next_i64(const std::string& what) {
    const auto t = next();
    try {
      size_t idx = 0;
      const auto v = std::stoll(t, &idx);
      if (idx != t.size()) throw std::runtime_error("");
      return v;
    } catch (...) {
      throw std::runtime_error("Invalid integer for " + what + ": " + t);
    }
  }
};

TokenStream tokenize_lines(std::istream& in) {
  std::vector<std::string> toks;
  std::string line;
  while (std::getline(in, line)) {
    line = trim(strip_comment(line));
    if (line.empty()) continue;
    std::istringstream iss(line);
    std::string tok;
    while (iss >> tok) toks.push_back(tok);
  }
  return TokenStream{.toks = std::move(toks), .i = 0};
}

} // namespace

DispatchRule parse_rule_or_default(const std::string& s) {
  if (s == "EDD") return DispatchRule::EarliestDueDate;
  if (s == "SPT") return DispatchRule::ShortestProcTime;
  return DispatchRule::EarliestDueDate;
}

Problem parse_problem(std::istream& in) {
  auto ts = tokenize_lines(in);

  Problem p;
  if (ts.empty()) {
    throw std::runtime_error("Empty input");
  }

  // Header: M <count>
  if (!ts.eat("M")) throw std::runtime_error("Expected 'M <machineCount>'");
  const int64_t mcount = ts.next_i64("machineCount");
  if (mcount < 0) throw std::runtime_error("machineCount must be >= 0");

  p.machines.reserve(static_cast<size_t>(mcount));
  std::unordered_map<std::string, int> midx;
  for (int i = 0; i < mcount; ++i) {
    if (!ts.eat("MACHINE")) throw std::runtime_error("Expected 'MACHINE <id> <shiftCount> ...'");
    Machine m;
    m.id = ts.next();
    const int64_t scount = ts.next_i64("shiftCount");
    if (scount < 0) throw std::runtime_error("shiftCount must be >= 0");
    m.calendar.reserve(static_cast<size_t>(scount));
    for (int64_t s = 0; s < scount; ++s) {
      const int64_t start = ts.next_i64("shiftStart");
      const int64_t end = ts.next_i64("shiftEnd");
      m.calendar.push_back(Interval{start, end});
    }
    if (midx.count(m.id)) throw std::runtime_error("Duplicate machine id: " + m.id);
    midx[m.id] = static_cast<int>(p.machines.size());
    p.machines.push_back(std::move(m));
  }

  if (!ts.eat("J")) throw std::runtime_error("Expected 'J <jobCount>'");
  const int64_t jcount = ts.next_i64("jobCount");
  if (jcount < 0) throw std::runtime_error("jobCount must be >= 0");

  p.jobs.reserve(static_cast<size_t>(jcount));
  for (int j = 0; j < jcount; ++j) {
    if (!ts.eat("JOB")) throw std::runtime_error("Expected 'JOB <id> DUE <due> OPS <n>'");
    Job job;
    job.id = ts.next();
    if (!ts.eat("DUE")) throw std::runtime_error("Expected 'DUE'");
    job.due = ts.next_i64("due");
    if (!ts.eat("OPS")) throw std::runtime_error("Expected 'OPS'");
    const int64_t opcount = ts.next_i64("opCount");
    if (opcount < 0) throw std::runtime_error("opCount must be >= 0");

    job.ops.reserve(static_cast<size_t>(opcount));
    for (int o = 0; o < opcount; ++o) {
      if (!ts.eat("OP")) throw std::runtime_error("Expected 'OP <proc> MACH <k> <m1>..'");
      OperationSpec op;
      op.process_time = ts.next_i64("processTime");
      if (!ts.eat("MACH")) throw std::runtime_error("Expected 'MACH'");
      const int64_t k = ts.next_i64("eligibleMachineCount");
      if (k <= 0) throw std::runtime_error("eligibleMachineCount must be >= 1");
      op.eligible_machines.reserve(static_cast<size_t>(k));
      for (int64_t x = 0; x < k; ++x) {
        const auto mid = ts.next();
        if (!midx.count(mid)) throw std::runtime_error("Unknown machine id in OP: " + mid);
        op.eligible_machines.push_back(mid);
      }
      job.ops.push_back(std::move(op));
    }

    p.jobs.push_back(std::move(job));
  }

  if (!ts.empty()) {
    // Optional: RULE <EDD|SPT> in main handles rule; here we only parse problem.
    // If extra tokens exist, it's likely input error.
    throw std::runtime_error("Unexpected extra tokens near: " + ts.peek());
  }

  return p;
}

} // namespace aps

