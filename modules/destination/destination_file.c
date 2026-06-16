#include <malloc.h>
#include <string.h>
#include "destination.h"
#include "destination_private.h"

//实现操作函数
int Handle_File(void* context,const char* data)
{
    //断言判断参数
    
    FILE* fd = (FILE*)context;
    return fwrite(data,strlen(data),1,fd);
}

int Close_File(void* context)
{
    //断言判断参数
    
    FILE* fd = (FILE*)context;
    fclose(fd);
    return 0;
}

//绑定结构体
static const Context contextFunction = {
    .Handle_Context 	= 	Handle_File,
    .Close_Context		= 	Close_File
};

//创建实例
Destination_ptr Creat_Destination_File(const char* filePath)
{
    Destination_ptr des = (Destination_ptr)malloc(sizeof(struct Destination));
    //异常机制
    
    FILE* fd = fopen(filePath,"a+");
    //异常机制
    
    des->m_contextFunction	=	&contextFunction;
    des->m_context			=	(void*)fd;	
    return des;
}
