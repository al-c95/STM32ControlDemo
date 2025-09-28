# SHT30SensorI2C - embedded control demo
Simple embedded control prototype built on STM32 Nucleo-L476RG board. Demonstrates how real-time sensor data can drive actuator behaviour.

Continuously reads temperature and humidity from an SHT30 sensor via I2C, then uses the temperature value to control a PWM output, which modulates the brightness of the onboard LED (LD2). This simulates how a fan or compressor speed would respond in a real product.

## Key Features and Significance
- I2C communication with SHT30 digital sensor
- UART telemetry - data is streamed once per second, viewable in PuTTY
- Real-time control loop - temperature values mapped to PWM duty cycle between 0-100%, demonstrating closed-loop feedback.
- PWM Actuation - LD2 brightness modulated by PWM, simulating fan speed control.

## Running
1. Connect Nucleo-L476RG development board to PC via USB. Make a note of the port in Device Manager (Windows).
2. In STM32CubeIDE, build and run the project.
3. Open serial terminal (PuTTY) at 115200 baud. If sensor reads and PWM are working, there should be an output like the following:
```
Temp=25.9 °C  Hum=57 %  PWM=39 %
Temp=25.9 °C  Hum=57 %  PWM=39 %
Temp=25.9 °C  Hum=57 %  PWM=39 %
Temp=25.9 °C  Hum=56 %  PWM=39 %
Temp=25.9 °C  Hum=56 %  PWM=39 %
Temp=25.9 °C  Hum=57 %  PWM=39 %
Temp=25.9 °C  Hum=61 %  PWM=39 %
Temp=25.9 °C  Hum=61 %  PWM=39 %
Temp=26.0 °C  Hum=60 %  PWM=40 %
```
4. Gently warm the sensor to increase the temperature - PWM will module LED brightness, simulating fan speed.