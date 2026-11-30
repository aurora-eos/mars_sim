#include "action.h"

void action_execute(BaseState *s, ActionType act) {
    if (!s) {
        return;
    }

    switch (act) {
        case ACT_WAIT:
            // 始终合法，不直接改变基地状态
            break;

        case ACT_ACTIVATE_ROBOT:
            // ROBOT > 0 且当前没有激活机器人（ACTIVE_ROBOT == 0）时激活
            if (s->robot > 0 && s->active_robot == 0) {
                s->active_robot = 1;
            } else {
                s->failed_action += 1;
            }
            break;

        case ACT_REPAIR_SOLAR:
            // 存在 SOLAR 故障、ACTIVE_ROBOT == 1 且 POWER >= 10
            if (s->fault[FAULT_SOLAR] != 0 && s->active_robot == 1 && s->power >= 10) {
                s->power -= 10;
                s->fault[FAULT_SOLAR] = 0;
                s->repaired += 1;
            } else {
                s->failed_action += 1;
            }
            break;

        case ACT_REPAIR_OXYGEN:
            // 存在 OXYGEN 故障、ACTIVE_ROBOT == 1 且 POWER >= 10
            if (s->fault[FAULT_OXYGEN] != 0 && s->active_robot == 1 && s->power >= 10) {
                s->power -= 10;
                s->fault[FAULT_OXYGEN] = 0;
                s->repaired += 1;
            } else {
                s->failed_action += 1;
            }
            break;

        case ACT_RESTART_COMMUNICATION:
            // 存在 COMMUNICATION 故障且 POWER >= 5
            if (s->fault[FAULT_COMMUNICATION] != 0 && s->power >= 5) {
                s->power -= 5;
                s->fault[FAULT_COMMUNICATION] = 0;
            } else {
                s->failed_action += 1;
            }
            break;

        case ACT_SHUTDOWN_LAB:
            // 实验舱关闭（LAB_ON 变为 0）；重复执行时行动失败
            if (s->lab_on == 1) {
                s->lab_on = 0;
            } else {
                s->failed_action += 1;
            }
            break;
    }
}
