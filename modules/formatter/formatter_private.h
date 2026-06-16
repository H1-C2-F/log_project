#ifndef _FORMATTER_PRIVATE_H_
#define	_FORMATTER_PRIVATE_H_

struct Formatter
{
    void (*m_writeFormatter)(const char* data,
                const char* timer,
                const char* file,
                const char* level,
                const unsigned int line,
                char* outData,
                unsigned int outDataSize);	
};

#endif	//_FORMATTER_PRIVATE_H_
