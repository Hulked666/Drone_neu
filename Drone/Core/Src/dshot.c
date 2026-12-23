#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include "main.h"

extern TIM_HandleTypeDef htim3;
extern DMA_HandleTypeDef hdma_tim3_ch4_up;

#define DSHOT_BUFFER_SIZE 72

uint32_t channelMask = TIM_CCER_CC1E | TIM_CCER_CC2E | TIM_CCER_CC3E | TIM_CCER_CC4E;



static volatile bool dshotBusy = false;

static volatile bool DmaFinished = false;


uint16_t DSHOT_CreatePacket(uint16_t throttle, bool telemetry){
	uint8_t checksum = 0;
	uint16_t packet = 0;
	if(throttle > 2047){
		throttle = 2047;
	}

	uint16_t value = (throttle << 1) | (telemetry);
	uint16_t copy_value = value;
	for(int i = 0; i < 3; i++){
		checksum = checksum ^ copy_value ;
		copy_value >>= 4;
	}
	checksum &= 0x0F;
	packet = (value << 4) | (checksum);

	return packet;
}


HAL_StatusTypeDef DSHOT_PrepareBuffer(const uint16_t *packets,uint32_t  *dBuff){
	if(dBuff == NULL){
		return HAL_ERROR;
	}

	if(packets == NULL){
		return HAL_ERROR;
	}

	uint16_t helper = 0x8000;
	for(int i = 0; i <18; i++){
		for (int j = 0 ; j < 4; j++){
		if(i < 16){
			if(packets[j] & helper){
				dBuff[(i*4) + j] = 210;
			}else{
				dBuff[(i*4) + j] = 105;
			}
		}else{
			dBuff[(i*4) + j]= 0;
		}
	}
		helper >>= 1;
}
	return HAL_OK;
}


HAL_StatusTypeDef DSHOT_Send(const uint16_t *throttle, bool telemetry, uint32_t *buffer){
	HAL_StatusTypeDef status;
	uint16_t packets[4];
	if((throttle == NULL) || (buffer == NULL)){
		return HAL_ERROR;
	}

	if(dshotBusy == true){
		return HAL_BUSY;
	}
	DmaFinished = false;

	for(int i = 0; i <4; i++){
		packets[i] = DSHOT_CreatePacket(throttle[i], telemetry);
	}

	status = DSHOT_PrepareBuffer(packets,buffer);
	if(status != HAL_OK){
		return status;
	}

	dshotBusy= true;
    TIM3->CR1 &= ~TIM_CR1_CEN;
	__HAL_TIM_DISABLE_DMA(&htim3,TIM_DMA_UPDATE);
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,0);
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,0);
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,0);
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4,0);
	HAL_TIM_GenerateEvent(&htim3,TIM_EVENTSOURCE_UPDATE);
	__HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);
	__HAL_TIM_SET_COUNTER(&htim3,0);
	TIM3->CCER |= channelMask;


	status = HAL_TIM_DMABurst_MultiWriteStart(&htim3,TIM_DMABASE_CCR1,TIM_DMA_UPDATE, buffer,TIM_DMABURSTLENGTH_4TRANSFERS,72);
	if(status != HAL_OK){
		dshotBusy = false;
		return status;
	}

	TIM3->CR1 |= TIM_CR1_CEN;
	return HAL_OK;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *timer)
{
    if (timer->Instance != TIM3 || !dshotBusy)
    {
        return;
    }
    __HAL_TIM_DISABLE_DMA(&htim3, TIM_DMA_UPDATE);

    TIM3->CR1 &= ~TIM_CR1_CEN;

    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);

    HAL_TIM_GenerateEvent(&htim3, TIM_EVENTSOURCE_UPDATE);
    __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);
    HAL_StatusTypeDef status =
        HAL_TIM_DMABurst_WriteStop(&htim3, TIM_DMA_UPDATE);
    if (status != HAL_OK)
    {
        DmaFinished = false;
        return;
    }

    DmaFinished = true;
    dshotBusy = false;
}


