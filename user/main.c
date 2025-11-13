#include "stm32f10x.h"   
#include "Delay.h"
#include "oled.h"
#include "bjmotor.h"
#include "KEY.h"
uint8_t KeyNum;
int main(void) {
    RCC_Configuration();
    Motor_GPIO_Init();
    TIM2_Init();
    Key_Init();
    // 示例：正转512步（约1/8圈）
    Stepper_Run(90, 2);
//    Delay_ms(500);
//    // 示例：反转1024步
//     Stepper_Run(1024, 1);
    
    while(1)
	{
//		Stepper_Run(90, 2);
       KeyNum = get_keynum();
		if (KeyNum == 1)			//按键1按下
		{
			Stepper_Run(90, 2);
		}
		
		if (KeyNum == 2)			//按键2按下
		{
			Stepper_Run(120, 1);
		}
		 
    }
	return 0;
}
