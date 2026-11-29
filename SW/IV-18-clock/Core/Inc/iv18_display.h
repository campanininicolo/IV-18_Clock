/**
  ******************************************************************************
  * @file           : iv18_display.h
  * @brief          : Header for iv18_display.c file.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __IV18_DISPLAY_H
#define __IV18_DISPLAY_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "time.h"


/* Types ---------------------------------------------------------------------*/
#define SPI_BUFFER_SIZE 3
#define IV18_DOT_SIGN 0xA
#define IV18_BLANK_SIGN 0xB





/* Functions -----------------------------------------------------------------*/
void IV18_init(SPI_HandleTypeDef *_hspi, TIM_HandleTypeDef *_htim);
void IV18_update_display(uint8_t _hours, uint8_t _minutes, uint8_t _seconds);





#endif