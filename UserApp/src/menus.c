/*---------------------------------------------------------------------------*
 * menus.c                                                               *
 * Copyright (C) 2025 Jacques Pelletier                                     *
 *                                                                           *
 * This program is free software; you can redistribute it and *or            *
 * modify it under the terms of the GNU General Public License               *
 * as published by the Free Software Foundation; either version 2            *
 * of the License, or (at your option) any later version.                    *
 *                                                                           *
 * This program is distributed in the hope that it will be useful,           *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of            *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the             *
 * GNU General Public License for more details.                              *
 *                                                                           *
 * You should have received a copy of the GNU General Public License         *
 * along with this program; if not, write to the Free Software Foundation,   *
 * Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.           *
 *---------------------------------------------------------------------------*/
#include <target_probe.h>

void mainMenu(void)
{
	uint16_t port[6];

	//Turns on software flow control
	Uart_sendstring("\021\033[2J\033[?25lGeneric Alien Probe\r\n\n");

	AnsiSaveCursorPosition();

	do
	{
		AnsiRestoreCursorPosition();

		// Read ports
		port[0] = GPIOB->IDR;
		port[1] = GPIOC->IDR;
		port[2] = GPIOD->IDR;
		port[3] = GPIOE->IDR;
		port[4] = GPIOF->IDR;
		port[5] = GPIOG->IDR;

		serial_printf("PB: \033[44m%04X\033[m, PC: \033[44m%04X\033[m, PD: \033[44m%04X\033[m, PE: \033[44m%04X\033[m, PF: \033[44m%04X\033[m, PG: \033[44m%04X\033[m\r\n\n",
				port[0],port[1],port[2],port[3],port[4],port[5]);

		Uart_sendstring("PB: FEDC BA98 7654 3210 PC: FEDC BA98 7654 3210 PD: FEDC BA98 7654 3210\r\n    \033[44m");
		SerialPutBinaryWord(port[0]);
		Uart_sendstring("     ");
		SerialPutBinaryWord(port[1]);
		Uart_sendstring("     ");
		SerialPutBinaryWord(port[2]);
		Uart_sendstring("\033[m     \r\n\n");

		Uart_sendstring("PE: FEDC BA98 7654 3210 PF: FEDC BA98 7654 3210 PG: FEDC BA98 7654 3210\r\n    \033[44m");
		SerialPutBinaryWord(port[3]);
		Uart_sendstring("     ");
		SerialPutBinaryWord(port[4]);
		Uart_sendstring("     ");
		SerialPutBinaryWord(port[5]);
		Uart_sendstring("\033[m     \r\n\n");

		HAL_Delay(300);
	} while (true);
}
