#ifndef __CAN_TRANSMIT_H
#define __CAN_TRANSMIT_H

#include "stm32f3xx_hal.h"

/**
 * @brief Sends a data message on the CAN bus.
 * @param tx_buffer Pointer to the data array (up to 8 bytes)
 * @param data_len Length of the buffer (1 to 8)
 * @retval 1 Success
 * @retval 0 Fail
 */
uint8_t can_transmit(uint8_t *tx_buffer, uint8_t data_len);

#endif // __CAN_TRANSMIT_H