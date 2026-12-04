#include "uart.h"

#include "ch32fun.h"

#ifndef UART_BAUD_RATE
#define UART_BAUD_RATE 115200UL
#endif

static void uart_write_byte(char byte)
{
	while((USART1->STATR & USART_STATR_TXE) == 0)
		;
	USART1->DATAR = (uint8_t)byte;
}

void uart_init(void)
{
	RCC->APB2PCENR |= RCC_APB2Periph_GPIOD | RCC_APB2Periph_USART1;

	funPinMode(PD5, GPIO_CFGLR_OUT_10Mhz_AF_PP);
	funPinMode(PD6, GPIO_CFGLR_IN_FLOAT);

	USART1->CTLR1 = 0;
	USART1->CTLR2 = USART_StopBits_1;
	USART1->CTLR3 = USART_HardwareFlowControl_None;
	USART1->BRR = (FUNCONF_SYSTEM_CORE_CLOCK + UART_BAUD_RATE / 2) / UART_BAUD_RATE;
	USART1->CTLR1 = USART_Mode_Tx | USART_Mode_Rx | USART_CTLR1_UE;
}

int uart_read_char(void)
{
	while((USART1->STATR & USART_STATR_RXNE) == 0)
		;
	return (int)(USART1->DATAR & 0xffu);
}

int input(char *buffer, size_t capacity)
{
	if(buffer == NULL || capacity == 0)
		return -1;

	static int discard_lf;
	size_t length = 0;
	buffer[0] = '\0';

	for(;;)
	{
		char byte = (char)uart_read_char();
		if(discard_lf)
		{
			discard_lf = 0;
			if(byte == '\n')
				continue;
		}

		if(byte == '\r' || byte == '\n')
		{
			discard_lf = byte == '\r';
			uart_write_byte('\r');
			uart_write_byte('\n');
			buffer[length] = '\0';
			return (int)length;
		}

		if(byte == '\b' || byte == 0x7f)
		{
			if(length > 0)
			{
				length--;
				buffer[length] = '\0';
				uart_write_byte('\b');
				uart_write_byte(' ');
				uart_write_byte('\b');
			}
			continue;
		}

		if(length + 1 < capacity)
		{
			buffer[length++] = byte;
			buffer[length] = '\0';
			uart_write_byte(byte);
		}
	}
}

int _write(int fd, const char *buffer, int size)
{
	(void)fd;
	if(size < 0 || (buffer == NULL && size != 0))
		return -1;

	for(int i = 0; i < size; i++)
		uart_write_byte(buffer[i]);
	return size;
}