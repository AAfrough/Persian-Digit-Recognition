#ifndef INFERENCE_H
#define INFERENCE_H

#include <stdint.h>

bool Inference_Run(
    uint8_t* detected_digit,
    float* confidence
);

#endif
