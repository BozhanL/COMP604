#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int main(int argc, char *argv[])
{
    // Check number of arg
    if (argc != 3)
    {
        printf("Usage: %s <file> <offset>\n", argv[0]);
        exit(1);
    }

    // Open the file
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0)
    {
        printf("Invalid file\n");
        printf("Usage: %s <file> <offset>\n", argv[0]);
        exit(1);
    }

    // Parse the offset
    int offset = atoi(argv[2]);

    // Do a lseek
    int real_offset = lseek(fd, offset);
    printf("Real offset: %d\n", real_offset);

    // buf can only hold 8 byte of string, last byte is null terminator
    char buf[9] = {0};
    // Read 8 byte from file
    int ret = read(fd, buf, sizeof(buf) - 1);
    if (ret < 0)
    {
        printf("Read error: %d\n", ret);
        printf("Usage: %s <file> <offset>\n", argv[0]);
        exit(1);
    }
    printf("Read %d bytes, content: r#\"%s\"#\n", ret, buf); // Print read content, surround with r#"(content)"#

    exit(0);

    // Here is the shell code to test this program

    // echo 0123456789 > t.txt
    // filetest t.txt 0
}