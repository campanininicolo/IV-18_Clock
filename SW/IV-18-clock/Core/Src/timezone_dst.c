/**
  ******************************************************************************
  * @file           : timezone_dst.c
  * @brief          : Function to the Timezone DST library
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

#include "timezone_dst.h"





static int is_Leap_Year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}


static int get_Last_Day_Of_Month(int year, int month) {
    static const uint8_t days_per_month[] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };

    if (month < 1 || month > 12) {
        return 0;
    }

    if (month == 2 && is_Leap_Year(year)) {
        return 29;
    }

    return days_per_month[month - 1];
}


static int get_last_Sunday(int year, int month) {
    int lastDay = get_Last_Day_Of_Month(year, month);
    if (month < 3) {
        month += 12;
        year -= 1;
    }
    int K = year % 100;
    int J = year / 100;
    int h = (lastDay + (13 * (month + 1)) / 5 + K + K / 4 + J / 4 + 5 * J) % 7;
    return lastDay - (h + 6) % 7;
}


void Apply_timezone_dst(RTC_TimeTypeDef *timeTypeDef, RTC_DateTypeDef *dateTypeDef) {
    int year = 2000 + dateTypeDef->Year;
    int march_sunday = get_last_Sunday(year, 3);
    int october_sunday = get_last_Sunday(year, 10);
    int month = dateTypeDef->Month;
    int day = dateTypeDef->Date;
    int hour = timeTypeDef->Hours;
    uint8_t dst_effective =
        (month > 3 && month < 10) ||
        (month == 3 && (day > march_sunday ||
                        (day == march_sunday && hour >= 1))) ||
        (month == 10 && (day < october_sunday ||
                         (day == october_sunday && hour < 1)));

    int seconds = timeTypeDef->Hours * 3600 +
                  timeTypeDef->Minutes * 60 +
                  timeTypeDef->Seconds +
                  TIMEZONE_OFFSET_S + dst_effective * DST_OFFSET_S;

    while (seconds >= 86400) {
        seconds -= 86400;
        if (++dateTypeDef->Date > get_Last_Day_Of_Month(year, month)) {
            dateTypeDef->Date = 1;
            if (++dateTypeDef->Month > 12) {
                dateTypeDef->Month = 1;
                dateTypeDef->Year = (dateTypeDef->Year + 1) % 100;
                year++;
            }
        }
        month = dateTypeDef->Month;
    }

    while (seconds < 0) {
        seconds += 86400;
        if (--dateTypeDef->Date < 1) {
            if (--dateTypeDef->Month < 1) {
                dateTypeDef->Month = 12;
                dateTypeDef->Year = (dateTypeDef->Year + 99) % 100;
                year--;
            }
            dateTypeDef->Date = get_Last_Day_Of_Month(year, dateTypeDef->Month);
        }
        month = dateTypeDef->Month;
    }

    timeTypeDef->Hours = seconds / 3600;
    timeTypeDef->Minutes = (seconds % 3600) / 60;
    timeTypeDef->Seconds = seconds % 60;
}
