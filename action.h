#ifndef ACTION_H
#define ACTION_H

#include "state.h"

// 六种行动类型
typedef enum {
    ACT_WAIT,
    ACT_ACTIVATE_ROBOT,
    ACT_REPAIR_SOLAR,
    ACT_REPAIR_OXYGEN,
    ACT_RESTART_COMMUNICATION,
    ACT_SHUTDOWN_LAB
} ActionType;

typedef struct {
    int count;
    ActionType items[MAX_ACTIONS];
} ActionList;

// 检查条件并执行本时间片行动；行动失败时仅将 failed_action 加 1
void action_execute(BaseState *s, ActionType act);

#endif
