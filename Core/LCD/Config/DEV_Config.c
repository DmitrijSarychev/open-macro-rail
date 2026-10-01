/*****************************************************************************
* | File      	:   DEV_Config.c
* | Author      :   Waveshare team
* | Function    :   Hardware underlying interface
* | Info        :
*                Used to shield the underlying layers of each master 
*                and enhance portability
*----------------
* |	This version:   V1.0
* | Date        :   2018-11-22
* | Info        :

# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documnetation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to  whom the Software is
# furished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS OR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
#
******************************************************************************/
#include "Config/DEV_Config.h"
#include "example/LCD_Test.h"

/********************************************************************************
function:	Delay function
note:
	Driver_Delay_ms(xms) : Delay x ms
********************************************************************************/
DEV_Encoder_t encoder;
Dev_Menu_e menu_select;
Dev_Auto_menu auto_select;
Dev_Settings_menu settings_select;
Dev_JogStep_e jog_step;
Dev_Camera_t hcamera = {
		.menu_pointer = 1,
		.step_count = 0,
		.steps_per_mm = STEPS_PER_MM,//1/16microstep 200 steps
		.direction = 1,
		.position = 0,
		.accelerate = 1,
		.running = false,
		.photo_count = 0,
		.move_delay = MOVE_TIME_MS,
		.exp_delay = EXP_TIME_MS,
		.debounce_delay = DEBOUNCE_TIME_MS
};

void DEV_delay_ms(uint16_t xms )
{
	HAL_Delay(xms);
}


void DEV_SPI_WRite(uint8_t data)
{
	HAL_SPI_Transmit(&hspi1, (uint8_t *)&data, 1, 500);
}

int DEV_Module_Init(void)
{
    DEV_Digital_Write(DEV_DC_PIN, 1);
    DEV_Digital_Write(DEV_CS_PIN, 1);
    DEV_Digital_Write(DEV_RST_PIN, 1);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
		return 0;
}

void DEV_Module_Exit(void)
{
    DEV_Digital_Write(DEV_DC_PIN, 0);
    DEV_Digital_Write(DEV_CS_PIN, 0);
    //close 
    DEV_Digital_Write(DEV_RST_PIN, 0);
    HAL_TIM_PWM_Stop(&htim3,TIM_CHANNEL_1);
}

void DEV_JogConfig(void)
{
	switch(jog_step)
	{

	case JOG_10MM:
		hcamera.step_count += hcamera.direction * hcamera.steps_per_mm * 10;//Move 10mm
		DEV_StartPWM();
		break;//JOG_10MM
	case JOG_1MM:
		hcamera.step_count += hcamera.direction * hcamera.steps_per_mm;//Move 1mm
		DEV_StartPWM();
		break;//JOG_1MM

	case JOG_100UM:
		hcamera.step_count += hcamera.direction * hcamera.steps_per_mm / 10;//Move 100um
		DEV_StartPWM();
		break;//JOG_100UM

	case JOG_10UM:
		hcamera.step_count += hcamera.direction * hcamera.steps_per_mm / 100;//Move 10um
		DEV_StartPWM();
		break;//JOG_10UM

	case JOG_1UM:
		hcamera.step_count += hcamera.direction * hcamera.steps_per_mm / 1000;//Move 1um
		DEV_StartPWM();
		break;//JOG_1UM
	case JOG_100NM:
		hcamera.step_count += hcamera.direction * 1;//Move 1 step
		DEV_StartPWM();
		break;//JOG_100NM
	case JOG_25NM:
		/*
		 * Not Physically possible, as the driver only INTERPOLATES to 1/256 steps. I got bamboozled.
		 * */
		break;//JOG_25NM
	}
	hcamera.position = hcamera.step_count * STEP_DISTANCE;
}

void DEV_StartPWM(void)
{
	if(hcamera.step_count > hcamera.step_progress)
		HAL_GPIO_WritePin(DIR_GPIO_Port, DIR_Pin, 1);
	else if(hcamera.step_count < hcamera.step_progress)
		HAL_GPIO_WritePin(DIR_GPIO_Port, DIR_Pin, 0);
	if(!hcamera.running)
	{
		HAL_TIM_PWM_Start_IT(&htim1, TIM_CHANNEL_1); //Stopped in PulseFinishCallback PWM interrupt callback
		//HAL_TIM_Base_Start_IT(&htim5);//Acceleration timer
		hcamera.running = true;
	}
}

void DEV_StopPWM(void)
{
	hcamera.running = false;
	HAL_TIM_PWM_Stop_IT(&htim1, TIM_CHANNEL_1);
	HAL_TIM_Base_Stop_IT(&htim5);
	htim1.Instance->ARR = PWM_PERIOD_DEFAULT;
	htim1.Instance->CCR1 = PWM_PERIOD_DEFAULT/2;
}

void DEV_Auto_Process(void)
{
	int32_t steps_per_photo;
	//Go to beginning (wait for position)
	hcamera.step_count = hcamera.beginning * hcamera.steps_per_mm;
	DEV_StartPWM();
	while(hcamera.step_count != hcamera.step_progress)//wait for the motor to reach it's position
	{

	}
	//Get position difference between beginning and end point
	//calculate total step counts
	steps_per_photo = (hcamera.endpoint - hcamera.beginning) * hcamera.steps_per_mm;
	//Divide step counts by photo count
	steps_per_photo /= hcamera.photo_count;
	//turn off acceleration timer, because it may cause issues
	HAL_TIM_Base_Stop_IT(&htim5);
	//FOR loop the divided step counts and take a photo (GPIO Trig) for 20ms and increment photo_progress
	for(hcamera.photo_progress = 1; hcamera.photo_progress <= hcamera.photo_count; hcamera.photo_progress++)
	{
		hcamera.step_count += steps_per_photo;
		DEV_StartPWM();
		HAL_Delay(300);
		while(hcamera.step_count != hcamera.step_progress)//wait for the motor to reach it's position
		{

		}
		HAL_Delay(hcamera.move_delay);
		HAL_GPIO_WritePin(TRIG1_GPIO_Port, TRIG1_Pin, 1);
		//HAL_GPIO_WritePin(TRIG2_GPIO_Port, TRIG2_Pin, 1);
		HAL_Delay(500);
		HAL_GPIO_WritePin(TRIG1_GPIO_Port, TRIG1_Pin, 0);
		//HAL_GPIO_WritePin(TRIG2_GPIO_Port, TRIG2_Pin, 0);
		HAL_Delay(hcamera.exp_delay);
		LCD_Update();
	}
	hcamera.photo_progress = 0;
	hcamera.step_count = hcamera.beginning * hcamera.steps_per_mm;
	hcamera.position = hcamera.step_count * STEP_DISTANCE;
	DEV_StartPWM();
	while(hcamera.step_count != hcamera.step_progress)//wait for the motor to reach it's position
	{

	}
	auto_select = BEGINNING;
	LCD_Update();
	//Abort process when finished
	//Save positions and ask to go again?
}
