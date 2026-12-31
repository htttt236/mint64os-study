[org 0x7c00]
[bits 16]

%ifndef KERNEL_SECTOR_COUNT
    %define KERNEL_SECTOR_COUNT 2
%endif

jmp 0x0000:start

TOTAL_SECTOR_COUNT:    dw MACRO_TOTAL_SECTOR_COUNT
KERNEL32_SECTOR_COUNT: dw MACRO_KERNEL32_SECTOR_COUNT
BOOTSTRAP_PROCESSOR:   db 0x01  ; Bootstrap Processor인지 여부
START_GRAPHIC_MODE:    db 0x01   ; 그래픽 모드로 시작하는지 여부

start:
    xor ax, ax
    mov ds, ax
    mov ss, ax
    mov bp, 0xfffe
    mov sp, bp

    call clear_display
    mov bx, MSG_BOOTLOADER_START
    push 0
    call print
    add sp, 2

    push 80
    call disk_reset

    mov bx, MSG_DISK_LOAD
    call print
    call disk_load

    mov bx, MSG_DISK_LOAD_SUCCESS
    call print
    add sp, 2

    call vbe
    cmp byte [START_GRAPHIC_MODE], 0x00     ; 그래픽 모드 시작하는지 여부 확인
    je jump                                 ; 0x00과 같다면 바로 보호 모드로 전환
    call start_graphic_mode

jump:
    jmp 0x1000:0x0000

%include "print.inc"
%include "disk.inc"
%include "vbe.inc"

MSG_BOOTLOADER_START db "Bootloader Start", 0
MSG_DISK_LOAD db "Disk loading... ", 0
MSG_DISK_LOAD_SUCCESS db "Success", 0

times 510-($-$$) db 0
dw 0xaa55