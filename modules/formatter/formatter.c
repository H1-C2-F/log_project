#include <malloc.h>
#include "formatter.h"
#include "formatter_private.h"

void Free_Formatter(Formatter_ptr ptr)
{
    if(ptr == NULL)
        return;
    free(ptr);
}

//核心业务
void Write_Formatter(Formatter_ptr form, const char* data,
                const char* timer,
                const char* file,
                const char* level,
                const unsigned int line,
                char* outData,
                unsigned int outDataSize)
{
    form->m_writeFormatter(data,timer,file,level,line,outData,outDataSize);
}
