#ifndef ADVENT_UART_H
#define ADVENT_UART_H

#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Call after SystemInit() before using the UART functions or printf(). */
void uart_init(void);
/* Blocks until one byte is received. */
int uart_read_char(void);
int input(char *buffer, size_t capacity);

#ifdef __cplusplus
}
#endif

#endif