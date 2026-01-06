#include "aps_scheduler.hpp"
#include "text_parser.hpp"

#include <algorithm>
#include <iostream>
#include <map>
#include <stdexcept>

namespace {

void print_usage() {
  std::cerr << "用法:\n"
            << "  aps [EDD|SPT] < input.txt\n\n"
            << "说明:\n"
            << "  - 读取纯文本格式的 APS 数据并输出排程结果\n"
            << "  - 规则: EDD(交期最早优先, 默认) / SPT(当前工序最短优先)\n";
}

} // namespace

int main(int argc, char** argv) {
  try {
    aps::DispatchRule rule = aps::DispatchRule::EarliestDueDate;
    if (argc >= 2) {
      const std::string arg = argv[1];
      if (arg == "-h" || arg == "--help") {
        print_usage();
        return 0;
      }
      rule = aps::parse_rule_or_default(arg);
    }

    aps::Problem p = aps::parse_problem(std::cin);
    aps::ScheduleResult r = aps::schedule(p, rule);

    // 按 (job_id, op_index) 排序输出，便于阅读
    std::sort(r.operations.begin(), r.operations.end(),
              [](const aps::OperationSchedule& a, const aps::OperationSchedule& b) {
                if (a.job_id != b.job_id) return a.job_id < b.job_id;
                return a.op_index < b.op_index;
              });

    std::cout << "SCHEDULE\n";
    for (const auto& op : r.operations) {
      std::cout << "JOB " << op.job_id << " OP " << op.op_index << " MACHINE " << op.machine_id
                << " START " << op.start << " (" << aps::format_hhmm(op.start) << ")"
                << " END " << op.end << " (" << aps::format_hhmm(op.end) << ")\n";
    }
    std::cout << "KPI MAKESPAN " << r.makespan << " (" << aps::format_hhmm(r.makespan) << ")\n";
    std::cout << "KPI TOTAL_TARDINESS " << r.total_tardiness << " (minutes)\n";

    return 0;
  } catch (const std::exception& e) {
    std::cerr << "错误: " << e.what() << "\n";
    print_usage();
    return 2;
  }
}

