#include "argumentsParser.h"

int main(int arg_count, char* arg_val[]) 
{
    ArgumentParser parser;
    parser.parseArguments(arg_count, arg_val);
    parser.run();
    return 0;  
}
