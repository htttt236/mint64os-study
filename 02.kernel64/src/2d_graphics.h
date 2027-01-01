#ifndef __2D_GRAPHICS_H__
#define __2D_GRAPHICS_H__

#include "types.h"
#include "vbe.h"


// 색을 저장하는데 사용할 자료구조, 16비트 색을 사용하므로 word로 정의
typedef word                color;

// 0~255 범위의 R, G, B를 16비트 색 형식으로 변환하는 매크로
// 0~255의 범위를 0~31, 0~63으로 축소하여 사용하므로 각각 8과 4로 나누어줘야 함
// 나누기 8과 나누기 4는 >> 3과 >> 2로 대체
#define RGB(r, g, b)        (((byte)(r) >> 3) << 11 | \
                            (((byte)(g) >> 2) << 5) | ((byte)(b) >> 3))



void kDrawPixel(int iX, int iY, color stColor);
void kDrawLine(int iX1, int iY1, int iX2, int iY2, color stColor);
void kDrawRect(int iX1, int iY1, int iX2, int iY2, color stColor, bool bFill);
void kDrawCircle(int iX, int iY, int iRadius, color stColor, bool bFill);
void kDrawText(int iX, int iY, color stTextColor, color stBackgroundColor,
        const char* pcString, int iLength);


#endif /*__2D_GRAPHICS_H__*/