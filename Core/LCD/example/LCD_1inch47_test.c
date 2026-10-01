#include "image/image.h"
#include "example/LCD_Test.h"
#include "LCD_1in47.h"
#include "Config/DEV_Config.h"
#include <stdarg.h>



uint16_t quarter_frame[LCD_1IN47_HEIGHT/4][LCD_1IN47_WIDTH];

void LCD_Update()
{

	Paint_NewImage(LCD_1IN47_WIDTH,LCD_1IN47_HEIGHT, 0, WHITE);
	Paint_SetRotate(0);

	switch(menu_select)
	{
		case MAIN_MENU:
			if(hcamera.menu_pointer > MAIN_MENU_MAX_ELEMENTS)
				hcamera.menu_pointer = MAIN_MENU_MAX_ELEMENTS;

			memset(&quarter_frame[0][0], 0, QFRAME);
			Sprintf_DrawString_EN(0, 0, &Font20, BLACK, WHITE, "Witam, Panie Areczku");
			Sprintf_DrawString_EN(0, 20, &Font20, BLACK, (hcamera.menu_pointer == 1 ? RED : WHITE), "Tryb reczny");
			LCD_1IN47_Display(0, 0, &quarter_frame[0][0]);

			memset(&quarter_frame[0][0], 0, QFRAME);
			Sprintf_DrawString_EN(0, 0, &Font20, BLACK, (hcamera.menu_pointer == 2 ? RED : WHITE), "Tryb AUTO");
			Sprintf_DrawString_EN(0, 20, &Font20, BLACK, (hcamera.menu_pointer == 3 ? RED : WHITE), "Ustawienia");
			LCD_1IN47_Display(0, 43, &quarter_frame[0][0]);

			memset(&quarter_frame[0][0], 0, QFRAME);
			//Sprintf_DrawString_EN(0, 0, &Font20, WHITE, BLACK, "Tu o");
			//Sprintf_DrawString_EN(0, 20, &Font20, BLACK, WHITE, "Na tym");
			LCD_1IN47_Display(0, 86, &quarter_frame[0][0]);

			memset(&quarter_frame[0][0], 0, QFRAME);
			//Sprintf_DrawString_EN(0, 0, &Font20, BLACK, WHITE, "Zalaczonym");
			//Sprintf_DrawString_EN(0, 20, &Font20, BLACK, WHITE, "obrazku. Enkoder: %d", encoder.value);
			LCD_1IN47_Display(0, 129, &quarter_frame[0][0]);

			break; //MAIN_MENU

		case MANUAL_MENU:
			if(hcamera.menu_pointer > MAX_JOG_STEPS)
				hcamera.menu_pointer = MAX_JOG_STEPS;
			jog_step = hcamera.menu_pointer;

			memset(&quarter_frame[0][0], 0, QFRAME);
			Sprintf_DrawString_EN(0, 0, &Font20, BLACK, WHITE, "Krok    Tryb reczny");
			Sprintf_DrawString_EN(0, 20, &Font20, BLACK, (hcamera.menu_pointer == 1 ? RED : WHITE), "10mm");
			LCD_1IN47_Display(0, 0, &quarter_frame[0][0]);

			memset(&quarter_frame[0][0], 0, QFRAME);
			Sprintf_DrawString_EN(0, 0, &Font20, BLACK, (hcamera.menu_pointer == 2 ? RED : WHITE), "1mm");
			Sprintf_DrawString_EN(100, 0, &Font20, BLACK, WHITE, "Pozycja:");
			Sprintf_DrawString_EN(0, 20, &Font20, BLACK, (hcamera.menu_pointer == 3 ? RED : WHITE), "100um");
			Sprintf_DrawString_EN(100, 20, &Font20, BLACK, WHITE, "%.6f", hcamera.position);
			LCD_1IN47_Display(0, 43, &quarter_frame[0][0]);

			memset(&quarter_frame[0][0], 0, QFRAME);
			Sprintf_DrawString_EN(0, 0, &Font20, WHITE, (hcamera.menu_pointer == 4 ? RED : WHITE), "10um");
			Sprintf_DrawString_EN(0, 20, &Font20, BLACK, (hcamera.menu_pointer == 5 ? RED : WHITE), "1um");
			LCD_1IN47_Display(0, 86, &quarter_frame[0][0]);

			memset(&quarter_frame[0][0], 0, QFRAME);
			Sprintf_DrawString_EN(0, 0, &Font20, BLACK, (hcamera.menu_pointer == 6 ? RED : WHITE), "0.3125um");
			Sprintf_DrawString_EN(0, 20, &Font20, BLACK, (hcamera.menu_pointer == 6 ? RED : WHITE), "(1 krok)");
			LCD_1IN47_Display(0, 129, &quarter_frame[0][0]);
			break;//MANUAL_MENU

		case AUTO_MENU:
			if(hcamera.menu_pointer > MAX_JOG_STEPS)
				hcamera.menu_pointer = MAX_JOG_STEPS;
			jog_step = hcamera.menu_pointer;

			memset(&quarter_frame[0][0], 0, QFRAME);
			Sprintf_DrawString_EN(0, 0, &Font20, BLACK, WHITE, "Krok    Tryb AUTO");
			Sprintf_DrawString_EN(0, 20, &Font20, BLACK, (hcamera.menu_pointer == 1 ? RED : WHITE), "10mm");
			LCD_1IN47_Display(0, 0, &quarter_frame[0][0]);

			memset(&quarter_frame[0][0], 0, QFRAME);
			Sprintf_DrawString_EN(0, 0, &Font20, BLACK, (hcamera.menu_pointer == 2 ? RED : WHITE), "1mm");
			switch(auto_select)
			{
				case BEGINNING:
					Sprintf_DrawString_EN(100, 0, &Font20, BLACK, RED, "Poczatek:");
					Sprintf_DrawString_EN(100, 20, &Font20, BLACK, WHITE, "%.6f", hcamera.position);
					break;//BEGINNING

				case ENDPOINT:
					Sprintf_DrawString_EN(100, 0, &Font20, BLACK, RED, "Koniec:");
					Sprintf_DrawString_EN(100, 20, &Font20, BLACK, WHITE, "%.6f", hcamera.position);
					break;//ENDPOINT

				case PHOTO_COUNT:
					Sprintf_DrawString_EN(100, 0, &Font20, BLACK, RED, "Ile zdjec?:");
					Sprintf_DrawString_EN(100, 20, &Font20, BLACK, WHITE, "%d", hcamera.photo_count);
					break;//PHOTO_COUNT

				case START:
					Sprintf_DrawString_EN(100, 0, &Font20, BLACK, GREEN, "Start?:");
					break;//START

				case ABORT:
					Sprintf_DrawString_EN(100, 0, &Font20, BLACK, RED, "Przerwij?:");
					Sprintf_DrawString_EN(100, 20, &Font20, BLACK, WHITE, "%d/%d", hcamera.photo_progress,  hcamera.photo_count);
					break;//ABORT
			}
			Sprintf_DrawString_EN(0, 20, &Font20, BLACK, (hcamera.menu_pointer == 3 ? RED : WHITE), "100um");
			LCD_1IN47_Display(0, 43, &quarter_frame[0][0]);

			memset(&quarter_frame[0][0], 0, QFRAME);
			Sprintf_DrawString_EN(0, 0, &Font20, WHITE, (hcamera.menu_pointer == 4 ? RED : WHITE), "10um");
			Sprintf_DrawString_EN(0, 20, &Font20, BLACK, (hcamera.menu_pointer == 5 ? RED : WHITE), "1um");
			LCD_1IN47_Display(0, 86, &quarter_frame[0][0]);

			memset(&quarter_frame[0][0], 0, QFRAME);
			Sprintf_DrawString_EN(0, 0, &Font20, BLACK, (hcamera.menu_pointer == 6 ? RED : WHITE), "0.3125um");
			Sprintf_DrawString_EN(0, 20, &Font20, BLACK, (hcamera.menu_pointer == 6 ? RED : WHITE), "(1 krok)");
			LCD_1IN47_Display(0, 129, &quarter_frame[0][0]);
			break;//AUTO_MENU

		case SETTINGS_MENU:
			if(hcamera.menu_pointer > SETTINGS_MENU_MAX_ELEMENTS)
				hcamera.menu_pointer = SETTINGS_MENU_MAX_ELEMENTS;

			memset(&quarter_frame[0][0], 0, QFRAME);
			Sprintf_DrawString_EN(0, 0, &Font20, BLACK, (hcamera.menu_pointer == 1 ? RED : WHITE), "Czas posowu (ms)");
			Sprintf_DrawString_EN(0, 20, &Font20, BLACK, (hcamera.menu_pointer == 2 ? RED : WHITE), "Czas ekspozycji (ms)");
			LCD_1IN47_Display(0, 0, &quarter_frame[0][0]);

			memset(&quarter_frame[0][0], 0, QFRAME);
			Sprintf_DrawString_EN(0, 0, &Font20, BLACK, (hcamera.menu_pointer == 3 ? RED : WHITE), "Kroki/mm");
			Sprintf_DrawString_EN(0, 20, &Font20, BLACK, (hcamera.menu_pointer == 4 ? RED : WHITE), "Czas debounce (ms)");
			LCD_1IN47_Display(0, 43, &quarter_frame[0][0]);

			memset(&quarter_frame[0][0], 0, QFRAME);
			switch(settings_select)
			{
				case NOTHING:
					break;//NOTHING
				case MOVE_DELAY:
					Sprintf_DrawString_EN(100, 20, &Font20, BLACK, WHITE, "%d", hcamera.move_delay);
					break;//MOVE_DELAY
				case EXP_DELAY:
					Sprintf_DrawString_EN(100, 20, &Font20, BLACK, WHITE, "%d", hcamera.exp_delay);
					break;//EXP_DELAY
				case STEPS_MM:
					Sprintf_DrawString_EN(100, 20, &Font20, BLACK, WHITE, "%d", hcamera.steps_per_mm);
					break;//STEPS_MM
				case DEBOUNCE_DELAY:
					Sprintf_DrawString_EN(100, 20, &Font20, BLACK, WHITE, "%d", hcamera.debounce_delay);
					break;//DEBOUNCE_DELAY
			}
			LCD_1IN47_Display(0, 86, &quarter_frame[0][0]);

			memset(&quarter_frame[0][0], 0, QFRAME);

			LCD_1IN47_Display(0, 129, &quarter_frame[0][0]);
			break;//SETTINGS_MENU

		case PROCESS_MENU:

			break;//PROCESS_MENU
	}
}

