#include <malloc.h>
#include "destination.h"
#include "destination_private.h"
int Free_Destination(Destination_ptr des)
{
    //断言判断参数
    if(des == NULL)
        return -1;
    //关闭打开的context
    des->m_contextFunction->Close_Context(des->m_context);
    free(des);
    return 0;
}
int Write_Destination(Destination_ptr des,const char* data)
{
    //断言判断参数
    return des->m_contextFunction->Handle_Context(des->m_context,data);
}
