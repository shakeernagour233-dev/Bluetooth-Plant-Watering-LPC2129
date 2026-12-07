#ifndef CONFIG_H
#define CONFIG_H

/* Verify these values against your LPC2129 board. */
#define PCLK_HZ        15000000UL
#define UART_BAUD      9600UL

/* Example calibration values: measure your own sensor readings. */
#define DRY_RAW        800U
#define WET_RAW        300U

#define DRY_LIMIT      35U
#define WET_LIMIT      55U

/* Relay output: P0.10. This project assumes an active-LOW relay. */
#define PUMP_PIN       (1UL << 10)

#endif
