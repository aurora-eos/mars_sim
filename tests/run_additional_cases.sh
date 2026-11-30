#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."

sample=tests/01_sample
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
args=(--base "$work/base.txt" --events "$work/events.txt" --actions "$work/actions.txt" --output "$work/result.txt")

reset_inputs() {
    cp "$sample"/{base,events,actions}.txt "$work/"
    rm -f "$work/result.txt"
}

run_case() {
    local label=$1 expected=$2 actual=0
    shift 2
    ./mars_sim "$@" 2>"$work/stderr.txt" || actual=$?
    if [[ $actual != "$expected" ]]; then
        echo "$label 失败，预期退出码 $expected，实际 $actual。" >&2
        exit 1
    fi
    echo "$label 通过"
}

check_error() {
    local label=$1 code=$2 reason=$3
    shift 3
    run_case "$label" "$code" "$@"
    printf 'RESULT ERROR\nREASON %s\n\n' "$reason" | diff -u - "$work/result.txt"
}

check_result() {
    local label=$1
    shift
    run_case "$label" 0 "${args[@]}"
    printf '%s\n' "$@" | diff -u - "$work/result.txt"
}

reset_inputs
sed -i '/^ROBOT /d' "$work/base.txt"
check_error '缺少基地字段' 3 '缺失或重复字段,共需6个' "${args[@]}"

while read -r field lower upper; do
    for value in "$((lower - 1))" "$((upper + 1))"; do
        reset_inputs
        sed -i "s/^$field .*/$field $value/" "$work/base.txt"
        check_error "$field 越界 $value" 4 "数值范围错误 $field $value" "${args[@]}"
    done
done <<'BOUNDS'
POWER 0 1000
OXYGEN 0 1000
WATER 0 1000
TEMPERATURE -100 100
HULL 0 100
ROBOT 0 10
BOUNDS

reset_inputs
sed -i 's/^POWER .*/POWER 100x/' "$work/base.txt"
check_error '基地字段不是整数' 3 '格式错误 POWER 100x' "${args[@]}"

for value in 0 73; do
    reset_inputs
    printf '%s\n' "$value" > "$work/events.txt"
    check_error "事件数越界 $value" 4 '事件数量越界' "${args[@]}"
done

while IFS='|' read -r label line reason; do
    reset_inputs
    printf '1\n%s\n' "$line" > "$work/events.txt"
    check_error "$label" 3 "$reason" "${args[@]}"
done <<'EVENTS'
未知事件|UNKNOWN POWER 1|未知事件名 UNKNOWN
未知资源|DUST_STORM UNKNOWN 1|未知资源名 UNKNOWN
缺少变化量|DUST_STORM POWER|事件行格式错误: DUST_STORM POWER
零组变化|DUST_STORM|事件行格式错误: DUST_STORM
四组变化|DUST_STORM POWER 0 WATER 0 HULL 0 OXYGEN 0|事件行格式错误: DUST_STORM POWER 0 WATER 0 HULL 0 OXYGEN 0
非整数变化量|DUST_STORM POWER 1x|事件行格式错误: DUST_STORM POWER 1x
EVENTS

for file in events actions; do
    reset_inputs
    : > "$work/$file.txt"
    check_error "空 $file 文件" 3 '文件为空' "${args[@]}"
    reset_inputs
    printf '4\n' > "$work/$file.txt"
    check_error "$file 文件行数不足" 3 '文件行数不足' "${args[@]}"
done
reset_inputs
sed -i 's/^WAIT$/WAIT EXTRA/' "$work/actions.txt"
check_error '行动带多余参数' 3 '未知行动：WAIT EXTRA' "${args[@]}"
reset_inputs
printf 'WAIT\n' >> "$work/actions.txt"
check_error '行动行数超出声明' 3 '文件行数超出声明数量' "${args[@]}"

reset_inputs
check_error '缺少必需参数' 1 '命令行错误：缺失必需参数' --output "$work/result.txt"
check_error '参数缺少文件名' 1 '命令行错误：--base缺少文件名' --output "$work/result.txt" --base
check_error '重复参数' 1 '命令行错误：--base重复' "${args[@]}" --base "$work/base.txt"
check_error '未知参数' 1 '命令行错误：包含未知参数' "${args[@]}" --unknown
run_case '无输出路径时写标准错误' 1
[[ $(cat "$work/stderr.txt") == '命令行错误：缺失必需参数' ]]

