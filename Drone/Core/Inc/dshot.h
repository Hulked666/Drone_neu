#include <stdbool.h>

#ifndef INC_DSHOT_H_
#define INC_DSHOT_H_

HAL_StatusTypeDef DSHOT_Send(const uint16_t *throttle, bool telemetry, uint32_t *buffer);

#endif /* INC_DSHOT_H_ */
