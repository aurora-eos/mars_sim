#include "simulation.h"

void run_simulation(BaseState *state, const Event *events,
                    const ActionType *actions, int n) {
    if (!state || !events || !actions || n < 0) {
        return;
    }

    for (int i = 0; i < n; i++) {
        // 1. 本时间片事件：累加资源变化 + 激活对应故障
        event_apply(state, &events[i]);

        // 2. 本时间片行动：检查条件并执行；失败仅 failed_action + 1
        action_execute(state, actions[i]);

        // 3. 时间片结算：按 lab_on 扣除 oxygen 和 water
        state_settle(state);

        // 4. 数值截断：power/oxygen/water >= 0，hull 0~100，temperature 不截断
        state_cut(state);

        // 5 & 6. 时间 +1 并检查失败条件；若失败则停止后续时间片
        state->time += 1;
        state_checkfail(state);
        if (state->failed) {
            break;
        }
    }
}
