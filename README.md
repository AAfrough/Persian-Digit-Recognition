# Persian Digit Recognition on STM32

An embedded AI project that recognizes spoken Persian digits (0–9) using an STM32F411CEU6, an INMP441 MEMS microphone, and a machine learning model developed with Edge Impulse.

## Features

- Speech recognition for Persian digits (0–9)
- Real-time audio acquisition using I2S and DMA
- On-device inference using Edge Impulse
- Seven-segment display for recognized digits
- LED indicator for audio recording status

## Hardware

- STM32F411CEU6 (Black Pill)
- INMP441 MEMS Microphone
- Seven-Segment Display
- LED

## Technologies

- STM32CubeMX / STM32CubeIDE
- STM32 HAL
- C / C++
- Edge Impulse
- I2S / DMA

## How It Works

1. The system starts audio recording when triggered.
2. The LED turns on during audio acquisition.
3. The microphone captures a one-second audio sample.
4. The LED turns off when recording is complete.
5. The Edge Impulse model processes the audio on the STM32.
6. The recognized digit is displayed on the seven-segment display.

## Model Performance

The trained model achieved 89% accuracy during evaluation on the Edge Impulse test dataset. Actual performance may vary depending on microphone conditions and speaking patterns.

![main project image1](images/1.png)

![main project image2](images/2.png)

## Project Status

The project is functional and under development. Future improvements include better recognition accuracy, noise robustness, and more reliable rejection of non-numeric speech.

## Demo

Watch the project in action:

[![Project Demo](images/3.jpg)](https://github.com/user-attachments/assets/2e30eece-e3b3-4c70-bca8-cb2960870feb)

Developed as an embedded machine learning project using STM32 and Edge Impulse.
---
## Author

Abolfazl Afroogh 

