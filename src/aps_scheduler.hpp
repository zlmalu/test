#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace aps {

struct Interval {
  int64_t start = 0; // inclusive
  int64_t end = 0;   // exclusive
};

struct Machine {
  std::string id;
  std::vector<Interval> calendar; // working intervals
  std::vector<Interval> busy;     // scheduled busy intervals
};

struct OperationSpec {
  int64_t process_time = 0;
  std::vector<std::string> eligible_machines;
};

struct Job {
  std::string id;
  int64_t due = 0;
  std::vector<OperationSpec> ops;
};

struct OperationSchedule {
  std::string job_id;
  int op_index = 0;
  std::string machine_id;
  int64_t start = 0;
  int64_t end = 0;
};

struct ScheduleResult {
  std::vector<OperationSchedule> operations;
  int64_t makespan = 0;
  int64_t total_tardiness = 0;
};

enum class DispatchRule {
  EarliestDueDate, // EDD
  ShortestProcTime // SPT on current operation
};

struct Problem {
  std::vector<Machine> machines;
  std::vector<Job> jobs;
};

ScheduleResult schedule(const Problem& problem, DispatchRule rule);

// Utility: formats minutes since 0 into HH:MM.
std::string format_hhmm(int64_t minutes);

} // namespace aps

