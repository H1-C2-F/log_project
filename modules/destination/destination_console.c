#include <malloc.h>
#include "destination.h"
#include "destination_private.h"

//实现操作函数
int Handle_Console(void* context,const char* data)
{
    //断言判断参数
    
    FILE* stdOut = (FILE*)context;
    //因为控制台是stdout,所以不需要context
    
    return fprintf(stdOut,"%s",data);
}
int Close_Console(void* context)
{
    //控制台没有需要关闭的东西
    return 0;
}

//绑定结构体
static const Context contextFunction = {
    .Handle_Context 	= 	Handle_Console,
    .Close_Context		= 	Close_Console
};

//创建实例
Destination_ptr Creat_Destination_Console(void)
{
    Destination_ptr des = (Destination_ptr)malloc(sizeof(struct Destination));
    //异常机制
    
    des->m_contextFunction	=	&contextFunction;
    des->m_context			=	(void*)stdout;	
    return des;
}
