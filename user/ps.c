// Bozhan Liang 23209715
#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    // If no arg
    if (argc == 1)
    {
        printprocess();
    }
    // If there is only one arg, and it is "-r"
    else if (argc == 2 && strcmp(argv[1], "-r") == 0)
    {
        printrunningprocess();
    }
    else
    {
        printf("Wrong command option!\n");
        exit(1);
    }
    exit(0);
}
