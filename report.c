#define _POSIX_C_SOURCE 200809L
#include"report.h"
#include<inttypes.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
static int64_t calculate_score(const BaseState *state){
    int64_t score =state->time+10*state->repaired-5*state->failed_action+state->power/10+state->oxygen/10+state->water/10+state->hull/10;
    if(score<0){
        return 0;
    }
    return score;
}
int report_write_result(FILE *out,const BaseState *state){
    const char *result=state->failed?"FAILED":"SURVIVED";
    if (fprintf(out,
                "RESULT %s\n"
                "TIME %d\n"
                "POWER %" PRId64 "\n"
                "OXYGEN %" PRId64 "\n"
                "WATER %" PRId64 "\n"
                "TEMPERATURE %" PRId64 "\n"
                "HULL %" PRId64 "\n"
                "ROBOT %d\n"
                "ACTIVE_ROBOT %d\n"
                "REPAIRED %d\n"
                "FAILED_ACTION %d\n"
                "SCORE %" PRId64 "\n",
                result,
                state->time,
                state->power,
                state->oxygen,
                state->water,
                state->temperature,
                state->hull,
                state->robot,
                state->active_robot,
                state->repaired,
                state->failed_action,
                calculate_score(state)) < 0) {
        return -1;
    }

    return 0;
}
int report_write_error(FILE *out,const char *reason){
    if(fprintf(out,"RESULT ERROR\nREASON %s\n\n",reason)<0){
        return -1;}
        return 0;
    }
static FILE *open_temp_report(char *temp_path){
    int fd=mkstemp(temp_path);
    if(fd==-1){
        return NULL;
    }
    FILE *out=fdopen(fd,"w");
    if(out==NULL){
        close(fd);
        remove(temp_path);
        return NULL;
    }
    return out;
}
static Errcode save_report(const char *output_path,const BaseState *state,const char *reason){
    const char suffix[]=".tmp.XXXXXX";
    size_t size =strlen(output_path)+sizeof suffix;
    char *temp_path=malloc(size);
    if(temp_path==NULL){
        return ERR_IO;
    }
    snprintf(temp_path,size,"%s%s",output_path,suffix);
    FILE *out=open_temp_report(temp_path);
    if(out==NULL){
        free(temp_path);
        return ERR_IO;
    }
    int write_result;
    if(state!=NULL){
        write_result=report_write_result(out,state);}
        else{
            write_result=report_write_error(out,reason);}
    int close_result=fclose(out);
    if(write_result!=0||close_result!=0||rename(temp_path,output_path)!=0){
        remove(temp_path);
        free(temp_path);
        return ERR_IO;}
        free(temp_path);
        return ERR_OK;
       
    }
    Errcode report_save_result(const char *output_path,const BaseState *state){
        return save_report(output_path,state,NULL);
    }
    Errcode report_save_error(const char *output_path,const char *reason){
        return save_report(output_path,NULL,reason);
    }



