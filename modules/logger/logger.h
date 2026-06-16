/**
 *
 * 功能：组合各功能
 * 核心问题：
 *  如何保证唯一性?
 *      当一个程序调用此项目时必须保证唯一性。
 *      不然可能导致不同程序输出到同一目的地中.
 *
 *
 * */
#ifndef _LOGGER_H_
#define	_LOGGER_H_

void Create_Logger(void);
void Directory_Logger(void);

struct Formatter;
struct Destination;
int Binding_Formatter_And_Destination(struct Formatter*,struct Destination*);

//formatterType:[时间] [文件名] [行号]: 内容
extern struct Formatter* Create_Formatter_Type(const char* formatterType);
//创建不同的输出目的地.不在公共实现文件中
extern struct Destination* Creat_Destination_Console(void);
extern struct Destination* Creat_Destination_File(const char* filePath);

//核心业务
void Write_Logger(const char* data,
                  const char* file,
                  unsigned int line,
                  const char* level);
#define	LOG_INFO(str)	\
	Write_Logger((str),__FILE__,__LINE__,"INFO")
#define	LOG_WRING(str)	\
	Write_Logger((str),__FILE__,__LINE__,"WRING")

#endif //_LOGGER_H_
