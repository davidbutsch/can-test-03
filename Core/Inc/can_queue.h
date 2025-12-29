#ifndef __CAN_QUEUE_H
#define __CAN_QUEUE_H

#include "stm32f3xx_hal.h"
#include "stm32f3xx_hal_can.h"

#define CAN_QUEUE_SIZE 16

typedef struct {
  CAN_RxHeaderTypeDef rx_header;
  uint8_t rx_buffer[8];
} CanMessage;

/**
 * @brief Pushes a new message into the queue.
 * @param rx_header Pointer to received CAN message header.
 * @param rx_buffer Pointer to received CAN message buffer.
 * @retval 1 Success
 * @retval 0 Fail (queue is full)
 */
uint8_t can_queue_push(const CAN_RxHeaderTypeDef *rx_header,
                       const uint8_t *rx_buffer);

/**
 * @brief Pulls last message from the queue.
 * @param can_message Pointer to struct where last message will be copied.
 * @retval 1 Success
 * @retval 0 Fail (queue is empty)
 */
uint8_t can_queue_pop(CanMessage *can_message);

#endif // __CAN_QUEUE_H