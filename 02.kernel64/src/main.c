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

// Application Processor를 위한 main함수
void MainForApplicationProcessor(void);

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

    // 유휴 테스크 생성
    kCreateTask(TASK_FLAGS_LOWEST | TASK_FLAGS_THREAD | TASK_FLAGS_SYSTEM | TASK_FLAGS_IDLE, 0, 0,
                (qword)kIdleTask);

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

    // 유휴 태스크를 시스템 스레드로 생성하고 셀을 시작
    //kCreateTask(TASK_FLAGS_LOWEST | TASK_FLAGS_THREAD | TASK_FLAGS_SYSTEM | TASK_FLAGS_IDLE, 0, 0,
    //            (qword)kIdleTask);
    kStartConsoleShell();
}

// Application Processor용 C언어 커널 엔트리 포인트
void MainForApplicationProcessor(void)
{
    qword qwTickCount;

    // GDT 테이블을 설정
    kLoadGDTR(GDTR_STARTADDRESS);

    // TSS 디스크립터를 설정. TSS 세그먼트와 디스크립터를 Application Processor의
    // 수만큼 생성했으므로, APIC ID를 이용하여 TSS 디스크립터를 할당
    kLoadTR(GDT_TSSSEGMENT + (kGetAPICID() * sizeof(GDTENTRY16)));

    // IDT 테이블을 설정
    kLoadIDTR(IDTR_STARTADDRESS);


    // // 현재 코어의 로컬 APIC를 활성화
    // kEnableSoftwareLocalAPIC();

    // // 모든 인터럽트를 수신할 수 있도록 태스크 우선 순위 레지스터를 0으로 설정
    // kSetTaskPriority( 0 );

    // // 로컬 APIC의 로컬 벡터 테이블을 초기화
    // kInitializeLocalVectorTable();

    // // 인터럽트를 활성화
    // kEnableInterrupt();    

    // 대칭 I/O 모드 테스트를 위해 Application Processor가 시작한 후 한번만 출력
    kPrintf( "Application Processor[APIC ID: %d] Is Activated\n",
            kGetAPICID() );

    // 1초마다 한번씩 메시지를 출력
    qwTickCount = kGetTickCount();
    while(1)
    {
        if(kGetTickCount() - qwTickCount > 1000)
        {
            qwTickCount = kGetTickCount();

            // 대칭 I/O 모드 테스트를 위해 Application Processor가 시작한 후 반번만 출력
            // kPrintf("Application Processor[APIC id: %d] Is Activatied\n", kGetAPICID());
        }
    }
}
