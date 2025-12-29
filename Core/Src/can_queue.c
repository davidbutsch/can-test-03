#include "can_queue.h"
#include <string.h>

static volatile CanMessage can_rx_queue[CAN_QUEUE_SIZE];
static volatile uint16_t head_i = 0, tail_i = 0;

uint8_t can_queue_push(const CAN_RxHeaderTypeDef *rx_header,
                       const uint8_t *rx_buffer) {
  // Calculate the next head index (with wrap-around)
  uint16_t next_head_i = (head_i + 1) % CAN_QUEUE_SIZE;

  // If queue is full, drop message
  if (next_head_i == tail_i)
    return 0;

  // Copy data into the current head slot
  can_rx_queue[head_i].rx_header = *rx_header;
  // TODO: Implement `volatile_memcpy`
  memcpy((void *)can_rx_queue[head_i].rx_buffer, rx_buffer, rx_header->DLC);

  // Move the head index
  head_i = next_head_i;
  return 1; // Success
}

uint8_t can_queue_pop(CanMessage *can_message) {
  // Check if queue is empty
  if (head_i == tail_i)
    return 0;

  // Copy data from the tail slot into `can_message`
  *can_message = can_rx_queue[tail_i];

  // Move the tail pointer (with wrap-around)
  tail_i = (tail_i + 1) % CAN_QUEUE_SIZE;
  return 1; // Success
}