reset_inputs
check_error '输入文件不存在' 5 "无法打开文件 $work/missing.txt" --base "$work/missing.txt" "${args[@]:2}"
printf '原有结果\n' > "$work/result.txt"
run_case '无法打开输出目录' 5 "${args[@]:0:6}" --output "$work/missing/result.txt"
printf '原有结果\n' | diff -u - "$work/result.txt"
mkdir "$work/directory"
run_case '输出目标为目录' 5 "${args[@]:0:6}" --output "$work/directory"
[[ -z $(find "$work" -name '*.tmp.*' -print) ]]

reset_inputs
printf '72\n' > "$work/events.txt"
printf '72\n' > "$work/actions.txt"
for ((round=1; round<=72; round++)); do
    printf 'DUST_STORM OXYGEN 2\n' >> "$work/events.txt"
    printf 'WAIT\n' >> "$work/actions.txt"
done
check_result '最大轮数 72' 'RESULT SURVIVED' 'TIME 72' 'POWER 100' 'OXYGEN 80' 'WATER 0' \
    'TEMPERATURE 22' 'HULL 100' 'ROBOT 1' 'ACTIVE_ROBOT 0' 'REPAIRED 0' 'FAILED_ACTION 0' 'SCORE 100'

reset_inputs
sed -i -e 's/^POWER .*/POWER 0/' -e 's/^OXYGEN .*/OXYGEN 3/' -e 's/^WATER .*/WATER 0/' \
    -e 's/^HULL .*/HULL 1/' -e 's/^ROBOT .*/ROBOT 0/' "$work/base.txt"
printf '1\nWATER_CONTAMINATION POWER -1 WATER -1 HULL -2\n' > "$work/events.txt"
printf '1\nACTIVATE ROBOT\n' > "$work/actions.txt"
check_result '资源下限、无机器人及得分下限' 'RESULT FAILED' 'TIME 1' 'POWER 0' 'OXYGEN 1' 'WATER 0' \
    'TEMPERATURE 22' 'HULL 0' 'ROBOT 0' 'ACTIVE_ROBOT 0' 'REPAIRED 0' 'FAILED_ACTION 1' 'SCORE 0'

reset_inputs
sed -i 's/^POWER .*/POWER 14/' "$work/base.txt"
cat > "$work/events.txt" <<'EVENTS'
9
OXYGEN_LEAK OXYGEN -1
DUST_STORM POWER 0
DUST_STORM POWER 0
DUST_STORM POWER 0
DUST_STORM POWER 0
COMMUNICATION_LOSS POWER 0
DUST_STORM POWER 1
DUST_STORM POWER 5
DUST_STORM POWER 0
EVENTS
cat > "$work/actions.txt" <<'ACTIONS'
9
REPAIR OXYGEN
ACTIVATE ROBOT
ACTIVATE ROBOT
REPAIR OXYGEN
REPAIR OXYGEN
RESTART COMMUNICATION
RESTART COMMUNICATION
RESTART COMMUNICATION
WAIT
ACTIONS
check_result '维修条件、故障清除及通信电力门槛' 'RESULT SURVIVED' 'TIME 9' 'POWER 5' 'OXYGEN 61' 'WATER 51' \
    'TEMPERATURE 22' 'HULL 100' 'ROBOT 1' 'ACTIVE_ROBOT 1' 'REPAIRED 1' 'FAILED_ACTION 5' 'SCORE 15'

reset_inputs
sed -i '1i\   ' "$work/base.txt"
sed -i '1i\   ' "$work/events.txt"
sed -i -e '1i\   ' -e 's/^ACTIVATE ROBOT$/  ACTIVATE  ROBOT  /' "$work/actions.txt"
run_case '合法空白与多空格行动' 0 "${args[@]}"
diff -u "$sample/expected.txt" "$work/result.txt"

reset_inputs
printf '4\n' > "$work/events.txt"
printf '4\n' > "$work/actions.txt"
for round in 1 2 3 4; do
    printf 'DUST_STORM POWER 2147483647 OXYGEN 2147483647 WATER 2147483647\n' >> "$work/events.txt"
    printf 'WAIT\n' >> "$work/actions.txt"
done
check_result '极大变化量与得分' 'RESULT SURVIVED' 'TIME 4' 'POWER 8589934688' 'OXYGEN 8589934660' \
    'WATER 8589934644' 'TEMPERATURE 22' 'HULL 100' 'ROBOT 1' 'ACTIVE_ROBOT 0' 'REPAIRED 0' \
    'FAILED_ACTION 0' 'SCORE 2576980412'
