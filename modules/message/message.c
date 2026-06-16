#include <malloc.h>
#include <time.h>
#include "message.h"

struct Message
{
    const char*		m_data;		
    const char* 	m_file;
    unsigned int	m_line;
    char*			m_time;
    const char*		m_level;
    //....
};

#define	T	Message_ptr
/*---------------------------静态实现-----------------------------------*/
static void
Get_Timeter(char* output,int size)
{
    time_t rawtime;
    struct tm *info;

    time(&rawtime);               // 获取系统当前时间戳
    info = localtime(&rawtime);   // 转换为本地结构化时间
    // 格式化为：年-月-日-时-分-秒
    strftime(output, size, "%Y-%m-%d-%H:%M:%S", info);
}

/*---------------------------------------------------------------------*/
//核心业务
const char* Get_File_Message(Message_ptr message){return message->m_file;}
const char* Get_Timer_Message(Message_ptr message){return message->m_time;}
const char* Get_Level_Message(Message_ptr message){return message->m_level;}
const char* Get_Data_Message(Message_ptr message){return message->m_data;}
unsigned int Get_Line_Message(Message_ptr message){return message->m_line;}
int Write_Message(Message_ptr message,
                  const char* data,
                  const char* level,
                  const char* file,
                  unsigned int line)
{
    //断言判断形参
    
    message->m_file		=	file;
    message->m_line		=	line;
    message->m_data		=	data;
    message->m_level	=	level;
    
    char buff[50] = {0};
    Get_Timeter(buff,50);
    unsigned int len = snprintf(message->m_time,25,"%s",buff);
    *(message->m_time + len) = '\0';
    
    return 0;
}
//创建
T Create_Message(void)
{
    T ptr = (T)malloc(sizeof(struct Message));
    //出错调用异常机制
    ptr->m_time = (char*)malloc(sizeof(char) * 25);
    //出错调用异常机制
    return ptr;
}
//删除
void Free_Message(T message)
{
    //断言判断形参
    free(message->m_time);
    free(message);
}
#undef	T
