#include <stdio.h>
#include <string.h>
#include "common.h"
#include "state.h"
#include "input.h"
#include "event.h"
#include "action.h"
#include "report.h"
#include "simulation.h"
int main(int argc,char *argv[]){
    const char *base_path=NULL; //用于接收命令行中的“base.txt”
    const char *events_path=NULL;
    const char *actions_path=NULL;
    const char *output_path=NULL;

    const char *cmd_error=NULL;
    for(int i=1;i<argc;i++){
        if(strcmp("--base",argv[i])==0){
            if (base_path) {
                cmd_error="命令行错误：--base重复";
                break;
            }
            i++;
            if(i<argc && strncmp(argv[i], "--", 2) != 0){
                base_path=argv[i];
            }
            else{
                cmd_error="命令行错误：--base缺少文件名";
                break;
            }
        }
        else if(strcmp("--events",argv[i])==0){
            if (events_path) {
                cmd_error="命令行错误：--events重复";
                break;
            }
            i++;
            if(i<argc && strncmp(argv[i], "--", 2) != 0){
                events_path=argv[i];
            }
            else{
                cmd_error="命令行错误：--events缺少文件名";
                break;
            }
        }
        else if(strcmp("--actions",argv[i])==0){
            if (actions_path) {
                cmd_error="命令行错误：--actions重复";
                break;
            }
            i++;
            if(i<argc && strncmp(argv[i], "--", 2) != 0){
                actions_path=argv[i];
            }
            else{
                cmd_error="命令行错误：--actions缺少文件名";
                break;
            }
        }
        else if(strcmp("--output",argv[i])==0){
            if (output_path) {
                cmd_error="命令行错误：--output重复";
                break;
            }
            i++;
            if(i<argc && strncmp(argv[i], "--", 2) != 0){
                output_path=argv[i];
            }
            else{
                cmd_error="命令行错误：--output缺少文件名";
                break;
            }
        }
        else{
            cmd_error="命令行错误：包含未知参数";
            break;
        }
    }
    if(cmd_error!=NULL){
        if(output_path){
            if (report_save_error(output_path, cmd_error) != ERR_OK) {
                return ERR_IO;
            }
        }
        else{
            fprintf(stderr,"%s",cmd_error);
        }
        return 1;
    }
    if(!base_path||!events_path||!actions_path||!output_path){
        if(output_path){
            Errcode saved = report_save_error(output_path,"命令行错误：缺失必需参数");
            return saved == ERR_OK ? ERR_ARGS : saved;
        }
        else{
            fprintf(stderr,"命令行错误：缺失必需参数");
            return 1;
        }
    }
    //声明数据结构
    BaseState state;
    EventList events;
    ActionList actions;
    char err_msg[1000];
    Errcode e;
    //解析base.txt
    e=base_parse(base_path,&state,err_msg);
    if(e!=ERR_OK){
        Errcode saved = report_save_error(output_path, err_msg);
        return saved == ERR_OK ? e : saved;
    }
    //解析events.txt
    e=events_parse(events_path,&events,err_msg);
    if(e!=ERR_OK){
        Errcode saved = report_save_error(output_path, err_msg);
        return saved == ERR_OK ? e : saved;
    }
    //解析actions.txt
    e=actions_parse(actions_path,events.count,&actions,err_msg);
    if(e!=ERR_OK){
        Errcode saved = report_save_error(output_path, err_msg);
        return saved == ERR_OK ? e : saved;
    }
    run_simulation(&state, events.items, actions.items, events.count);
    return report_save_result(output_path, &state);
}
