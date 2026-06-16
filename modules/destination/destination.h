/*
	数据的来源是字符串
*/
#ifndef _DESTINATION_H_
#define	_DESTINATION_H_
typedef struct Destination* Destination_ptr;

//返回0表示成功
extern int Free_Destination(Destination_ptr);
//返回值为写入的长度
extern int Write_Destination(Destination_ptr,const char* data);

//创建不同的输出目的地.不在公共实现文件中
extern Destination_ptr Creat_Destination_Console(void);
extern Destination_ptr Creat_Destination_File(const char* filePath);
#endif //_DESTINATION_H_
