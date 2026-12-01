#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include "main.h"

#define DSHOT_BUFFER_SIZE 18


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
