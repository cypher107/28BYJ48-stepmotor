#include "stm32f10x.h"                  // Device header
void led_init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef GPIOInit_Struct;
	GPIOInit_Struct.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIOInit_Struct.GPIO_Pin=GPIO_Pin_1 | GPIO_Pin_2;
	GPIOInit_Struct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIOInit_Struct);
	GPIO_SetBits(GPIOA,GPIO_Pin_1 | GPIO_Pin_2);
}
void led_1_on()
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_1);
}
void led_2_on()
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_2);
}
void led_1_off()
{
	GPIO_SetBits(GPIOA,GPIO_Pin_1);
}
void led_2_off()
{
	GPIO_SetBits(GPIOA,GPIO_Pin_2);
}
void led1_turn()
{
	if(GPIO_ReadOutputDataBit(GPIOA,GPIO_Pin_1)==0)
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_1);
	}
	if(GPIO_ReadOutputDataBit(GPIOA,GPIO_Pin_1)==1)
	{
		GPIO_SetBits(GPIOA,GPIO_Pin_1);
	}
}
void led2_turn()
{
	if(GPIO_ReadOutputDataBit(GPIOA,GPIO_Pin_2)==0)
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_2);
	}
	if(GPIO_ReadOutputDataBit(GPIOA,GPIO_Pin_2)==1)
	{
		GPIO_SetBits(GPIOA,GPIO_Pin_2);
	}
}