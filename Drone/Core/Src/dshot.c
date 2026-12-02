#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include "main.h"

extern TIM_HandleTypeDef htim3;

#define DSHOT_BUFFER_SIZE 18

static volatile bool dshotBusy = false;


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


HAL_StatusTypeDef DSHOT_PrepareBuffer(uint16_t packet, uint16_t  *dBuff){
	if(dBuff == NULL){
		return HAL_ERROR;
	}

	uint16_t helper = 0x8000;
	for(int i = 0; i < 18; i++){
		if(i < 16){
		if(packet & helper){
			dBuff[i] = 210;
		}else{
			dBuff[i] = 105;
		}
		helper >>= 1;
	}else{
		dBuff[i] = 0;
		}
	}
	return HAL_OK;
}

HAL_StatusTypeDef DSHOT_Send(uint16_t throttle, bool telemetry, uint16_t *buffer){
	HAL_StatusTypeDef status;
	if(dshotBusy == true){
		return HAL_BUSY;
	}
	uint16_t value = DSHOT_CreatePacket(throttle, telemetry);

	status = DSHOT_PrepareBuffer(value,buffer);
	if(status != HAL_OK){
		return status;
	}

	dshotBusy= true;

	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1, buffer[0]);
	__HAL_TIM_GENERATE_EVENT(&htim3,TIM_EVENTSOURCE_UPDATE);

	status = HAL_DMA_Start_IT(&hdma_tim3_ch4_up,(uint32_t)&buffer[1],(uint32_t)&TIM3->CCR1,17);
	if(status != HAL_OK){
		dshotBusy = false;
		return status;
	}
	__HAL_TIM_ENABLE_DMA(&htim3,TIM_DMA_UPDATE);

	HAL_TIM_PWM_Start(&htim3,TIM_PWM_CHANNEL_1);

	return HAL_OK;
}

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *timer){
	if(timer->Instance == TIM3){
		if(timer->Channel == HAL_TIM_ACTIVE_CHANNEL_1){

		}
	}
}
