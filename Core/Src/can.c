/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file    can.c
 * @brief   This file provides code for the configuration
 *          of the CAN instances.
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "can.h"

/* USER CODE BEGIN 0 */

#include "can_queue.h"

// Can receive filter structure
static CAN_FilterTypeDef can_filter;

// Temporary buffers for interrupt service routine
static CAN_RxHeaderTypeDef temp_isr_rx_header;
static uint8_t temp_isr_rx_buffer[8];

/* USER CODE END 0 */

CAN_HandleTypeDef hcan;

/* CAN init function */
void MX_CAN_Init(void)
{

  /* USER CODE BEGIN CAN_Init 0 */

  /* USER CODE END CAN_Init 0 */

  /* USER CODE BEGIN CAN_Init 1 */

  /* USER CODE END CAN_Init 1 */
  hcan.Instance = CAN;
  hcan.Init.Prescaler = 2;
  hcan.Init.Mode = CAN_MODE_LOOPBACK;
  hcan.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan.Init.TimeSeg1 = CAN_BS1_6TQ;
  hcan.Init.TimeSeg2 = CAN_BS2_1TQ;
  hcan.Init.TimeTriggeredMode = DISABLE;
  hcan.Init.AutoBusOff = DISABLE;
  hcan.Init.AutoWakeUp = DISABLE;
  hcan.Init.AutoRetransmission = DISABLE;
  hcan.Init.ReceiveFifoLocked = DISABLE;
  hcan.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN_Init 2 */

  // Configure CAN filter to accept all messages

  can_filter.FilterBank = 0; // Specify filter bank (0-13 or 0-27)
  can_filter.FilterMode =
      CAN_FILTERMODE_IDMASK; // Specify filter mode IDMASK (ID pattern match) or
                             // IDLIST (ID whitelist)
  can_filter.FilterScale =
      CAN_FILTERSCALE_32BIT; // Specify size of registers to use

  // ID mask configuration

  // The FilterIdHigh and FilterIdLow properties specify the target ID we are
  // looking for. Together they contain a collective 32 bits of data.
  // We set each to 0.
  can_filter.FilterIdHigh =
      0x0000; // Contains the 11-bit standard id and the
              // top bits of the extended id (total: 16 bits)
  can_filter.FilterIdLow = 0x0000; // Contains the rest of the extended id and
                                   // the IDE and RTR bits (total: 16 bits)

  // This is the mask that specifies what incoming ID bits need to match those
  // of our target ID. By setting each to 0, we "don't care" about any bits.
  // This creates a filter that accepts all messages.
  can_filter.FilterMaskIdHigh = 0x000; // 1: "Must match"; 0: "Don't care"
  can_filter.FilterMaskIdLow = 0x000;  // 1: "Must match"; 0: "Don't care"

  // Routing configuration

  can_filter.FilterFIFOAssignment =
      CAN_RX_FIFO0; // Specifies the CAN receive destination (FIFO0 or FIFO1)
  can_filter.FilterActivation = CAN_FILTER_ENABLE; // Turns on this filter bank

  if (HAL_CAN_ConfigFilter(&hcan, &can_filter) != HAL_OK)
    Error_Handler();

  // Start CAN peripheral
  if (HAL_CAN_Start(&hcan) != HAL_OK)
    Error_Handler();

  // Enable the receive FIFO0 message pending interrupt
  if (HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING) !=
      HAL_OK)
    Error_Handler();

  /* USER CODE END CAN_Init 2 */

}

void HAL_CAN_MspInit(CAN_HandleTypeDef* canHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(canHandle->Instance==CAN)
  {
  /* USER CODE BEGIN CAN_MspInit 0 */

  /* USER CODE END CAN_MspInit 0 */
    /* CAN clock enable */
    __HAL_RCC_CAN1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**CAN GPIO Configuration
    PA11     ------> CAN_RX
    PA12     ------> CAN_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_11|GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_CAN;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* CAN interrupt Init */
    HAL_NVIC_SetPriority(CAN_RX0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(CAN_RX0_IRQn);
  /* USER CODE BEGIN CAN_MspInit 1 */

  /* USER CODE END CAN_MspInit 1 */
  }
}

void HAL_CAN_MspDeInit(CAN_HandleTypeDef* canHandle)
{

  if(canHandle->Instance==CAN)
  {
  /* USER CODE BEGIN CAN_MspDeInit 0 */

  /* USER CODE END CAN_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_CAN1_CLK_DISABLE();

    /**CAN GPIO Configuration
    PA11     ------> CAN_RX
    PA12     ------> CAN_TX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_11|GPIO_PIN_12);

    /* CAN interrupt Deinit */
    HAL_NVIC_DisableIRQ(CAN_RX0_IRQn);
  /* USER CODE BEGIN CAN_MspDeInit 1 */

  /* USER CODE END CAN_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/**
 * @brief  Rx FIFO 0 message pending callback.
 * @param  hcan pointer to a CAN_HandleTypeDef structure that contains
 *         the configuration information for the specified CAN.
 * @retval None
 */
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan) {
  // Retrieve message from FIFO0
  if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &temp_isr_rx_header,
                           temp_isr_rx_buffer) == HAL_OK) {
    // Push the message to receive queue
    can_queue_push(&temp_isr_rx_header, temp_isr_rx_buffer);
  }
}

/* USER CODE END 1 */
