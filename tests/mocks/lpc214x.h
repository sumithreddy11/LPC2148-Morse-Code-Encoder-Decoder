#ifndef TEST_MOCK_LPC214X_H
#define TEST_MOCK_LPC214X_H
/* Host-only syntax/link shim. Not an MCU register map or simulator. */
#define __irq
extern volatile unsigned int PCONP,T0TCR,T0CTCR,T0PR,T0MCR,T0IR,T0TC;
extern volatile unsigned int PINSEL0,PINSEL1,IO0DIR,IOSET0,IOCLR0,IO1DIR,IOSET1,IOCLR1;
extern volatile unsigned int U0LSR,U0RBR,U0LCR,U0IER,U0DLM,U0DLL,U0FDR,U0FCR;
extern volatile unsigned int U1LSR,U1THR,U1LCR,U1IER,U1DLM,U1DLL,U1FDR,U1FCR;
extern volatile unsigned int VICIntEnClr,VICIntSelect,VICIntEnable,VICVectCntl0,VICVectAddr;
extern volatile unsigned long VICVectAddr0;
#endif
