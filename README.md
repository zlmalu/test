# APS 排产系统（最小可用版本 / C++）

这是一个可编译运行的“最小 APS 排产系统”，支持：

- **订单/工序**：每个订单包含多道工序，工序必须按顺序执行（工序间前后约束）。
- **设备/资源**：每台设备容量为 1（同一时间只能加工一道工序）。
- **工作日历**：用若干个“可生产时间段”表示设备可用时间（分钟为单位）。
- **排程规则（启发式）**：
  - `EDD`：交期最早优先（默认）
  - `SPT`：当前工序加工时间最短优先
- **分配策略**：对选中的工序，在可选设备中选择“最早完工”的设备并排到该设备的最早可行时间槽。

> 这是启发式排程（dispatching + list scheduling），不是 MILP/CP-SAT 的全局最优解。

## 构建与运行

```bash
cmake -S . -B build
cmake --build build -j
./build/aps EDD < input.txt
```

## 输入格式（纯文本）

支持 `#` 行内注释；空行会被忽略。时间单位：**分钟**（从 0 开始）。

### 设备

```
M <machineCount>
MACHINE <machineId> <shiftCount> <s1_start> <s1_end> ... <sN_start> <sN_end>
...
```

- `shiftCount` 个可生产时间段，每段为 `[start, end)`（左闭右开）
- 如果某台设备 `shiftCount=0`，则该设备视为“永远可用”（内部会自动补一个很大的可用区间）

### 订单

```
J <jobCount>
JOB <jobId> DUE <dueMinutes> OPS <opCount>
OP <processMinutes> MACH <k> <machineId1> ... <machineIdK>
OP <processMinutes> MACH <k> <machineId1> ... <machineIdK>
...
```

## 示例

`input.txt`：

```text
# 2 台设备：A/B。A 可用 [0,480) 与 [540,960)，B 可用 [0,960)
M 2
MACHINE A 2 0 480 540 960
MACHINE B 1 0 960

J 2
JOB J1 DUE 600 OPS 2
OP 120 MACH 2 A B
OP 180 MACH 1 B

JOB J2 DUE 500 OPS 2
OP 200 MACH 1 A
OP 100 MACH 2 A B
```

运行：

```bash
./build/aps EDD < input.txt
```

输出（示意）：

```
SCHEDULE
JOB J1 OP 0 MACHINE B START 0 (00:00) END 120 (02:00)
JOB J1 OP 1 MACHINE B START 120 (02:00) END 300 (05:00)
JOB J2 OP 0 MACHINE A START 0 (00:00) END 200 (03:20)
JOB J2 OP 1 MACHINE A START 200 (03:20) END 300 (05:00)
KPI MAKESPAN 300 (05:00)
KPI TOTAL_TARDINESS 0 (minutes)
```

## 输出说明

- 每道工序输出：订单、工序序号、分配设备、开始/结束时间（分钟 + HH:MM）
- KPI：
  - `MAKESPAN`：完工期（所有工序最晚结束）
  - `TOTAL_TARDINESS`：总拖期 \(\sum \max(0, C_j - D_j)\)

