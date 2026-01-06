#include "aps_scheduler.hpp"

#include <algorithm>
#include <iomanip>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>

namespace aps {
namespace {

bool interval_less(const Interval& a, const Interval& b) {
  return (a.start < b.start) || (a.start == b.start && a.end < b.end);
}

void normalize_intervals(std::vector<Interval>& v) {
  v.erase(std::remove_if(v.begin(), v.end(),
                         [](const Interval& x) { return x.end <= x.start; }),
          v.end());
  std::sort(v.begin(), v.end(), interval_less);
  std::vector<Interval> merged;
  for (const auto& it : v) {
    if (merged.empty() || merged.back().end < it.start) {
      merged.push_back(it);
    } else {
      merged.back().end = std::max(merged.back().end, it.end);
    }
  }
  v.swap(merged);
}

void insert_busy(Machine& m, Interval busy) {
  m.busy.push_back(busy);
  normalize_intervals(m.busy);
}

std::optional<int64_t> earliest_start_on_machine(const Machine& m, int64_t earliest_start,
                                                int64_t duration) {
  if (duration <= 0) {
    return earliest_start;
  }
  for (const auto& work : m.calendar) {
    int64_t t = std::max(earliest_start, work.start);
    if (t + duration > work.end) {
      continue;
    }

    // Find first busy interval that could overlap.
    auto it = std::lower_bound(
        m.busy.begin(), m.busy.end(), Interval{t, t},
        [](const Interval& a, const Interval& b) { return a.start < b.start; });
    if (it != m.busy.begin()) {
      --it;
    }

    while (true) {
      // Advance until busy interval might overlap with [t, t+duration).
      while (it != m.busy.end() && it->end <= t) {
        ++it;
      }
      if (it == m.busy.end() || it->start >= work.end) {
        // No more busy in this work interval.
        if (t + duration <= work.end) {
          return t;
        }
        break;
      }

      const bool overlap = !(t + duration <= it->start || t >= it->end);
      if (!overlap) {
        // Gap before next busy interval.
        if (t + duration <= std::min(work.end, it->start)) {
          return t;
        }
        // Otherwise, jump to next busy end (conservative).
        t = std::max(t, it->end);
      } else {
        // Overlap, push t to end of busy interval.
        t = it->end;
      }

      if (t + duration > work.end) {
        break;
      }
    }
  }
  return std::nullopt;
}

struct Candidate {
  int job_idx = -1;
  int op_idx = -1;
};

int choose_next_job(const Problem& p,
                    const std::vector<int>& next_op_idx,
                    const std::vector<int64_t>& job_ready_time,
                    DispatchRule rule) {
  int best = -1;
  for (int i = 0; i < static_cast<int>(p.jobs.size()); ++i) {
    if (next_op_idx[i] >= static_cast<int>(p.jobs[i].ops.size())) {
      continue;
    }
    if (best == -1) {
      best = i;
      continue;
    }
    const Job& a = p.jobs[i];
    const Job& b = p.jobs[best];

    if (rule == DispatchRule::EarliestDueDate) {
      if (a.due != b.due) {
        if (a.due < b.due) best = i;
      } else if (a.id < b.id) {
        best = i;
      }
      continue;
    }

    if (rule == DispatchRule::ShortestProcTime) {
      const int ai = next_op_idx[i];
      const int bi = next_op_idx[best];
      const int64_t ap = a.ops[ai].process_time;
      const int64_t bp = b.ops[bi].process_time;
      if (ap != bp) {
        if (ap < bp) best = i;
      } else if (job_ready_time[i] != job_ready_time[best]) {
        if (job_ready_time[i] < job_ready_time[best]) best = i;
      } else if (a.id < b.id) {
        best = i;
      }
      continue;
    }
  }
  return best;
}

int machine_index(const std::map<std::string, int>& idx, const std::string& id) {
  auto it = idx.find(id);
  if (it == idx.end()) {
    throw std::runtime_error("Unknown machine id: " + id);
  }
  return it->second;
}

} // namespace

ScheduleResult schedule(const Problem& input, DispatchRule rule) {
  Problem p = input; // local copy for mutating machine busy intervals
  for (auto& m : p.machines) {
    normalize_intervals(m.calendar);
    normalize_intervals(m.busy);
    if (m.calendar.empty()) {
      // Default: always available
      m.calendar.push_back(Interval{0, std::numeric_limits<int64_t>::max() / 4});
    }
  }

  std::map<std::string, int> midx;
  for (int i = 0; i < static_cast<int>(p.machines.size()); ++i) {
    midx[p.machines[i].id] = i;
  }

  std::vector<int> next_op_idx(p.jobs.size(), 0);
  std::vector<int64_t> job_ready_time(p.jobs.size(), 0);
  std::vector<int64_t> job_end_time(p.jobs.size(), 0);

  const int total_ops = [&]() {
    int c = 0;
    for (const auto& j : p.jobs) c += static_cast<int>(j.ops.size());
    return c;
  }();

  ScheduleResult out;
  out.operations.reserve(total_ops);

  for (int scheduled = 0; scheduled < total_ops; ++scheduled) {
    const int j = choose_next_job(p, next_op_idx, job_ready_time, rule);
    if (j == -1) {
      break;
    }

    const int op = next_op_idx[j];
    const auto& spec = p.jobs[j].ops[op];
    if (spec.eligible_machines.empty()) {
      throw std::runtime_error("Job " + p.jobs[j].id + " op " + std::to_string(op) +
                               " has no eligible machines");
    }

    int best_m = -1;
    int64_t best_start = 0;
    int64_t best_end = 0;

    const int64_t earliest = job_ready_time[j];
    for (const auto& mid : spec.eligible_machines) {
      const int mi = machine_index(midx, mid);
      auto s = earliest_start_on_machine(p.machines[mi], earliest, spec.process_time);
      if (!s) continue;
      const int64_t e = *s + spec.process_time;
      if (best_m == -1 || e < best_end || (e == best_end && mid < p.machines[best_m].id)) {
        best_m = mi;
        best_start = *s;
        best_end = e;
      }
    }

    if (best_m == -1) {
      throw std::runtime_error("No feasible slot for job " + p.jobs[j].id + " op " +
                               std::to_string(op));
    }

    insert_busy(p.machines[best_m], Interval{best_start, best_end});

    out.operations.push_back(OperationSchedule{
        .job_id = p.jobs[j].id,
        .op_index = op,
        .machine_id = p.machines[best_m].id,
        .start = best_start,
        .end = best_end,
    });

    job_end_time[j] = best_end;
    job_ready_time[j] = best_end;
    next_op_idx[j] += 1;
    out.makespan = std::max(out.makespan, best_end);
  }

  // KPIs
  int64_t tard = 0;
  for (int i = 0; i < static_cast<int>(p.jobs.size()); ++i) {
    tard += std::max<int64_t>(0, job_end_time[i] - p.jobs[i].due);
  }
  out.total_tardiness = tard;
  return out;
}

std::string format_hhmm(int64_t minutes) {
  if (minutes < 0) return "-" + format_hhmm(-minutes);
  const int64_t hh = minutes / 60;
  const int64_t mm = minutes % 60;
  std::ostringstream oss;
  oss << std::setw(2) << std::setfill('0') << hh << ":" << std::setw(2) << std::setfill('0')
      << mm;
  return oss.str();
}

} // namespace aps

