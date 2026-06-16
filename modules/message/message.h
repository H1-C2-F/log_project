#ifndef _MESSAGE_H_
#define	_MESSAGE_H_

typedef struct Message* Message_ptr;

//创建
Message_ptr Create_Message(void);
//删除
void Free_Message(Message_ptr);

//核心业务:打包成任务
int Write_Message(Message_ptr message,
                  const char* data,
                  const char* level,
                  const char* file,
                  unsigned int line);

extern const char* Get_File_Message(Message_ptr message);
extern const char* Get_Timer_Message(Message_ptr message);
extern const char* Get_Level_Message(Message_ptr message);
extern const char* Get_Data_Message(Message_ptr message);
extern unsigned int Get_Line_Message(Message_ptr message);

#endif //_MESSAGE_H_
