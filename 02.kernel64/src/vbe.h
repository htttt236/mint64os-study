#ifndef __VBE_H__
#define __VBE_H__

#include "types.h"


// 모드 정보 블록이 저장된 어드레스
#define VBE_MODEINFOBLOCKADDRESS            0x7E00
// 그래픽 모드로 시작하는 플래그가 저장된 어드레스
#define VBE_STARTGRAPHICMODEFLAGADDRESS     0x7C0A


#pragma pack(push, 1)

// VBE에서 정의한 모드 정보 블록(ModeInfoBlock) 자료구조, 256바이트
typedef struct kVBEInfoBlockStruct
{
    //==========================================================================
    // 모든 VBE 버전에 공통인 부분
    //==========================================================================
    word wModeAttribute;        // 모드의 속성
    byte bWinAAttribute;        // 윈도우 A의 속성
    byte bWinBAttribute;        // 윈도우 B의 속성
    word wWinGranulity;         // 윈도우의 가중치(Granularity)
    word wWinSize;              // 윈도우의 크기
    word wWinASegment;          // 윈도우 A가 시작하는 세그먼트 어드레스
    word wWinBSegment;          // 윈도우 B가 시작하는 세그먼트 어드레스
    dword dwWinFuncPtr;         // 윈도우 관련 함수의 포인터(리얼 모드 용)
    word wbytesPerScanLine;     // 화면 스캔 라인(Scan Line) 당 바이트 수
    
    //==========================================================================
    // VBE 버전 1.2 이상 공통인 부분
    //==========================================================================
    word wXResolution;          // X축 픽셀 수 또는 문자 수
    word wYResolution;          // Y축 픽셀 수 또는 문자 수
    byte bXCharSize;            // 한 문자의 X축 픽셀 수
    byte bYCharSize;            // 한 문자의 Y축 픽셀 수
    byte bNumberOfPlane;        // 메모리 플레인(Memory Plane) 수
    byte bBitsPerPixel;         // 한 픽셀을 구성하는 비트 수
    byte bNumberOfBanks;        // 뱅크(Bank) 수
    byte bMemoryModel;          // 비디오 메모리 구성
    byte bBankSize;             // 뱅크의 크기(Kbyte)
    byte bNumberOfImagePages;   // 이미지 페이지 개수
    byte bReserved;             // 페이지 기능을 위해 예약된 영역
    
    // 다이렉트 컬러(Direct Color)에 관련된 필드
    byte bRedMaskSize;              // 빨간색(Red) 필드가 차지하는 크기
    byte bRedFieldPosition;         // 빨간색 필드의 위치
    byte bGreenMaskSize;            // 녹색(Green) 필드가 차지하는 크기
    byte bGreenFieldPosition;       // 녹색 필드의 위치
    byte bBlueMaskSize;             // 파란색(Blue) 필드가 차지하는 크기
    byte bBlueFieldPosition;        // 파란색 필드의 위치
    byte bReservedMaskSize;         // 예약된 필드의 크기
    byte bReservedFieldPosition;    // 예약된 필드의 위치
    byte bDirectColorModeInfo;      // 다이렉트 컬러 모드의 정보
    
    //==========================================================================
    // VBE 버전 2.0 이상 공통인 부분
    //==========================================================================
    dword dwPhysicalBasePointer;    // 선형 프레임 버퍼 메모리의 시작 어드레스
    dword dwReserved1;              // 예약된 필드
    dword dwReserved2;
    
    //==========================================================================
    // VBE 버전 3.0 이상 공통인 부분
    //==========================================================================
    word wLinearbytesPerScanLine;       // 선형 프레임 버퍼 모드의 
                                        // 화면 스캔 라인(Scan Line) 당 바이트 수
    byte bBankNumberOfImagePages;       // 뱅크 모드일 때 이미지 페이지 수
    byte bLinearNumberOfImagePages;     // 선형 프레임 버퍼 모드일 때 이미지 페이지 수
    // 선형 프레임 버퍼 모드일 때 다이렉트 컬러(Direct Color)에 관련된 필드
    byte bLinearRedMaskSize;            // 빨간색(Red) 필드가 차지하는 크기 
    byte bLinearRedFieldPosition;       // 빨간색 필드의 위치
    byte bLinearGreenMaskSize;          // 녹색(Green) 필드가 차지하는 크기
    byte bLinearGreenFieldPosition;     // 녹색 필드의 위치
    byte bLinearBlueMaskSize;           // 파란색(Blue) 필드가 차지하는 크기
    byte bLinearBlueFieldPosition;      // 파란색 필드의 위치
    byte bLinearReservedMaskSize;       // 예약된 필드의 크기
    byte bLinearReservedFieldPosition;  // 예약된 필드의 위치
    dword dwMaxPixelClock;              // 픽셀 클록의 최대 값(Hz)

    byte vbReserved[189];               // 나머지 영역
}VBEMODEINFOBLOCK;

#pragma pack(pop)


VBEMODEINFOBLOCK* kGetVBEModeInfoBlock();

#endif /*__VBE_H__*/