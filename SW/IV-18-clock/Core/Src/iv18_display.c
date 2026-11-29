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
// TODO: Create here

// Buffer for SPI communication 
uint8_t Vfd_SPI_buffer[SPI_BUFFER_SIZE];





void Vfd_init(SPI_HandleTypeDef *_hspi, TIM_HandleTypeDef *_htim)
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






void Vfd_update_display(uint8_t _hours, uint8_t _minutes, uint8_t _seconds)
{
  // Buffer static variable to track the current digit
  static digit_n = 0;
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

  if digit_n == 0 {
    output_number = hours_dec;
    ditig_n++;
    else if digit_n == 1 {
    output_number = hours_uni;
    ditig_n++;
    else if digit_n == 2 {
    output_number = IV18_DOT_SIGN;
    ditig_n++;
    else if digit_n == 3 {
    output_number = minutes_dec;
    ditig_n++;
    else if digit_n == 4 {
    output_number = minutes_uni;
    ditig_n++;
    else if digit_n == 5 {
    output_number = IV18_DOT_SIGN;
    ditig_n++;
    else if digit_n == 6 {
    output_number = seconds_dec;
    ditig_n++;
    else if digit_n == 7 {
    output_number = seconds_uni;
    ditig_n++;
    else if digit_n == 8 {
    output_number = IV18_BLANK_SIGN;
    ditig_n = 0;
  }

  // Create the driver output based on the current digit and the output number

  // Compose the SPI buffer
  Vfd_SPI_buffer[0] = (uint8_t) (((driver_2 & 0x0F) << 4) | (driver_1 >> 16));
  Vfd_SPI_buffer[1] = (uint8_t) (driver >> 8);
  Vfd_SPI_buffer[2] = (uint8_t) (driver);

  // Toggle the blanking driver to avoid ghosting
  HAL_GPIO_WritePin(BLANK_EN_GPIO_Port, BLANK_EN_Pin, GPIO_PIN_SET);
  HAL_Delay_Microseconds(10);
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