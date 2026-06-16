#ifndef _FORMATTER_H_
#define	_FORMATTER_H_

typedef struct Formatter* Formatter_ptr;

extern void Free_Formatter(Formatter_ptr ptr);

//核心业务
extern void Write_Formatter(Formatter_ptr,
                const char* data,
                const char* timer,
                const char* file,
                const char* level,
                const unsigned int line,
                char* outData,
                unsigned int outDataSize);	

//具体的实例
//formatterType:[时间] [文件名] [行号]: 内容
extern Formatter_ptr Create_Formatter_Type(const char* formatterType);

#endif	//_FORMATTER_H_
