#include "logger/logger.h"

int main(void)
{
    Create_Logger();
    Binding_Formatter_And_Destination(Create_Formatter_Type(""),
                    Creat_Destination_Console());
    Write_Logger("OK!",__FILE__,__LINE__,"INFO");
    return 0;
}
