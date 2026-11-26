#ifndef BMP_READER_H
#define BMP_READER_H

#define BMP_READER_VERSION 1.0 /* 版本号 */

typedef struct tagBITMAPFILEHEADER
{                               // BMP文件信息头
    unsigned short bfType;      // 19778，对应的十六进制是0x4d42
    unsigned int bfSize;        // 文件大小（2~5字节）
    unsigned short bfReversed1; // 保留，必须设置为0（6~7字节）
    unsigned short bfReversed2; // 保留，必须设置为0（8~9字节）
    unsigned int bfOffBits;     // 从文件头到像素数据的偏移（10~13字节）
} BITMAPFILEHEADER;

typedef struct tagBITMAPINFOHEADER
{                                 // BMP图片信息头
    unsigned int biSize;          // 此结构体的大小（14~17字节）
    unsigned int biWidth;         // 图像的宽（18~21字节）
    unsigned int biHeight;        // 图像的高（22~25字节）
    unsigned short biPlanes;      // BMP文件的平面属，等于1（26~27字节）
    unsigned short biBitCount;    // 像素所占的位数，此处应为24（28~29字节）
    unsigned int biCompression;   // 图像压缩的类型，此处为0，表示不压缩（30~34字节）
    unsigned int biSizeImage;     // 像素数据所占大小, 这个值应该等于上面文件头结构中bfSize-bfOffBits (34-37字节)
    unsigned int biXPelsPerMeter; // 说明水平分辨率（38~41字节）
    unsigned int biYPelsPerMeter; // 说明垂直分辨率（42~45字节）
    unsigned int biClrUsed;       // 说明位图实际使用的彩色表中的颜色索引数（设为0的话，则说明使用所有调色板项）。 (46-49字节)
    unsigned int biClrImportant;  // 说明对图象显示有重要影响的颜色索引的数目，如果是0，表示都重要。(50-53字节)
} BITMAPINFOHEADER;

typedef struct _PixelInfo
{                              // 调色盘，由颜色索引数决定
    unsigned char rgbBlue;     // 该颜色的蓝色分量（24位下值范围为0~255）
    unsigned char rgbGreen;    // 该颜色的绿色分量（24位下值范围为0~255）
    unsigned char rgbRed;      // 该颜色的红色分量（24位下值范围为0~255）
    unsigned char rgbReserved; // 保留，必须为0
} PixelInfo;

#endif /* BMP_READER_H */