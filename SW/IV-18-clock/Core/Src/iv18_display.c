/**
  ******************************************************************************
  * @file           : iv18_display.c
  * @brief          : Function to the IV18 Display
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 Nicolò Campanini.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

#include "iv18_display.h"





// Global SPI handler for Vfd display
SPI_HandleTypeDef *Vfd_hspi;
// Global TIM handler for Vfd display
TIM_HandleTypeDef *Vfd_htim;

// Display map
uint8_t char_map[12] = {0b00111111,   // 0 numeral
                        0b00000110,   // 1 numeral
                        0b01011011,   // 2 numeral
                        0b01001111,   // 3 numeral
                        0b01100110,   // 4 numeral
                        0b01101101,   // 5 numeral
                        0b01111101,   // 6 numeral
                        0b00000111,   // 7 numeral
                        0b01111111,   // 8 numeral
                        0b01101111,   // 9 numeral
                        0b01000000,   // Minus sign (entry 11)
                        0b00000000    // Blank sign (entry 12)
};

// Buffer for SPI communication 
uint8_t Vfd_SPI_buffer[SPI_BUFFER_SIZE];





void IV18_init(SPI_HandleTypeDef *_hspi, TIM_HandleTypeDef *_htim)
{
  // Save the SPI handler
  Vfd_hspi = _hspi;

  // Set Latch to default state
  HAL_GPIO_WritePin(LATCH_EN_GPIO_Port, LATCH_EN_Pin, GPIO_PIN_RESET);
  // Set Blanking to default state
  HAL_GPIO_WritePin(BLANK_EN_GPIO_Port, BLANK_EN_Pin, GPIO_PIN_SET);
  // Init SPI buffer at zero
  for (uint8_t i = 0; i < SPI_BUFFER_SIZE; i++) {
    Vfd_SPI_buffer[i] = 0;
  }
}






void IV18_update_display(uint8_t _hours, uint8_t _minutes, uint8_t _seconds)
{
  // Buffer static variable to track the current digit
  static uint8_t digit_n = 0;
  // Buffer variables for the driver
  uint32_t driver = 0;
  // Buffer variable for output number
  uint8_t numeral = IV18_DOT_SIGN;    // Dot sign

  // Clamp values
  if (_hours > 99)
    _hours = 99;

  if (_minutes > 99)
	  _minutes = 99;

  if (_seconds > 99)
	  _seconds = 99;

  uint8_t hours_dec = _hours / 10;
  uint8_t hours_uni = _hours - (hours_dec * 10);

  uint8_t minutes_dec = _minutes / 10;
  uint8_t minutes_uni = _minutes - (minutes_dec * 10);

  uint8_t seconds_dec = _seconds / 10;
  uint8_t seconds_uni = _seconds - (seconds_dec * 10);

  if (digit_n == 0) {
    numeral = char_map[hours_dec];
    digit_n++;
  } else if (digit_n == 1) {
    numeral = char_map[hours_uni];
    digit_n++;
  } else if (digit_n == 2) {
    numeral = char_map[IV18_DOT_SIGN];  // Dot sign
    digit_n++;
  } else if (digit_n == 3) {
    numeral = char_map[minutes_dec];
    digit_n++;
  } else if (digit_n == 4) {
    numeral = char_map[minutes_uni];
    digit_n++;
  } else if (digit_n == 5) {
    numeral = char_map[IV18_DOT_SIGN];
    digit_n++;
  } else if (digit_n == 6) {
    numeral = char_map[seconds_dec];
    digit_n++;
  } else if (digit_n == 7) {
    numeral = char_map[seconds_uni];
    digit_n++;
  } else if (digit_n == 8) {
    numeral = char_map[IV18_BLANK_SIGN];
    digit_n = 0;
  }

  // Create the driver output based on the current digit and the output number
  driver = (uint32_t) numeral & 0xFF;
  driver |= ((uint32_t) 0x1) << (digit_n + 11);
  driver &= 0x000FFFFF;


  // Compose the SPI buffer

  Vfd_SPI_buffer[0] = (uint8_t) (driver >> 16);
  Vfd_SPI_buffer[1] = (uint8_t) (driver >> 8);
  Vfd_SPI_buffer[2] = (uint8_t) driver;

  // Toggle the blanking driver to avoid ghosting
  HAL_GPIO_WritePin(BLANK_EN_GPIO_Port, BLANK_EN_Pin, GPIO_PIN_SET);
  // Send data to screen
  HAL_SPI_Transmit_IT(Vfd_hspi, Vfd_SPI_buffer, SPI_BUFFER_SIZE);
}





void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
	if (hspi == Vfd_hspi) {
    // Toggle the Latch pin (multiple times to have correct timing)
		HAL_GPIO_WritePin(LATCH_EN_GPIO_Port, LATCH_EN_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(LATCH_EN_GPIO_Port, LATCH_EN_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(LATCH_EN_GPIO_Port, LATCH_EN_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(LATCH_EN_GPIO_Port, LATCH_EN_Pin, GPIO_PIN_RESET);
        // Set the BLANK_EN pin to low
        HAL_GPIO_WritePin(BLANK_EN_GPIO_Port, BLANK_EN_Pin, GPIO_PIN_RESET);
	}
}