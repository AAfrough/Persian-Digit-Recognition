#ifndef AUDIO_H
#define AUDIO_H

#include "main.h"

HAL_StatusTypeDef Audio_StartCapture(void);
void Audio_StopCapture(void);
bool Audio_IsReady(void);
const float* Audio_GetSamples(void);

#endif
