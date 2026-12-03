#include <triforce/amuart_private.h>

/* CW emits these deferred definitions in reverse order. */
UartState g_amUart;
u8 g_amUartRxBuffer[0x80];
