#include "types.h"
#include "keyboard.h"
#include "descriptor.h"
#include "assembly_utility.h"
#include "utility.h"
#include "pic.h"
#include "console.h"
#include "console_shell.h"
#include "task.h"
#include "pit.h"
#include "dynamic_memory.h"
#include "harddisk.h"
#include "file_system.h"
#include "serial_port.h"
#include "multiprocessor.h"
#include "vbe.h"
#include "2d_graphics.h"
#include "local_apic.h"

// Application Processor를 위한 main함수
void MainForApplicationProcessor(void);
// 그래픽 모드를 테스트하는 함수
void kStartGraphicModeTest();

// Bootstarp Processor용 C언어 커널 엔트리 포인트
void main(){

    // 부트 로더에 있는 BSP 플래그를 읽어서 Application Processor이면
    // 해당 코어용 초기화 함수로 이동
    if(*((byte*)BOOTSTRAPPROCESSOR_FLAGADDRESS) == 0)
    {
        MainForApplicationProcessor();
    }

    // Bootstrap Processor가 부팅을 완료했으므로, 0x7c09에 있는 Bootstrap Processor를
    // 나타내는 플래그를 0으로 설정하여 Application Processor용으로 코드 실행 경로를 변경
    *((byte*)BOOTSTRAPPROCESSOR_FLAGADDRESS) = 0;

    // 콘솔 초기화 후 작업 수행
    kInitializeConsole(0, 10);

    kPrintf("%s","switch to IA-32e mode\n");
    kPrintf("IA-32e C language kernel start\n");

    kPrintf("GDT initialize and switch for IA-32e mode......");
    kInitializeGDTTableAndTSS();
    kLoadGDTR(GDTR_STARTADDRESS);
    kPrintf("pass\n");

    kPrintf("TSS segment load......");
    kLoadTR(GDT_TSSSEGMENT);
    kPrintf("pass\n");

    kPrintf("IDT nitialize......");
    kInitializeIDTTables();
    kLoadIDTR(IDTR_STARTADDRESS);
    kPrintf("pass\n");

    kPrintf("total RAM size check......");
    kCheckTotalRAMSize();
    kPrintf("pass, size = %d MB\n", kGetTotalRAMSize());

    kPrintf("TCB pool and scheduler initialize......");
    kInitializeScheduler();
    kPrintf("pass\n");
    // 1ms당 한 번씩 인터럽트가 발생하도록 설정
    kInitializePIT(MSTOCOUNT(1), 1);

    // 동적 메모리 초기화
    kPrintf("dynamic memory initialize......");
    kInitializeDynamicMemory();
    kPrintf("pass\n");

    kPrintf("keyboard activate and queue initialize......");
    // 키보드 활성화
    if(kInitializeKeyboard() == true){
        kPrintf("pass\n");
        kChangeKeyboardLED(false, true, false);
    }
    else{
        kPrintf("fail");
        while(true);
    }

    kPrintf("PIC controller and interrupt initialize......");
    kInitializePIC();
    kMaskPICInterrupt(0);
    kEnableInterrupt();
    kPrintf("pass\n");

    // 파일 시스템 초기화
    kPrintf("file system initialize.........");
    if(kInitializeFileSystem() == true){
        kPrintf("pass\n");
    }
    else{
        kPrintf("fail\n");
    }

    // 시리얼 포트 초기화
    kPrintf("serial port initialize.........");
    kInitializeSerialPort();
    kPrintf("pass\n");

    //유휴 태스크를 시스템 스레드로 생성하고 셀을 시작
    kCreateTask(TASK_FLAGS_LOWEST | TASK_FLAGS_THREAD | TASK_FLAGS_SYSTEM | TASK_FLAGS_IDLE, 0, 0,
               (qword)kIdleTask, kGetAPICID());
    
    // 그래픽 모드가 아니면 콘솔 셸 실행
    if(*(byte*) VBE_STARTGRAPHICMODEFLAGADDRESS == 0)
    {
        kStartConsoleShell();
    }
    // 그래픽 모드이면 그래픽 모드 테스트 함수 실행
    else
    {
        kStartGraphicModeTest();
    }
}

