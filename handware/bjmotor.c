#include "stm32f10x.h"

// 步进电机引脚定义
#define MOTOR_PIN_1  GPIO_Pin_4
#define MOTOR_PIN_2  GPIO_Pin_5
#define MOTOR_PIN_3  GPIO_Pin_6
#define MOTOR_PIN_4  GPIO_Pin_7
#define INPUT_PIN_1  GPIO_Pin_1
#define MOTOR_PORT   GPIOA
volatile uint8_t currentStep = 0;  // 当前步序号
volatile int32_t stepCounter = 0;  // 步数累计
volatile int32_t targetSteps = 0;  // 目标步数
volatile uint8_t direction = 0;    // 方向 0:停止 1:正转 2:反转
// 四相八拍步序表（A-B-C-D相序）
const uint8_t stepSequence[] = {
    0x09,  // 1001 (A+D)
    0x08,  // 1000 (A)
    0x0C,  // 1100 (A+B)
    0x04,  // 0100 (B)
    0x06,  // 0110 (B+C)
    0x02,  // 0010 (C)
    0x03,  // 0011 (C+D)
    0x01   // 0001 (D)
};
// GPIO初始化
void Motor_GPIO_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure;
    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    GPIO_InitStructure.GPIO_Pin = MOTOR_PIN_1 | MOTOR_PIN_2 | MOTOR_PIN_3 | MOTOR_PIN_4;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(MOTOR_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = INPUT_PIN_1;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_Init(MOTOR_PORT, &GPIO_InitStructure);
    
    GPIO_ResetBits(MOTOR_PORT, MOTOR_PIN_1 | MOTOR_PIN_2 | MOTOR_PIN_3 | MOTOR_PIN_4);
}

// TIM2初始化（10ms间隔）
void TIM2_Init(void) {
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    
    // 定时器配置：72MHz主频，10ms中断
    TIM_TimeBaseStructure.TIM_Period = 10 - 1;         // 自动重装载值
    TIM_TimeBaseStructure.TIM_Prescaler = 7200 - 1;     // 预分频值
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
    
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
    TIM_Cmd(TIM2, ENABLE);
    
    // 配置中断优先级
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

// 设置电机步进状态
void SetMotorStep(uint8_t step) 
{
    MOTOR_PORT->ODR &= ~(MOTOR_PIN_1 | MOTOR_PIN_2 | MOTOR_PIN_3 | MOTOR_PIN_4); // 清空所有引脚
    MOTOR_PORT->ODR |= ((step & 0x08) ? MOTOR_PIN_1 : 0) |
                       ((step & 0x04) ? MOTOR_PIN_2 : 0) |
                       ((step & 0x02) ? MOTOR_PIN_3 : 0) |
                       ((step & 0x01) ? MOTOR_PIN_4 : 0);
}

uint8_t direction_detect(uint16_t data)
{
	uint8_t dir1;
	if(data <0)
	{
		dir1=2;
	}
	else
	{
		dir1=1;
	}
	return dir1;
}
// 电机控制函数

void Stepper_Run(int32_t angle , uint8_t dir ) // angle
{
	float k;
	int32_t steps;
	k=(float)angle / 360.0f;
	steps = k * 4096;
    direction = dir;
	targetSteps = steps;
}

// 系统时钟初始化
void RCC_Configuration(void) 
{
    SystemInit();
    RCC_DeInit();
    RCC_HSEConfig(RCC_HSE_ON);
    if (RCC_WaitForHSEStartUp() == SUCCESS) 
	{
        RCC_HCLKConfig(RCC_SYSCLK_Div1);
        RCC_PCLK1Config(RCC_HCLK_Div2);
        RCC_PCLK2Config(RCC_HCLK_Div1);
        RCC_PLLConfig(RCC_PLLSource_HSE_Div1, RCC_PLLMul_9);
        RCC_PLLCmd(ENABLE);
        while(RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET);
        RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
        while(RCC_GetSYSCLKSource() != 0x08);
    }
}
// TIM2中断服务函数
void TIM2_IRQHandler(void) {
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET) {
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
        
        if (direction != 0 && targetSteps > 0) 
		{
            // 更新步进
            if (direction == 1) 
			{
                currentStep = (currentStep + 1) % 8;
                stepCounter++;
            } 
			else 
			{
                currentStep = (currentStep == 0) ? 7 : (currentStep - 1);
                stepCounter--;
            }
            
            SetMotorStep(stepSequence[currentStep]);
            targetSteps--;
            
            if (targetSteps == 0) {
                direction = 0;  // 停止
                SetMotorStep(0x00); // 断电
            }
        }
    }
}