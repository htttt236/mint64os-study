[bits 16]

SECTION .text

start:
    mov ax, 0x1000
    mov ds, ax
    mov es, ax

    ; Application Processor 이면 아래 과정을 모두 건너뛰고 보호 모드 커널로 이동
    mov ax, 0x0000
    mov es, ax
    
    cmp byte [es:0x7c09], 0x00
    je switch_to_pm

    ; A20 게이트 활성화
    mov ax, 0x2401
    int 0x15

    jnc switch_to_pm

    ; 에러 발생 시, 시스템 컨트롤 포트로 전환 시도
    in al, 0x92
    or al, 0x02
    and al, 0xfe
    out 0x92, al

switch_to_pm:
    cli
    lgdt [gdt_descriptor - $$ + 0x10000]
    mov eax, cr0
    or eax, 0x1
    mov cr0, eax
    jmp dword CODE_SEG:(init_pm - $$ + 0x10000)


[bits 32]
init_pm:
    mov ax, DATA_SEG
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov ebp, 0xfffc
    mov esp, ebp

    ; Application Processor이면 아래의 과정을 모두 건너뛰고 C언어 커널 엔트리 포인트로 이동
    cmp byte [0x7c09], 0x00
    je .ap_startpoint

    mov ebx, MSG_PM_SUCCESS - $$ + 0x10000
    push 160
    call pm_print
    add esp, 4

.ap_startpoint:
    extern main
    call main

    jmp $

%include "gdt.inc"
%include "gdt_seg.inc"
%include "32bit_print.inc"

MSG_PM_SUCCESS db "Landed in 32-bit Protected Mode", 0