#include <stdio.h>
#include <malloc.h>
#include "bmp_reader.h" // 导入BMP读取头文件

BITMAPFILEHEADER fileHeader;
BITMAPINFOHEADER infoHeader;

#define MAX_LENGTH 6220800

int pre_check(FILE *fp);

int main(int argc, char *argv[])
{

    if (argc != 3)
    { // 命令行参数缺失（必须为生成的程序、源文件和要写入的文件）
        fprintf(stderr, "Usage: %s <src> <ciphertext>\n");
        return EXIT_FAILURE;
    }

    FILE *fp, *cip; // 源文件指针和要隐写文件的指针

    if ((fp = fopen(argv[1], "rb")) == NULL)
    { // 源文件无法打开
        perror("foepn src");
        return EXIT_FAILURE;
    }

    if ((cip = fopen(argv[2], "wb")) == NULL)
    { // 要写入的文件无法打开
        perror("fopen ciphertext");
        fclose(fp);
        return EXIT_FAILURE;
    }

    unsigned short fileType;
    fread(&fileType, 1, sizeof(unsigned short), fp);
    if (fileType != 0x4d42)
    { // 判断源文件是否为BMP格式
        fprintf(stderr, "File type error\n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    /* 检测源文件是否是BMP格式，如果不是，将错误信息输入到stderr中，关闭文件并返回错误值 */

    rewind(fp); // 使指针指向开头
    int status = EXIT_SUCCESS; // 用于判断程序的功能是否全部实现
    unsigned char header[54]; // 用于检验文件字节数
    size_t bytes_read;
    if((bytes_read = fread(header, 1, sizeof header, fp)) != 54){
        fprintf(stderr, "Reading BMP header fail\n");
        status = EXIT_FAILURE;
        goto cleanup;
    }

    fseek(fp, 0, SEEK_SET); // 使指针指向开头
    if(pre_check(fp))
    { // 检测各项数值是否正常
        status = EXIT_FAILURE;
        goto cleanup;
    }
    
    FILE *dst; // 隐写后的文件的指针

    
    


    cleanup:
}

int pre_check(FILE *fp)
{
    if(fread(&fileHeader, sizeof fileHeader, 1, fp) != 1)
    { // 判断BMP文件头的读取是否成功
        fprintf(stderr, "Error reading fileHeader\n");
        return 1;
    }
    if(fread(&infoHeader, sizeof infoHeader, 1, fp) != 1)
    { // 判断BMP信息头的读取是否成功
        fprintf(stderr, "Error reading infoHeader\n");
        return 1;
    }

    size_t file_size;
    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    if(fileHeader.bfOffBits < 54 || fileHeader.bfOffBits >= file_size)
    { // 判断BMP图片的像素偏移量是否有效
        fprintf(stderr, "BMP pixel offset invalid\n");
        return 1;
    }

    if(infoHeader.biSize != 40)
    { // 判断BMP图片信息头的大小是否为40字节
        fprintf(stderr, "Info header size is not 40\n");
        return 1;
    }

    if(infoHeader.biBitCount != 24)
    { // 判断BMP图片的位深是否为24
        fprintf(stderr, "Bit count is not 24\n");
        return 1;
    }

    if(infoHeader.biCompression != 0)
    { // 判断BMP图片是否被压缩
        fprintf(stderr, "The bmp has been compressed\n");
        return 1;
    }

    return 0; // 检测未发现异常则返回0
}