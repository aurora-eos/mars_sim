#include "event.h"

#include <stddef.h>

static void apply_one_change(BaseState *s, ResourceId res, int delta) {
    if (s == NULL) {
        return;
    }

    switch (res) {
        case RES_POWER:
            s->power += delta;
            break;
        case RES_OXYGEN:
            s->oxygen += delta;
            break;
        case RES_WATER:
            s->water += delta;
            break;
        case RES_TEMPERATURE:
            s->temperature += delta;
            break;
        case RES_HULL:
            s->hull += delta;
            break;
        case RES_UNKNOWN:
        default:
            break;
    }
}

void event_apply(BaseState *s, const Event *ev) {
    if (s == NULL || ev == NULL) {
        return;
    }

    // 1. 逐项累加事件中的资源变化量（1 到 3 组）
    for (int i = 0; i < ev->change_count && i < MAX_CHANGES; i++) {
        apply_one_change(s, ev->changes[i].res, ev->changes[i].delta);
    }

    // 2. 仅三类故障事件会激活对应故障；其余事件只改资源
    switch (ev->type) {
        case EVT_SOLAR_FAULT:
            s->fault[FAULT_SOLAR] = 1;
            break;
        case EVT_OXYGEN_LEAK:
            s->fault[FAULT_OXYGEN] = 1;
            break;
        case EVT_COMMUNICATION_LOSS:
            s->fault[FAULT_COMMUNICATION] = 1;
            break;
        case EVT_DUST_STORM:
        case EVT_WATER_CONTAMINATION:
        case EVT_METEOR_STRIKE:
        default:
            break;
    }
}
