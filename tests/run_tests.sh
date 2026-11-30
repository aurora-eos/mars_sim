#!/usr/bin/env bash

# 从脚本所在的目录回到项目根目录。
cd "$(dirname "$0")/.." || exit 1

if [ ! -x ./mars_sim ]; then
    echo "找不到可执行的 mars_sim,请先运行 make。"
    exit 1
fi
temp_dir=$(mktemp -d) || exit 1
trap 'rm -f "$temp_dir/result.txt"; rmdir "$temp_dir"' EXIT

for case_dir in tests/01_sample tests/02_oxygen_empty tests/03_count_mismatch tests/04_oxygen_clamp tests/05_repeat_shutdown tests/06_repair_power_threshold tests/07_temperature_zero tests/08_temperature_negative tests/09_duplicate_base_field tests/10_hull_cap; do
    echo "正在测试 $case_dir"

    ./mars_sim \
        --base "$case_dir/base.txt" \
        --events "$case_dir/events.txt" \
        --actions "$case_dir/actions.txt" \
        --output "$temp_dir/result.txt"
    actual_exit=$?

    expected_exit=$(cat "$case_dir/expected_exit.txt") || exit 1
    if [ "$actual_exit" != "$expected_exit" ]; then
        echo "$case_dir 失败，预期退出码是 $expected_exit，实际是 $actual_exit。"
        exit 1
    fi

    if diff -u "$case_dir/expected.txt" "$temp_dir/result.txt"; then
        echo "$case_dir 通过"
    else
        echo "$case_dir 失败，结果文件与标准答案有差异。"
        exit 1
    fi

    rm -f "$temp_dir/result.txt" || exit 1
done

bash tests/run_additional_cases.sh
