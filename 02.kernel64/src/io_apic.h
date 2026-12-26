#ifndef __IO_APIC_H__
#define __IO_APIC_H__

#include "types.h"

// I/O APIC 레지스터 오프셋 관련 매크로
#define IOAPIC_REGISTER_IOREGISTERSELECTOR              0x00
#define IOAPIC_REGISTER_IOWINDOW                        0x10

// 위의 두 레지스터로 접근할 때 사용하는 레지스터의 인덱스
#define IOAPIC_REGISTERINDEX_IOAPICID                   0x00
#define IOAPIC_REGISTERINDEX_IOAPICVERSION              0x01
#define IOAPIC_REGISTERINDEX_IOAPICARBID                0x02
#define IOAPIC_REGISTERINDEX_LOWIOREDIRECTIONTABLE      0x10
#define IOAPIC_REGISTERINDEX_HIGHIOREDIRECTIONTABLE     0x11

// IO 리다이렉션 테이블의 최대 개수
#define IOAPIC_MAXIOREDIRECTIONTABLECOUNT               24

// 인터럽트 마스크(Interrupt Mask) 관련 매크로
#define IOAPIC_INTERRUPT_MASK                           0x01

// 트리거 모드(Trigger Mode) 관련 매크로
#define IOAPIC_TRIGGERMODE_LEVEL                        0x80
#define IOAPIC_TRIGGERMODE_EDGE                         0x00

// 리모트 IRR(Remote IRR) 관련 매크로
#define IOAPIC_REMOTEIRR_EOI                            0x40
#define IOAPIC_REMOTEIRR_ACCEPT                         0x00

// 인터럽트 입력 핀 극성(Interrupt Input Pin Polarity) 관련 매크로
#define IOAPIC_POLARITY_ACTIVELOW                       0x20
#define IOAPIC_POLARITY_ACTIVEHIGH                      0x00

// 전달 상태(Delivery Status) 관련 매크로
#define IOAPIC_DELIFVERYSTATUS_SENDPENDING              0x10
#define IOAPIC_DELIFVERYSTATUS_IDLE                     0x00

// 목적지 모드(Destination Mode) 관련 매크로
#define IOAPIC_DESTINATIONMODE_LOGICALMODE              0x08
#define IOAPIC_DESTINATIONMODE_PHYSICALMODE             0x00

// 전달 모드(Delivery Mode) 관련 매크로
#define IOAPIC_DELIVERYMODE_FIXED                       0x00
#define IOAPIC_DELIVERYMODE_LOWESTPRIORITY              0x01
#define IOAPIC_DELIVERYMODE_SMI                         0x02
#define IOAPIC_DELIVERYMODE_NMI                         0x04
#define IOAPIC_DELIVERYMODE_INIT                        0x05
#define IOAPIC_DELIVERYMODE_EXTINT                      0x07

// IRQ를 I/O APIC의 인터럽트 입력 핀(INTIN)으로 대응시키는 테이블의 최대 크기
#define IOAPIC_MAXIRQTOINTINMAPCOUNT                    16



#pragma pack(push, 1)

// IO 리다이렉션 테이블의 자료구조
typedef struct kIORedirectionTableStruct
{
    // 인터럽트 벡터
    byte bVector;

    // 트리거 모드, 리모트 IRR, 인터럽트 입력 핀 극성, 전달 상태, 목적지 모드,
    // 전달 모드를 담당하는 필드
    byte bFlagsAndDeliveryMode;

    // 인터럽트 마스크
    byte bInterruptMask;

    // 예약된 영역
    byte vbReserved[4];

    // 인터럽트를 전달할 APIC ID
    byte bDestination;
}IOREDIRECTIONTABLE;

#pragma pack(pop)

// I/O APIC를 관리하는 자료구조
typedef struct kIOAPICManagerStruct
{
    // ISA 버스가 연결된 I/O APIC의 메모리 맵 어드레스
    qword qwIOAPICBaseAddressOfISA;

    // IRQ와 I/O APIC의 인터럽트 입력 핀(INTIN)간의 연결 관계를 저장하는 테이블
    byte vbIRQToINTINMap[IOAPIC_MAXIRQTOINTINMAPCOUNT];
}IOAPICMANAGER;



qword kGetIOAPICBaseAddressOfISA();
void kSetIOAPICRedirectionEntry(IOREDIRECTIONTABLE* pstEntry, byte bAPICID,
        byte bInterruptMask, byte bFlagsAndDeliveryMode, byte bVector);
void kReadIOAPICRedirectionTable(int iINTIN, IOREDIRECTIONTABLE* pstEntry);
void kWriteIOAPICRedirectionTable(int iINTIN, IOREDIRECTIONTABLE* pstEntry);
void kMaskAllInterruptInIOAPIC();
void kInitializeIORedirectionTable();
void kPrintIRQToINTINMap();
void kRoutingIRQToAPICID(int iIRQ, byte bAPICID);


#endif /*__IO_APIC_H__*/