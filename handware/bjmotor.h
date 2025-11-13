#ifndef __MOTOR_H 
#define __MOTOR_H
void Motor_GPIO_Init(void);
void TIM2_Init(void);
void SetMotorStep(uint8_t step);
void Stepper_Run(int32_t steps, uint8_t dir);
void RCC_Configuration(void);
extern uint8_t stepSequence[];
#endif