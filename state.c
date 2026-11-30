#include "state.h"

#include <stddef.h>

void state_init(BaseState *s, int power, int oxygen, int water,
                int temperature, int hull, int robot) {
    if (s == NULL) {
        return;
    }

    s->power = power;
    s->oxygen = oxygen;
    s->water = water;
    s->temperature = temperature;
    s->hull = hull;
    s->robot = robot;

    s->active_robot = 0;
    s->lab_on = 1;
    for (int i = 0; i < FAULT_COUNT; i++) {
        s->fault[i] = 0;
    }
    s->repaired = 0;
    s->failed_action = 0;
    s->time = 0;
    s->failed = 0;
}

void state_settle(BaseState *s) {
    if (s == NULL) {
        return;
    }

    if (s->lab_on == 1) {
        s->oxygen -= 2;
        s->water -= 1;
    } else {
        s->oxygen -= 1;
    }
}

void state_cut(BaseState *s) {
    if (s == NULL) {
        return;
    }

    if (s->power < 0) {
        s->power = 0;
    }
    if (s->oxygen < 0) {
        s->oxygen = 0;
    }
    if (s->water < 0) {
        s->water = 0;
    }

    if (s->hull < 0) {
        s->hull = 0;
    } else if (s->hull > 100) {
        s->hull = 100;
    }
}

void state_checkfail(BaseState *s) {
    if (s == NULL) {
        return;
    }

    if (s->oxygen == 0 || s->hull == 0 || s->temperature < 0) {
        s->failed = 1;
    }
}
