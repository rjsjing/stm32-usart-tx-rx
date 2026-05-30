#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "SERIAL.h"

//uint8_t Serial_ReceiveByte(void);

uint8_t RXData;

int main(void)
{
	OLED_Init();
	Serial_Init();
	OLED_ShowString(1,1,"RXData:");
	OLED_ShowString(2,1,"qqqq");
	
	// 查询方式 接收一个字节
    // 一直循环查询，直到收到数据（RXNE标志置1）
    //while(USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == RESET);

    // 读取数据读取DR寄存器
    //return USART_ReceiveData(USART1);

	
	while (1)
	{
		if(Serial_GetRxFlag() == 1)
		{
			RXData = Serial_GetRxData();
			Serial_SendByte(RXData);
			OLED_ShowNum(1,8,RXData,2);
		}
	}
}




