#include <malloc.h>
#include "circular_queue.h"

//核心业务
struct CircularQueue
{
    unsigned int 	    m_head;
    unsigned int 	    m_tail;
    unsigned int 	    m_size;
    void**		        m_node;
};

#define	T CircularQueue_ptr

int Is_Full_CircularQueue(T q)
{
    //断言判断参数
    
    return (q->m_tail + 1) % q->m_size == q->m_head ? 1 : 0;
}

int Is_Empty_CircularQueue(T q)
{
    //断言判断参数
    
    return q->m_head == q->m_tail ? 1 : 0;
}

T Create_CircularQueue(unsigned int queueSize)
{
    //断言判断参数
    
    //+ 1用于判断队列是否满了
    void** context = (void**)malloc(sizeof(void*) * (queueSize + 1));
    //异常机制判断context
    
    T ptr = (T)malloc(sizeof(struct CircularQueue));
    //异常机制判断ptr
    
    ptr->m_size 	=	queueSize + 1;
    ptr->m_node 	= 	context;
    ptr->m_head 	= 	0;
    ptr->m_tail 	= 	0;
    return ptr;
}




void Destroy_CircularQueue(T q)
{
    //断言判断参数

    free(q->m_node);
    free(q);
}

//核心业务:加入

//成功返回0
int  En_CircularQueue(T q,void* incontext)
{
    //断言判断参数
   

    if(Is_Full_CircularQueue(q)) 
    {
        return -1;	
    }
    q->m_node[q->m_tail]    =   incontext;
    q->m_tail = (q->m_tail + 1) % q->m_size;

    return 0;
}

//失败返回NULL
void* De_CircularQueue(T q)
{
    //断言判断参数
    
    if(Is_Empty_CircularQueue(q))
    {
        return NULL;
    }

    void* temp = q->m_node[q->m_head];
    q->m_head = (q->m_head + 1) % q->m_size;

    return temp;
}
#undef 	T
