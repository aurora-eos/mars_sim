#ifndef COMMON_H
#define COMMON_H

#define MAX_EVENTS  72  //事件数量最多为72
#define MAX_ACTIONS 72  //行动数量最多为72
#define MAX_CHANGES 3   //资源变化最多为3

typedef enum{
    ERR_OK=0,  //正常输出返回0
    ERR_ARGS=1,  //命令行参数错误返回1
    ERR_COUNT=2,  //事件数量!=行动数量返回2
    ERR_PARSE=3,  //格式错误返回3
    ERR_RANGE=4,  //数值范围错误返回4
    ERR_IO=5,  //文件打开或写入失败返回5
}Errcode;  //用于main函数的返回值和report REASON

typedef enum{
    RES_POWER,RES_OXYGEN,RES_WATER,RES_TEMPERATURE,RES_HULL,RES_UNKNOWN
}ResourceId;  //用于判断event.txt中的事件名称是否合法,如果不合法返回RES_UNKNOWN,合法（如事件为POWER，返回RES_POWER）

typedef enum {
    FAULT_SOLAR,FAULT_OXYGEN,FAULT_COMMUNICATION,FAULT_COUNT
}FaultId;  //用作判断故障类型并激活故障的下标(如OXYGEN_LEAK，则fault[FAULT_OXYGEN]=1)，一共三种故障，FAULT_COUNT表示故障总数为3
#endif
