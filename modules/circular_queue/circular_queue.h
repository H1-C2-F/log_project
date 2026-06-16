/**
 * 功能：存储，转发任意类型的任务
 * 核心问题：
 *  如何存储任意类型？
 *      使用万用指针(void*)
 *  如何创建void类型？
 *      万用指针存储的是地址。地址长度只与指令架构有关与语言没有关系.
 *  当任务还在队列中，但任务被外部释放了怎么办？
 *      不考虑此问题。谁创建谁释放。创建方必须考虑队列中还有任务情况后
 *      才可以释放。这不是队列考虑的问题
 * */
#ifndef _CIRCULAR_QUEUE_H_
#define	_CIRCULAR_QUEUE_H_
typedef struct CircularQueue* CircularQueue_ptr;

extern CircularQueue_ptr Create_CircularQueue(unsigned int queueSize);
extern void Destroy_CircularQueue(CircularQueue_ptr);


//此函数内存使用值拷贝。所以InContext类型的生命周期不需要交给队列
//成功返回0
extern int  En_CircularQueue(CircularQueue_ptr,void* inContext);
//成功返回0
extern void* De_CircularQueue(CircularQueue_ptr);

extern int Is_Full_CircularQueue(CircularQueue_ptr q);
extern int Is_Empty_CircularQueue(CircularQueue_ptr q);

#endif //_CIRCULAR_QUEUE_H_
