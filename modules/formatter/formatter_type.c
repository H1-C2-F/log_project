#include <malloc.h>
#include <stdio.h>
#include "formatter.h"
#include "formatter_private.h"

void Write_Formatter_Type(const char* data,
                const char* timer,
                const char* file,
                const char* level,
                const unsigned int line,
                char* outData,
                unsigned int outDataSize)
{
    snprintf(outData,outDataSize,"[%s] [%s] [%s] [%u] : [%s]",
                    timer,
                    level,
                    file,
                    line,
                    data);
}

Formatter_ptr Create_Formatter_Type(const char *formatterType)
{
    Formatter_ptr form = (Formatter_ptr)malloc(sizeof(struct Formatter));
    //异常机制
    form->m_writeFormatter = &Write_Formatter_Type;
    return form;
}
