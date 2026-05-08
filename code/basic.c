#include "basic.h"

uint8_t state_B1;
uint8_t last_state_B1;

uint8_t state_B2;
uint8_t last_state_B2;

uint8_t dir=0;
uint8_t speed=10;


void motor_dir(uint8_t dir)
{
	if(dir)
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);
	}
}

void key_scan()
{
	state_B1=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_10);
	state_B2=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_11);
	
	if(state_B1==1 && last_state_B1==0)
	{
		dir++;
		if(dir==2)
		{
			dir=0;
		}
		motor_dir(dir);
	}
	
	if(state_B2==1 && last_state_B2==0)
	{
		speed+=20;
		if(speed>=90)
		{
			speed=10;
		}
	}
	TIM1->CCR1=speed; 
	last_state_B1=state_B1;
	last_state_B2=state_B2;
	
}