
#ifndef REPORT_H
#define REPORT_H
#include<stdio.h>
#include "state.h"
Errcode report_save_result(const char *output_path,const BaseState *state);
Errcode report_save_error(const char *output_path,const char *reason);
int report_write_result(FILE *out,const BaseState *state);
int report_write_error(FILE *out,const char *reason);
#endif