// Application Processor용 C언어 커널 엔트리 포인트
void MainForApplicationProcessor()
{
    qword qwTickCount;

    // GDT 테이블을 설정
    kLoadGDTR(GDTR_STARTADDRESS);

    // TSS 디스크립터를 설정. TSS 세그먼트와 디스크립터를 Application Processor의
    // 수만큼 생성했으므로, APIC ID를 이용하여 TSS 디스크립터를 할당
    kLoadTR(GDT_TSSSEGMENT + (kGetAPICID() * sizeof(GDTENTRY16)));

    // IDT 테이블을 설정
    kLoadIDTR(IDTR_STARTADDRESS);

    // 스케줄러 초기화
    kInitializeScheduler();

    // 현재 코어의 로컬 APIC를 활성화
    kEnableSoftwareLocalAPIC();

    // 모든 인터럽트를 수신할 수 있도록 태스크 우선 순위 레지스터를 0으로 설정
    kSetTaskPriority(0);

    // 로컬 APIC의 로컬 벡터 테이블을 초기화
    kInitializeLocalVectorTable();

    // 인터럽트를 활성화
    kEnableInterrupt();    

    // 대칭 I/O 모드 테스트를 위해 Application Processor가 시작한 후 한번만 출력
    kPrintf("Application Processor[APIC ID: %d] Is Activated\n",
            kGetAPICID());

    // 유휴 태스크 실행
    kIdleTask();
}

// x를 절댓값으로 변환하는 매크로
#define ABS(x)      (((x) >= 0) ? (x) : -(x))

// 임의의 x, y 좌표를 반환
void kGetRandomXY(int* piX, int* piY)
{
    int iRandom;

    // X좌표를 계산
    iRandom = kRandom();
    *piX = ABS(iRandom) % 1000;

    // Y좌표를 계산
    iRandom = kRandom();
    *piY = ABS(iRandom) % 700;
} 

// 임의의 색을 반환
color kGetRandomColor()
{
    int iR, iG, iB;
    int iRandom;

    iRandom = kRandom();
    iR = ABS(iRandom) % 256;
    
    iRandom = kRandom();
    iG = ABS(iRandom) % 256;

    iRandom = kRandom();
    iB = ABS(iRandom) % 256;

    return RGB(iR, iG, iB);
}

// 윈도우 프레임을 그림
void kDrawWindowFrame(int iX, int iY, int iWidth, int iHeight, const char* pcTitle)
{
    char* pcTestString1 = "This is MINT64 OS's window prototype";
    char* pcTestString2 = "Coming soon";

    // 윈도우 프레임의 가장자리를 그림, 2 픽셀 두께
    kDrawRect(iX, iY, iX+iWidth, iY+iHeight, RGB(109,218,22), false);
    kDrawRect(iX+1, iY+1, iX+iWidth-1, iY+iHeight-1, RGB(109,218,22), false);

    // 제목 표시줄을 채움
    kDrawRect(iX, iY+3, iX+iWidth-1, iY+21, RGB(79,204,11), true);

    // 윈도우 제목을 표시
    kDrawText(iX+6, iY+3, RGB(255,255,255), RGB(79,204,11), pcTitle, kStrLen(pcTitle));

    // 제목 표시줄을 입체로 보이게 위쪽의 선을 그림, 2 픽셀 두께
    kDrawLine(iX+1, iY+1, iX+iWidth-1, iY+1, RGB(183,249, 171));
    kDrawLine(iX+1, iY+2, iX+iWidth-1, iY+2, RGB(150,210,140));

    kDrawLine(iX+1, iY+2, iX+1, iY+20, RGB(183,249,171));
    kDrawLine(iX+2, iY+2, iX+2, iY+20, RGB(150,210,140));
    
    // 제목 표시줄의 아래쪽에 선을 그림
    kDrawLine(iX+2, iY+19, iX+iWidth-2, iY+19, RGB(46,59,30));
    kDrawLine(iX+2, iY+20, iX+iWidth-2, iY+20, RGB(46,59,30));

    // 닫기 버튼을 그림, 오른쪽 상단에 표시
    kDrawRect(iX+iWidth-2-18, iY+1, iX+iWidth-2, iY+19,
            RGB(255,255,255), true);

    // 닫기 버튼을 입체로 보이게 선을 그림, 2 픽셀 두께로 그림
    kDrawRect(iX+iWidth-2, iY+1, iX+iWidth-2, iY+19-1,
            RGB(86,86,86), true);
    kDrawRect(iX+iWidth-2-1, iY+1, iX+iWidth-2-1, iY+19-1,
            RGB(86,86,86), true);
    kDrawRect(iX+iWidth-2-18+1, iY+19, iX+iWidth-2, iY+19,
            RGB(86,86,86), true);
    kDrawRect(iX+iWidth-2-18+1, iY+19-1, iX+iWidth-2, iY+19-1,
            RGB(86,86,86), true);

    kDrawLine(iX+iWidth-2-18, iY+1, iX+iWidth-2-1, iY+1,
            RGB(229,229,229));
    kDrawLine(iX+iWidth-2-18, iY+1+1, iX+iWidth-2-2, iY+1+1,
            RGB(229,229,229));
    kDrawLine(iX+iWidth-2-18, iY+1, iX+iWidth-2-18, iY+19,
            RGB(229,229,229));
    kDrawLine(iX+iWidth-2-18+1, iY+1, iX+iWidth-2-18+1, iY+19-1,
            RGB(229,229,229));
    
    // 대각선 X를 그림, 3 픽셀로 그림
    kDrawLine(iX + iWidth - 2 - 18 + 4, iY + 1 + 4, iX + iWidth - 2 - 4, iY + 19 - 4, 
            RGB(71, 199, 21));
    kDrawLine(iX + iWidth - 2 - 18 + 5, iY + 1 + 4, iX + iWidth - 2 - 4, iY + 19 - 5, 
            RGB(71, 199, 21));
    kDrawLine(iX + iWidth - 2 - 18 + 4, iY + 1 + 5, iX + iWidth - 2 - 5, iY + 19 - 4, 
            RGB(71, 199, 21));
    
    kDrawLine(iX + iWidth - 2 - 18 + 4, iY + 19 - 4, iX + iWidth - 2 - 4, iY + 1 + 4, 
            RGB(71, 199, 21));
    kDrawLine(iX + iWidth - 2 - 18 + 5, iY + 19 - 4, iX + iWidth - 2 - 4, iY + 1 + 5, 
            RGB(71, 199, 21));
    kDrawLine(iX + iWidth - 2 - 18 + 4, iY + 19 - 5, iX + iWidth - 2 - 5, iY + 1 + 4, 
            RGB(71, 199, 21));


    // 내부를 그림
    kDrawRect(iX + 2, iY + 21, iX + iWidth - 2, iY + iHeight - 2, 
            RGB(255, 255, 255), true);
    
    // 테스트 문자 출력
    kDrawText(iX + 10, iY + 30, RGB(0, 0, 0), RGB(255, 255, 255), pcTestString1,
            kStrLen(pcTestString1));
    kDrawText(iX + 10, iY + 50, RGB(0, 0, 0), RGB(255, 255, 255), pcTestString2,
            kStrLen(pcTestString2));
}

