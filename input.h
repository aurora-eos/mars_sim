#ifndef INPUT_H
#define INPUT_H
#include "common.h"
#include "state.h"
#include "event.h"
#include "action.h"
Errcode base_parse(const char *path,BaseState *out,char *err_msg);
Errcode events_parse(const char *path,EventList *out,char *err_msg);
Errcode actions_parse(const char *path,int expected_n,ActionList *out,char *err_msg);
#endif
