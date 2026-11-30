#ifndef SIMULATION_H
#define SIMULATION_H

#include "action.h"
#include "event.h"

void run_simulation(BaseState *state, const Event *events,
                    const ActionType *actions, int n);

#endif
