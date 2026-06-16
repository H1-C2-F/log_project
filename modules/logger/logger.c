#include <malloc.h>
#include <pthread.h>
#include "logger.h"
#include "../message/message.h"
#include "../formatter/formatter.h"
#include "../destination/destination.h"
#include "../circular_queue/circular_queue.h"

typedef struct Logger* Logger_ptr;
struct Logger
{
    struct Formatter*   m_formatter;
    struct Destination* m_destination;

    CircularQueue_ptr   m_messageCircularQueue;
    pthread_mutex_t     m_messageMutex;
            
    CircularQueue_ptr   m_stringCircularQueue;
    pthread_mutex_t     m_stringMutex;

    pthread_t           m_messageThread;
    pthread_t           m_StringThread;


};

extern void* Dispose_String(void* arg);
extern void* Dispose_Message(void* arg);
//创建全局唯一
static struct Logger logger = 
{
    .m_destination              =   NULL,
    .m_formatter                =   NULL,
    .m_messageCircularQueue     =   NULL,
    .m_stringCircularQueue      =   NULL,
    .m_messageMutex             =   PTHREAD_MUTEX_INITIALIZER,
    .m_stringMutex              =   PTHREAD_MUTEX_INITIALIZER
};

void Create_Logger(void)
{
    logger.m_destination                = NULL;
    logger.m_formatter                  = NULL;
    logger.m_messageCircularQueue       = Create_CircularQueue(100);
    logger.m_stringCircularQueue        = Create_CircularQueue(100);
    pthread_mutex_init(&logger.m_messageMutex,NULL);
    pthread_mutex_init(&logger.m_stringMutex,NULL);

}
void Directory_Logger(void);
//{
//            
//    Destroy_CircularQueue(logger.m_messageCircularQueue);
//    Destroy_CircularQueue(logger.m_stringCircularQueue);
//    Free_Formatter(logger.m_formatter);
//    Free_Destination(logger.m_destination);
//
//    pthread_mutex_destroy(&logger.m_mutex);
//    pthread_mutex_destroy(&logger.m_mutex);
//            
//    pthread_mutex_unlock(&logger.m_mutex);
//}

int Binding_Formatter_And_Destination(struct Formatter* form,struct Destination* des)
{
    //断言判断参数

    Free_Formatter(logger.m_formatter);
    Free_Destination(logger.m_destination);
            
    logger.m_formatter      =   form;
    logger.m_destination    =   des;

    pthread_create(&logger.m_messageThread,NULL,Dispose_Message,logger.m_formatter);
    pthread_create(&logger.m_messageThread,NULL,Dispose_String,logger.m_destination);

    return 0;
}

//核心业务
void Write_Logger(const char* data,
                  const char* file,
                  unsigned int line,
                  const char* level)
{
    pthread_mutex_lock(&logger.m_messageMutex);
    //创建结点
    Message_ptr me = Create_Message();
    Write_Message(me,data,level,file,line);
            
    while(Is_Full_CircularQueue(logger.m_messageCircularQueue))
    {
        //等待唤醒
    }
    //加入队列
    En_CircularQueue(logger.m_messageCircularQueue,(void*)me);

   pthread_mutex_unlock(&logger.m_messageMutex);
}

void* Dispose_Message(void* arg)
{
    //断言判断参数
    
    Formatter_ptr form = (Formatter_ptr) arg;

    while(1)
    {
        pthread_mutex_lock(&logger.m_messageMutex);
        while(Is_Empty_CircularQueue(logger.m_messageCircularQueue))
        {
            //等待唤醒
        }
        Message_ptr me = (Message_ptr)De_CircularQueue(logger.m_messageCircularQueue);
                
        unsigned int outDataSize = 100;
        char* outData = (char*)malloc(sizeof(char) * outDataSize);
        Write_Formatter(form,
                        Get_Data_Message(me),
                        Get_Timer_Message(me), 
                        Get_File_Message(me), 
                        Get_Level_Message(me), 
                        Get_Line_Message(me), 
                        outData,
                        outDataSize);
        Free_Message(me);
        pthread_mutex_unlock(&logger.m_messageMutex);

        //存入到目的地队列中
        pthread_mutex_lock(&logger.m_stringMutex);

        while(Is_Full_CircularQueue(logger.m_stringCircularQueue))
        {
            //等待唤醒
        }
        En_CircularQueue(logger.m_stringCircularQueue,outData);
        pthread_mutex_unlock(&logger.m_stringMutex);
    }

    pthread_exit(NULL);
}
void* Dispose_String(void* arg)
{
    //断言判断参数

    Destination_ptr des = (Destination_ptr)arg;
    while(1)
    {
        pthread_mutex_lock(&logger.m_stringMutex);
        while(Is_Empty_CircularQueue(logger.m_stringCircularQueue))
        {
            //等待唤醒
        }
        char* data = (char*)De_CircularQueue(logger.m_stringCircularQueue);
                
        Write_Destination(des,data);
        free(data);
        pthread_mutex_unlock(&logger.m_stringMutex);
    }

}
