#include "inference.h"
#include "audio.h"

// Edge Impulse classifier
#include "edge-impulse-sdk/classifier/ei_run_classifier.h"

static const float* current_audio = nullptr;

#define CONFIDENCE_THRESHOLD 0.70f

// Edge Impulse requests audio samples through this callback.
static int GetSignalData(
    size_t offset,
    size_t length,
    float* out_ptr)
{
    if (current_audio == nullptr)
        return -1;

    for (size_t i = 0; i < length; i++)
    {
        out_ptr[i] = current_audio[offset + i];
    }

    return 0;
}


// Run Edge Impulse inference
bool Inference_Run(
    uint8_t* detected_digit,
    float* confidence)
{
    current_audio = Audio_GetSamples();

    signal_t signal;

    signal.total_length = EI_CLASSIFIER_RAW_SAMPLE_COUNT;
    signal.get_data = GetSignalData;

    ei_impulse_result_t result = {0};

    EI_IMPULSE_ERROR error =
        run_classifier(&signal, &result, false);

    if (error != EI_IMPULSE_OK)
    {
        return false;
    }

    // Find the class with the highest probability
    float max_probability = 0.0f;
    int best_index = -1;

    for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++)
    {
        float probability = result.classification[i].value;

        if (probability > max_probability)
        {
            max_probability = probability;
            best_index = (int)i;
        }
    }
    if (max_probability < CONFIDENCE_THRESHOLD)
    	return false;

    if (best_index < 0)
        return false;

    // Confidence threshold from model metadata
    if (max_probability < EI_CLASSIFIER_THRESHOLD)
        return false;

    // Labels in your model are exactly "0" ... "9"
    const char* label = result.classification[best_index].label;

    if (label == nullptr)
        return false;

    if (label[0] < '0' || label[0] > '9' || label[1] != '\0')
        return false;

    *detected_digit = (uint8_t)(label[0] - '0');

    *confidence = max_probability;

    return true;
}

