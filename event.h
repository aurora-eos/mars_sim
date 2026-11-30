#ifndef EVENT_H
#define EVENT_H

#include "common.h"
#include "state.h"

// 六种事件类型
typedef enum {
    EVT_SOLAR_FAULT,
    EVT_OXYGEN_LEAK,
    EVT_COMMUNICATION_LOSS,
    EVT_DUST_STORM,
    EVT_WATER_CONTAMINATION,
    EVT_METEOR_STRIKE
} EventType;

// 一组资源变化：改哪个资源、改多少
typedef struct {
    ResourceId res;
    int delta;
} ResourceChange;

// 一个时间片里的事件：事件类型 + 1~3 组资源变化
typedef struct {
    EventType type;
    int change_count;
    ResourceChange changes[MAX_CHANGES];
} Event;

typedef struct {
    int count;
    Event items[MAX_EVENTS];
} EventList;

// 应用本时间片事件到基地状态（累加资源变化 + 激活对应故障）
void event_apply(BaseState *state, const Event *event);

#endif