// 그래픽 모드를 테스트하는 함수
void kStartGraphicModeTest()
{
    VBEMODEINFOBLOCK* pstVBEMode;
    int iX1, iY1, iX2, iY2;    
    color stColor1, stColor2;
    int i;
    char* vpcString[] = { "Pixel", "Line", "Rectangle", "Circle", "MINT64 OS~!!!" };

    //==========================================================================
    // 점, 선, 사각형, 원, 그리고 문자를 간단히 출력
    //==========================================================================
    // (0, 0)에 Pixel이란 문자열을 검은색 바탕에 흰색으로 출력
    kDrawText( 0, 0, RGB( 255, 255, 255), RGB( 0, 0, 0 ), vpcString[ 0 ], 
        kStrLen( vpcString[ 0 ] ) );
    // 픽셀을 (1, 20), (2, 20)에 흰색으로 출력
    kDrawPixel( 1, 20, RGB( 255, 255, 255 ) );
    kDrawPixel( 2, 20, RGB( 255, 255, 255 ) );
    
    // (0, 25)에 Line이란 문자열을 검은색 바탕에 빨간색으로 출력
    kDrawText( 0, 25, RGB( 255, 0, 0), RGB( 0, 0, 0 ), vpcString[ 1 ], 
        kStrLen( vpcString[ 1 ] ) );
    // (20, 50)을 중심으로 (1000, 50) (1000, 100), (1000, 150), (1000, 200), 
    // (1000, 250)까지 빨간색으로 출력
    kDrawLine( 20, 50, 1000, 50, RGB( 255, 0, 0 ) );
    kDrawLine( 20, 50, 1000, 100, RGB( 255, 0, 0 ) );
    kDrawLine( 20, 50, 1000, 150, RGB( 255, 0, 0 ) );
    kDrawLine( 20, 50, 1000, 200, RGB( 255, 0, 0 ) );
    kDrawLine( 20, 50, 1000, 250, RGB( 255, 0, 0 ) );
    
    // (0, 180)에 Rectangle이란 문자열을 검은색 바탕에 녹색으로 출력
    kDrawText( 0, 180, RGB( 0, 255, 0), RGB( 0, 0, 0 ), vpcString[ 2 ], 
        kStrLen( vpcString[ 2 ] ) );
    // (20, 200)에서 시작하여 길이가 각각 50, 100, 150, 200인 사각형을 녹색으로 출력
    kDrawRect( 20, 200, 70, 250, RGB( 0, 255, 0 ), false );
    kDrawRect( 120, 200, 220, 300, RGB( 0, 255, 0 ), true );
    kDrawRect( 270, 200, 420, 350, RGB( 0, 255, 0 ), false );
    kDrawRect( 470, 200, 670, 400, RGB( 0, 255, 0 ), true );
    
    // (0, 550)에 Circle이란 문자열을 검은색 바탕에 파란색으로 출력
    kDrawText( 0, 550, RGB( 0, 0, 255), RGB( 0, 0, 0 ), vpcString[ 3 ], 
        kStrLen( vpcString[ 3 ] ) );
    // (45, 600)에서 시작하여 반지름이 25, 50, 75, 100인 원을 파란색으로 출력
    kDrawCircle( 45, 600, 25, RGB( 0, 0, 255 ), false ) ;
    kDrawCircle( 170, 600, 50, RGB( 0, 0, 255 ), true ) ;
    kDrawCircle( 345, 600, 75, RGB( 0, 0, 255 ), false ) ;
    kDrawCircle( 570, 600, 100, RGB( 0, 0, 255 ), true ) ;
    
    // 키 입력 대기
    kGetch();
    
    //==========================================================================
    // 점, 선, 사각형, 원, 그리고 문자를 무작위로 출력
    //==========================================================================
    // q 키가 입력될 때까지 아래를 반복
    do
    {
        // 점 그리기
        for( i = 0 ; i < 100 ; i++ )
        {
            // 임의의 X좌표와 색을 반환
            kGetRandomXY( &iX1, &iY1 );
            stColor1 = kGetRandomColor();
            
            // 점 그리기
            kDrawPixel( iX1, iY1, stColor1 );
        }        
        
        // 선 그리기
        for( i = 0 ; i < 100 ; i++ )
        {
            // 임의의 X좌표와 색을 반환
            kGetRandomXY( &iX1, &iY1 );
            kGetRandomXY( &iX2, &iY2 );
            stColor1 = kGetRandomColor();
            
            // 선 그리기
            kDrawLine( iX1, iY1, iX2, iY2, stColor1 );
        }

        // 사각형 그리기
        for( i = 0 ; i < 20 ; i++ )
        {
            // 임의의 X좌표와 색을 반환
            kGetRandomXY( &iX1, &iY1 );
            kGetRandomXY( &iX2, &iY2 );
            stColor1 = kGetRandomColor();

            // 사각형 그리기
            kDrawRect( iX1, iY1, iX2, iY2, stColor1, kRandom() % 2 );
        }
        
        // 원 그리기
        for( i = 0 ; i < 100 ; i++ )
        {
            // 임의의 X좌표와 색을 반환
            kGetRandomXY( &iX1, &iY1 );
            stColor1 = kGetRandomColor();

            // 원 그리기
            kDrawCircle( iX1, iY1, ABS( kRandom() % 50 + 1 ), stColor1, kRandom() % 2 );
        }
        
        // 텍스트 표시
        for( i = 0 ; i < 100 ; i++ )
        {
            // 임의의 X좌표와 색을 반환
            kGetRandomXY( &iX1, &iY1 );
            stColor1 = kGetRandomColor();
            stColor2 = kGetRandomColor();
            
            // 텍스트 출력
            kDrawText( iX1, iY1, stColor1, stColor2, vpcString[ 4 ], 
                    kStrLen( vpcString[ 4 ] ) );
        }
    } while( kGetch() != 'q' );
    
    //==========================================================================
    // 윈도우 프로토타입을 출력
    //==========================================================================
    // q 키를 눌러서 빠져 나왔다면 윈도우 프로토타입을 표시함
    while( 1 )
    {
        // 배경을 출력
        kDrawRect(0, 0, 1024, 768, RGB( 232, 255, 232 ), true );

        // 윈도우 프레임을 3개 그림
        for( i = 0 ; i < 3 ; i++ )
        {
            kGetRandomXY( &iX1, &iY1 );
            kDrawWindowFrame( iX1, iY1, 400, 200, "MINT64 OS Test Window" );
        }

        kGetch();
    }
}