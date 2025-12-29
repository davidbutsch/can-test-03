#include "can_transmit.h"
#include "can.h"
#include "stm32f3xx_hal_can.h"

extern CAN_HandleTypeDef hcan;

static CAN_TxHeaderTypeDef tx_header;
static uint32_t tx_mailbox;

uint8_t can_transmit(uint8_t *tx_buffer, uint8_t data_len) {
  // Configure header
  tx_header.StdId = 0x321; // Sender ID
  tx_header.RTR =
      CAN_RTR_DATA; // Set Remote Transmission Request (RTR) bit
                    // to data or send (as opposed to remote or receive)
  tx_header.IDE = CAN_ID_STD; // Specify standard ID
  tx_header.DLC = 2;          // Data length code (n bytes)

  // Try adding message to mailbox
  if (HAL_CAN_AddTxMessage(&hcan, &tx_header, tx_buffer, &tx_mailbox) != HAL_OK)
    return 0; // Fail

  return 1; // Success
}
