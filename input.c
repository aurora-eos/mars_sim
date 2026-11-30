#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "state.h"
#include "event.h"
#include "action.h"
#include "input.h"
// 忽略空白行，并把字段之间的空白统一为一个空格。
static int read_record(FILE *input, char *line, int size) {
    while (fgets(line, size, input)) {
        char *write = line;
        int space = 0;
        for (const char *read = line; *read; ++read) {
            if (isspace((unsigned char)*read)) {
                space = write != line;
            } else {
                if (space) {
                    *write++ = ' ';
                }
                *write++ = *read;
                space = 0;
            }
        }
        *write = '\0';
        if (write != line) {
            return 1;
        }
    }
    return 0;
}

static int parse_int(const char *text, int *value) {
    char *end;
    errno = 0;
    long number = strtol(text, &end, 10);
    if (end == text || *end != '\0' || errno == ERANGE ||
        number < INT_MIN || number > INT_MAX) {
        return 0;
    }
    *value = (int)number;
    return 1;
}

static int parse_count(const char *line, int *value) {
    char number[1000];
    char extra;
    return sscanf(line, "%999s %c", number, &extra) == 1 &&
           parse_int(number, value);
}

static Errcode check_end(FILE *input, char *err_msg) {
    char line[1000];
    if (read_record(input, line, sizeof line)) {
        sprintf(err_msg, "文件行数超出声明数量");
        fclose(input);
        return ERR_PARSE;
    }
    int read_error = ferror(input);
    fclose(input);
    if (read_error) {
        sprintf(err_msg, "读取文件失败");
        return ERR_IO;
    }
    return ERR_OK;
}

