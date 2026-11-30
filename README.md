# 火星基地失控72小时

这是我和室友一起完成的程序设计课程项目。

`mars_sim`是一个用C编写的命令行仿真程序。它读取基地初始状态、事件序列和行动序列，按时间片推进仿真，并将最终结果写入指定文件。
## 构建
在Linux环境下，进入包含`Makefile`的项目根目录，运行以下命令：
```bash
make clean && make
```

`make clean`会清理上一次构建生成的文件，`make`会使用GCC编译项目并生成可执行文件 `mars_sim`。
## 运行
准备好base.txt、events.txt、和actions.txt后，在项目根目录运行以下命令：
```bash
./mars_sim --base base.txt --events events.txt --actions actions.txt --output result.txt
```

| 参数 | 用途 |
| --- | --- |
| `--base FILE` | 指定基地初始状态文件 |
| `--events FILE` | 指定事件序列文件 |
| `--actions FILE` | 指定行动序列文件 |
| `--output FILE` | 指定结果文件的写入路径 |

四个参数均为必填。示例中的文件名可以换成实际路径，程序会将结果写入 --output指定的文件。
./mars_sim表示运行当前目录里的mars_sim。比如--base base.txt就是告诉程序去读base.txt。表格里的FILE表示这里需要填一个文件路径

## 成员分工

| 成员 | 负责内容 |
| --- | --- |
| A | 命令行参数解析、三个输入文件的读取与校验、异常输入用例 |
| B | 基地状态管理、事件和行动处理、仿真主循环、正常流程用例 |
| C | 结果输出与文件保存、Makefile、README、测试组织与预期输出、项目报告和最终集成验证 |

## 测试
报告模块已使用题面样例的最终状态进行测试。生成的结果与题面给出的12行标准输出一致，得分为`35`。异常报告也已验证能将错误原因写入指定文件。
集成测试用例按编号放在 `tests/` 目录下。构建成功后，在项目根目录运行以下命令：

```bash
bash tests/run_tests.sh
```

脚本会检查十个用例的退出码和结果文件：`01_sample`（题面样例）、`02_oxygen_empty`（第一轮氧气耗尽）、`03_count_mismatch`（事件数与行动数不一致，退出码为 2）、`04_oxygen_clamp`（第二轮结算后将负氧气截为 0）、`05_repeat_shutdown`（重复关闭实验舱记一次行动失败）、`06_repair_power_threshold`（太阳能维修的最低电力要求）、`07_temperature_zero`（温度为 0 时存活）、`08_temperature_negative`（温度为 -1 时失败）、`09_duplicate_base_field`（基地文件有六行但字段重复，退出码为 3）、`10_hull_cap`（船体完整度上限及归零失败）。

脚本还会运行 41 项补充检查，覆盖初始字段范围、命令行参数、事件和行动文件格式、文件读写失败、72 轮上限、资源和得分下限，以及维修与通信的条件、合法空白和极大资源变化量。补充检查在临时目录构造输入。
