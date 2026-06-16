#ifndef _DESTINATION_PRIVATE_H_
#define	_DESTINATION_PRIVATE_H_

//核心业务
/*
	context:输出给谁--->(属性)
	Context结构体:执行context操作的函数--->(行为)
	data:context操作的数据--->(数据)
*/
typedef struct{
    //返回值为写入的长度
    int (*Handle_Context)(void* context,const char* data);
    //返回0表示成功
    int (*Close_Context)(void* context);
}Context;

struct Destination {
    const Context* 		m_contextFunction;	
    void*				m_context;			
};
#endif //_DESTINATION_PRIVATE_H_