//base.txt解析
Errcode base_parse(const char *path,BaseState *out,char *err_msg){
    FILE *fp_base=fopen(path,"r");
    if(!fp_base){
        sprintf(err_msg,"无法打开文件 %.900s",path);
        return ERR_IO;
    }
    int power=0,oxygen=0,water=0,tem=0,hull=0,robot=0;
    char line[1000];
    unsigned seen=0;
    while(read_record(fp_base, line, sizeof line)){
        char name[20], number[1000], extra;
        int num;
        if(sscanf(line,"%19s %999s %c",name,number,&extra)!=2 || !parse_int(number, &num)){
            sprintf(err_msg,"格式错误 %.900s",line);
            fclose(fp_base);
            return ERR_PARSE;
        }
        unsigned field;
        if(strcmp(name,"POWER")==0){
            if(num<0||num>1000){
                sprintf(err_msg,"数值范围错误 POWER %d",num);
                fclose(fp_base);
                return ERR_RANGE;
            }
            else{
                power=num;
                field = 1u << 0;
            }
        }
        else if(strcmp(name,"OXYGEN")==0){
            if(num<0||num>1000){
                sprintf(err_msg,"数值范围错误 OXYGEN %d",num);
                fclose(fp_base);
                return ERR_RANGE;
            }
            else{
                oxygen=num;
                field = 1u << 1;
            }
        }
        else if(strcmp(name,"WATER")==0){
            if(num<0||num>1000){
                sprintf(err_msg,"数值范围错误 WATER %d",num);
                fclose(fp_base);
                return ERR_RANGE;
            }
            else{
                water=num;
                field = 1u << 2;
            }
        }
        else if(strcmp(name,"TEMPERATURE")==0){
            if(num<-100||num>100){
                sprintf(err_msg,"数值范围错误 TEMPERATURE %d",num);
                fclose(fp_base);
                return ERR_RANGE;
            }
            else{
                tem=num;
                field = 1u << 3;
            }
        }
        else if(strcmp(name,"HULL")==0){
            if(num<0||num>100){
                sprintf(err_msg,"数值范围错误 HULL %d",num);
                fclose(fp_base);
                return ERR_RANGE;
            }
            else{
                hull=num;
                field = 1u << 4;
            }
        }
        else if(strcmp(name,"ROBOT")==0){
            if(num<0||num>10){
                sprintf(err_msg,"数值范围错误 ROBOT %d",num);
                fclose(fp_base);
                return ERR_RANGE;
            }
            else{
                robot=num;
                field = 1u << 5;
            }
        }
        else{
            sprintf(err_msg,"未知字段：%s",name);
            fclose(fp_base);
            return ERR_PARSE;
        }
        if (seen & field) {
            sprintf(err_msg, "重复字段：%s", name);
            fclose(fp_base);
            return ERR_PARSE;
        }
        seen |= field;
    }
    int read_error = ferror(fp_base);
    fclose(fp_base);
    if (read_error) {
        sprintf(err_msg, "读取文件失败");
        return ERR_IO;
    }
    if(seen != 0x3f){
        sprintf(err_msg,"缺失或重复字段,共需6个");
        return ERR_PARSE;
    }
    state_init(out,power,oxygen,water,tem,hull,robot);
    return ERR_OK;
}
//events.txt解析
static int parse_event_type(const char *name) {
    if (strcmp(name, "SOLAR_FAULT") == 0){
        return EVT_SOLAR_FAULT;
    }
    if (strcmp(name, "OXYGEN_LEAK") == 0){
        return EVT_OXYGEN_LEAK;
    }
    if (strcmp(name, "COMMUNICATION_LOSS") == 0){
        return EVT_COMMUNICATION_LOSS;
    }
    if (strcmp(name, "DUST_STORM") == 0){
        return EVT_DUST_STORM;
    }
    if (strcmp(name, "WATER_CONTAMINATION") == 0){
        return EVT_WATER_CONTAMINATION;
    }
    if (strcmp(name, "METEOR_STRIKE") == 0){
        return EVT_METEOR_STRIKE;
    }
    return -1; // 未知事件
}
Errcode events_parse(const char *path,EventList *out,char *err_msg){
    FILE *fp_events=fopen(path,"r");
    if(!fp_events){
        sprintf(err_msg,"无法打开文件 %.900s",path);
        return ERR_IO;
    }
    char line[1000];
    if(!read_record(fp_events, line, sizeof line)){
        sprintf(err_msg,"文件为空");
        fclose(fp_events);
        return ERR_PARSE;
    }
    int n;
    if(!parse_count(line,&n)){
        sprintf(err_msg,"第一行不是合法数字");
        fclose(fp_events);
        return ERR_PARSE;
    }
    if(n<1||n>MAX_EVENTS){
        sprintf(err_msg,"事件数量越界");
        fclose(fp_events);
        return ERR_RANGE;
    }
    out->count=n;
    for(int i=0;i<out->count;i++){
        if(!read_record(fp_events, line, sizeof line)){
            sprintf(err_msg,"文件行数不足");
            fclose(fp_events);
            return ERR_PARSE;
        }
        char ev_name[100], r1[100], r2[100], r3[100];
        char n1[1000], n2[1000], n3[1000], extra;
        int v1, v2, v3;
        int matched = sscanf(line, "%99s %99s %999s %99s %999s %99s %999s %c",
                             ev_name, r1, n1, r2, n2, r3, n3, &extra);
        if ((matched != 3 && matched != 5 && matched != 7) ||
            !parse_int(n1, &v1) ||
            (matched >= 5 && !parse_int(n2, &v2)) ||
            (matched == 7 && !parse_int(n3, &v3))) {
            sprintf(err_msg,"事件行格式错误: %.900s",line);
            fclose(fp_events);
            return ERR_PARSE;
        }
        int et=parse_event_type(ev_name);
        if(et==-1){
            sprintf(err_msg,"未知事件名 %s",ev_name);
            fclose(fp_events);
            return ERR_PARSE;
        }
        out->items[i].type=et;
        out->items[i].change_count=0;
        if (matched>=3){
            if(strcmp(r1,"POWER") == 0){
                out->items[i].changes[0].res=RES_POWER;
            }
            else if(strcmp(r1,"OXYGEN") == 0){
                out->items[i].changes[0].res=RES_OXYGEN;
            }
            else if(strcmp(r1,"WATER") == 0){
                out->items[i].changes[0].res=RES_WATER;
            }
            else if(strcmp(r1,"TEMPERATURE") == 0){
                out->items[i].changes[0].res=RES_TEMPERATURE;
            }
            else if(strcmp(r1,"HULL") == 0){
                out->items[i].changes[0].res=RES_HULL;
            }
            else{
                sprintf(err_msg, "未知资源名 %s", r1);
                fclose(fp_events);
                return ERR_PARSE;
            }
            out->items[i].changes[0].delta=v1;
            out->items[i].change_count=1;
        }
        if (matched>=5){
            if(strcmp(r2,"POWER") == 0){
                out->items[i].changes[1].res=RES_POWER;
            }
            else if(strcmp(r2,"OXYGEN") == 0){
                out->items[i].changes[1].res=RES_OXYGEN;
            }
            else if(strcmp(r2,"WATER") == 0){
                out->items[i].changes[1].res=RES_WATER;
            }
            else if(strcmp(r2,"TEMPERATURE") == 0){
                out->items[i].changes[1].res=RES_TEMPERATURE;
            }
            else if(strcmp(r2,"HULL") == 0){
                out->items[i].changes[1].res=RES_HULL;
            }
            else{
                sprintf(err_msg, "未知资源名 %s", r2);
                fclose(fp_events);
                return ERR_PARSE;
            }
            out->items[i].changes[1].delta=v2;
            out->items[i].change_count=2;
        }
        if (matched==7){
            if(strcmp(r3,"POWER") == 0){
                out->items[i].changes[2].res=RES_POWER;
            }
            else if(strcmp(r3,"OXYGEN") == 0){
                out->items[i].changes[2].res=RES_OXYGEN;
            }
            else if(strcmp(r3,"WATER") == 0){
                out->items[i].changes[2].res=RES_WATER;
            }
            else if(strcmp(r3,"TEMPERATURE") == 0){
                out->items[i].changes[2].res=RES_TEMPERATURE;
            }
            else if(strcmp(r3,"HULL") == 0){
                out->items[i].changes[2].res=RES_HULL;
            }
            else{
                sprintf(err_msg, "未知资源名 %s", r3);
                fclose(fp_events);
                return ERR_PARSE;
            }
            out->items[i].changes[2].delta=v3;
            out->items[i].change_count=3;
        }
    }
    return check_end(fp_events, err_msg);
}
//actions.txt解析
Errcode actions_parse(const char *path,int expected_n,ActionList *out,char *err_msg){
    FILE *fp_actions=fopen(path,"r");
    if(!fp_actions){
        sprintf(err_msg,"无法打开文件 %.900s",path);
        return ERR_IO;
    }
    char line[1000];
    if(!read_record(fp_actions, line, sizeof line)){
        sprintf(err_msg,"文件为空");
        fclose(fp_actions);
        return ERR_PARSE;
    }
    int m;
    if(!parse_count(line,&m)){
        sprintf(err_msg,"第一行不是合法数字");
        fclose(fp_actions);
        return ERR_PARSE;
    }
    if(m!=expected_n){
        sprintf(err_msg,"事件与行动数量不匹配");
        fclose(fp_actions);
        return ERR_COUNT;
    }
    out->count=m;
    for(int i=0;i<out->count;i++){
        if(!read_record(fp_actions, line, sizeof line)){
            sprintf(err_msg,"文件行数不足");
            fclose(fp_actions);
            return ERR_PARSE;
        }
        if(strcmp(line,"WAIT")==0){
            out->items[i]=ACT_WAIT;
        }
        else if(strcmp(line,"ACTIVATE ROBOT")==0){
            out->items[i]=ACT_ACTIVATE_ROBOT;
        }
        else if(strcmp(line,"REPAIR SOLAR")==0){
            out->items[i]=ACT_REPAIR_SOLAR;
        }
        else if(strcmp(line,"REPAIR OXYGEN")==0){
            out->items[i]=ACT_REPAIR_OXYGEN;
        }
        else if(strcmp(line,"RESTART COMMUNICATION")==0){
            out->items[i]=ACT_RESTART_COMMUNICATION;
        }
        else if(strcmp(line,"SHUTDOWN LAB")==0){
            out->items[i]=ACT_SHUTDOWN_LAB;
        }
        else{
            sprintf(err_msg,"未知行动：%.900s",line);
            fclose(fp_actions);
            return ERR_PARSE;
        }
    }
    return check_end(fp_actions, err_msg);
}
