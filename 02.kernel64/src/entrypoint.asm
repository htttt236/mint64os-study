extern main

; APIC ID 레지스터의 어드레스와 깨어난 코어의 개수
extern g_qwAPICIDAddress, g_iWakeUpApplicationProcessorCount

start:
    mov ax, DATA_SEG_IA_32e
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov ss, ax
    mov rsp, 0x6ffff8
    mov rbp, 0x6ffff8

    ; 부트 로더 영역의 Bootstrap Processor 플래그를 확인하여, Bootstrap Processor이면
    ; 바로 main 함수로 이동
    cmp byte [0x7c09], 0x01
    je .bsp_startpoint

    ; 스택의 꼭대기(Top)는 APIC ID를 이용해서 0x700000 이하로 이동
    ; 최대 16개 코어까지 지원 가능하므로 스택 영역인 1M를 16으로 나눈 값인 
    ; 64Kbyte(0x10000)만큼씩 아래로 이동하면서 설정 
    ; 로컬 APIC의 APIC ID 레지스터에서 ID를 추출. ID는 Bit 24~31에 위치함
    mov rax, 0
    mov rbx, qword [g_qwAPICIDAddress]
    mov eax, dword [rbx]
    shr rax, 24     ; 비트 24~31에 존재하는 APIC ID를 시프트 시켜서 비트 0~7로 이동

    ; 추출한 APIC ID에 64Kbyte(0x10000)을 곱하여 스택의 꼭대기를 이동시킬 거리를 계산
    mov rbx, 0x10000       ; RBX 레지스터에 스택의 크기(64Kbyte)를 저장
    mul rbx                ; RAX 레지스터에 저장된 APIC ID와 RBX 레지스터의 스택 값을 곱함

    sub rsp, rax   ; RSP와 RBP 레지스터에서 RAX 레지스터에 저장된 값(스택의 꼭대기를
    sub rbp, rax   ; 이동시킬 거리)을 빼서 각 코어 별 스택을 할당해줌

    ; 깨어난 Application Processor 수를 1 증가시킴. lock 명령어를 사용하여 변수에
    ; 배타적(Exclusive) 접근이 가능하도록 함
    lock inc dword [g_iWakeUpApplicationProcessorCount]

.bsp_startpoint:
    call main

    jmp $

%include "gdt_seg.inc"