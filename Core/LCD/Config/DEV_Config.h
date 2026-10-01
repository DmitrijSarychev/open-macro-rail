/*****************************************************************************
* | File      	:   DEV_Config.h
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
#ifndef _DEV_CONFIG_H_
#define _DEV_CONFIG_H_

//#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "spi.h"
#include "tim.h"
#include "Config/Debug.h"
#include "main.h"

#define STEP_DISTANCE 0.0003125f
#define ENCODER_DEFAULT 100
#define PWM_PERIOD_DEFAULT 20000
#define PWM_PERIOD_MIN 6800
#define PWM_PULSE_TO_FULL_SPEED 500 //Valid for current timer 1 and timer 5 period settings. If either changes, this needs to be calculated anew.

#define DEBOUNCE_TIME_MS 100
#define MOVE_TIME_MS 3000
#define EXP_TIME_MS 3000
#define STEPS_PER_MM 3200

#define UBYTE   uint8_t
#define UWORD   uint16_t
#define UDOUBLE uint32_t

/**
 * GPIO config
**/
#define DEV_RST_PIN     LCD_RST_GPIO_Port,LCD_RST_Pin		//PB2
#define DEV_DC_PIN      LCD_DC_GPIO_Port,LCD_DC_Pin			//PB1
#define DEV_CS_PIN		LCD_CS_GPIO_Port,LCD_CS_Pin			//PB0
#define DEV_BL_PIN		TIM3->CCR1 							//PB4

/**
 * GPIO read and write
**/
#define DEV_Digital_Write(_pin, _value) HAL_GPIO_WritePin(_pin, _value == 0? GPIO_PIN_RESET:GPIO_PIN_SET)
#define DEV_Digital_Read(_pin) HAL_GPIO_ReadPin(_pin)

/**
 * SPI
**/
#define DEV_SPI_WRITE(_dat)  DEV_SPI_WRite(_dat);


/**
 * delay x ms
**/
#define DEV_Delay_ms(__xms) HAL_Delay(__xms)

/**
 * PWM_BL
**/

#define DEV_Set_PWM(_Value)     DEV_BL_PIN= _Value

/*-----------------------------------------------------------------------------*/
typedef struct
{
	uint16_t value;
	uint16_t previous_value;

}DEV_Encoder_t;

typedef struct
{
	bool running;
	bool paused;
	bool accelerate;
	float position;
	float beginning;
	float endpoint;
	int8_t direction;
	int32_t steps_per_mm;
	int32_t step_count;
	int32_t step_progress;
	uint16_t photo_count;
	uint16_t photo_progress;
	uint8_t menu_pointer;
	uint8_t jog_speed;
	uint32_t move_delay;
	uint32_t exp_delay;
	uint16_t debounce_delay;

}Dev_Camera_t;

typedef enum
{
	MAIN_MENU = 0,
	MANUAL_MENU,
	AUTO_MENU,
	SETTINGS_MENU,
	PROCESS_MENU,

}Dev_Menu_e;

typedef enum
{
	BEGINNING = 0,
	ENDPOINT,
	PHOTO_COUNT,
	START,
	ABORT
}Dev_Auto_menu;

typedef enum
{
	NOTHING = 0,
	MOVE_DELAY,
	EXP_DELAY,
	STEPS_MM,
	DEBOUNCE_DELAY
}Dev_Settings_menu;

typedef enum
{
	JOG_10MM = 1,
	JOG_1MM,
	JOG_100UM,
	JOG_10UM,
	JOG_1UM,
	JOG_100NM,
	JOG_25NM,

}Dev_JogStep_e;

extern DEV_Encoder_t encoder;
extern Dev_Camera_t hcamera;
extern Dev_Menu_e menu_select;
extern Dev_Auto_menu auto_select;
extern Dev_Settings_menu settings_select;
extern Dev_JogStep_e jog_step;
/*-----------------------------------------------------------------------------*/

void DEV_SPI_WRite(uint8_t data);
int DEV_Module_Init(void);
void DEV_Module_Exit(void);
void DEV_JogConfig(void);
void DEV_StartPWM(void);
void DEV_StopPWM(void);
void DEV_Auto_Process(void);

#endif
