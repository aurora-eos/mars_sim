#ifndef STATE_H
#define STATE_H

#include <stdint.h>

#include "common.h"

typedef struct {
    // 基地初始状态（由 base.txt 传入）
    int64_t power;
    int64_t oxygen;
    int64_t water;
    int64_t temperature;
    int64_t hull;
    int robot;

    // 仿真运行状态
    int active_robot;          // 0=未激活，1=已激活
    int lab_on;                // 1=实验舱运行，0=实验舱关闭
    int fault[FAULT_COUNT];    // 当前故障集合，0=无故障，1=有故障

    // 计数变量
    int repaired;              // 成功维修次数
    int failed_action;         // 行动失败次数（与仿真失败标记无关）

    // 时间与失败标记
    int time;                  // 当前时间片计数
    int failed;                // 0=未失败，1=已失败
} BaseState;

// 初始化基地状态
void state_init(BaseState *state, int power, int oxygen, int water,
                int temperature, int hull, int robot);

// 时间片结算（lab_on=1 时氧气-2、水-1；lab_on=0 时氧气-1、水不变）
void state_settle(BaseState *state);

// 数值截断（power/oxygen/water >= 0，hull 限制在 0~100，temperature 不截断）
void state_cut(BaseState *state);

// 检查失败条件（oxygen==0 或 hull==0 或 temperature<0 时将 failed 设为 1）
void state_checkfail(BaseState *state);

#endif
