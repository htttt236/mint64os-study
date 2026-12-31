vbe:
    ; VBE 기능 번호 0x4f01을 호풀하여 그래픽 모드에 대한 모드 정보 블록을 구함
    mov ax, 0x4f01      ; VBE 기능 번호 0x4f01
    mov cx, 0x117       ; 1024x768 해상도, 16비트 색 모드 지정
    mov bx, 0x07e0
    mov es, bx          ; es에 0x07e0, di에 0x00 설정하여 0x07e0:0000(0x7e00) 어드레스에
    mov di, 0x00        ; 모드 정보 블록을 저장

    int 0x10            ; 인터럽트 서비스 수행
    cmp ax, 0x004f      ; 에러가 발생했다면 vbe_error로 이동
    jne vbe_error

    ret

start_graphic_mode:
    ; VBE 기능 번호 0x4f02를 호출하여 그래픽 모드로 전환
    ; 부트 로더의 그래픽 모드 전환 플래그를 확인하여 1일 때만 그래픽 모드로 전환
    mov ax, 0x4f02      ; VBE 기능 번호 x04f02
    mov bx, 0x4117      ; 1024x768 해상도, 16비트 색 사용하는 선형 프레임 버퍼 모드 지정
                        ; VBE 모드 번호(Bit 0~8) = 0x117,
                        ; 버퍼 모드(Bit 14) = 1(선형 프레임 버퍼 모드)
    int 0x10            ; 인터럽트 서비스 수행
    cmp ax, 0x004f      ; 에러가 발생했다면 vbe_error로 이동
    jne vbe_error

    ret


vbe_error:
    ; 예외 처리
    ; 그래픽 모드 전환이 실패했다는 메시지를 출력
    mov bx, MSG_GRAPHICMODE_FAIL
    push 160
    call print

    jmp $



MSG_GRAPHICMODE_FAIL db 'Change Graphic Mode Fail', 0