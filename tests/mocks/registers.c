#include "lpc214x.h"
volatile unsigned int PCONP,T0TCR,T0CTCR,T0PR,T0MCR,T0IR,T0TC;
volatile unsigned int PINSEL0,PINSEL1,IO0DIR,IOSET0,IOCLR0,IO1DIR,IOSET1,IOCLR1;
volatile unsigned int U0LSR,U0RBR,U0LCR,U0IER,U0DLM,U0DLL,U0FDR,U0FCR;
volatile unsigned int U1LSR,U1THR,U1LCR,U1IER,U1DLM,U1DLL,U1FDR,U1FCR;
volatile unsigned int VICIntEnClr,VICIntSelect,VICIntEnable,VICVectCntl0,VICVectAddr;
volatile unsigned long VICVectAddr0;
