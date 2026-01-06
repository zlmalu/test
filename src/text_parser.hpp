#pragma once

#include "aps_scheduler.hpp"

#include <istream>
#include <string>

namespace aps {

// 解析一个简单的纯文本 APS 输入格式（见 README）。
// 遇到格式错误会抛出 std::runtime_error。
Problem parse_problem(std::istream& in);

DispatchRule parse_rule_or_default(const std::string& s);

} // namespace aps

