#include "delay.h"

#define  DWT_CYCCNT  *(volatile unsigned int *)0xE0001004
#define  DWT_CR      *(volatile unsigned int *)0xE0001000
#define  DEM_CR      *(volatile unsigned int *)0xE000EDFC
#define  DBGMCU_CR   *(volatile unsigned int *)0xE0042004

#define  DEM_CR_TRCENA               (1 << 24)
#define  DWT_CR_CYCCNTENA            (1 <<  0)

void delay_init(void){
	DEM_CR         |= (unsigned int)DEM_CR_TRCENA;   /* Enable Cortex-M4's DWT CYCCNT reg.  */
	DWT_CYCCNT      = (unsigned int)0u;
	DWT_CR         |= (unsigned int)DWT_CR_CYCCNTENA;
}

// 重新定义HAL_Delay
void HAL_Delay(uint32_t nms){
	delay_ms(nms);
}

void delay_ms(uint32_t nms)
{
    delay_us(1000*nms);
}

// 误差较大 最小都是2-3us
void delay_us(uint32_t nus)
{
	uint32_t tCnt, tDelayCnt;
	uint32_t tStart;
		
	tStart = DWT_CYCCNT;                                     
	tCnt = 0;
	tDelayCnt = nus * (SystemCoreClock / 1000000);		      

	while(tCnt < tDelayCnt)
	{
		tCnt = DWT_CYCCNT - tStart; 
	}
}