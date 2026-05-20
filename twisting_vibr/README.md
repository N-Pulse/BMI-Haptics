# Haptic project - Twisting vibration

## About the project 
The following device aims to perform sensory substitution of finger pressure and wrist proprioception. It uses an sensory glove composed of a flexion sensor and a pressure sensor; a stimulation device with two vibration motors on a rotating disk. The intensity of the vibration stimulation depends on the angle of the wrist, with a pulse modulation to differentiate between wrist flexion and extension. The force feedback is given by the pinching caused by the rotating disk, proportional to the sensed force.

The project is inspired from the following article: "Haptically-Displayed Proprioceptive Feedback via Simultaneous Rotary Skin Stretch and Vibrotactile Stimulation" (2023), from Bryanna Lima and Frank L. Hammond.

## Project components

### Overview
![alt text](https://github.com/N-Pulse/BMI-Haptics/twisting_vibr/media/device_overview.jpg?raw=true)
![alt text](https://github.com/N-Pulse/BMI-Haptics/twisting_vibr/media/assembled_stimulation_device.jpg?raw=true)
![alt text](https://github.com/N-Pulse/BMI-Haptics/twisting_vibr/media/open_stimulation_device.jpg?raw=true)

### Sensory glove
The sensory glove is composed of a glove, two sensors (1 flexion and 1 pressure sensor), one sensor driver with its support sewed on the glove.
![alt text](https://github.com/N-Pulse/BMI-Haptics/twisting_vibr/media/sensory_glove.jpg?raw=true)
![alt text](https://github.com/N-Pulse/BMI-Haptics/twisting_vibr/media/sensory_glove_face.jpg?raw=true)

### Stimulation device
The stimulation device is mostly composed of a structure, a rotating disk, a servo motor, and two vibration motors.
![alt text](https://github.com/N-Pulse/BMI-Haptics/twisting_vibr/media/stimulation_device.jpg?raw=true)
![alt text](https://github.com/N-Pulse/BMI-Haptics/twisting_vibr/media/rotating_disk.jpg?raw=true)

### Control board
The control board is composed of a Nucleo G431KB and a dual h bridge (vibration motor driver), mounted on a dev board, and hidden in a PETG casing.
![alt text](https://github.com/N-Pulse/BMI-Haptics/twisting_vibr/media/control_board.jpg?raw=true)
![alt text](https://github.com/N-Pulse/BMI-Haptics/twisting_vibr/media/zoom_control_board.jpg?raw=true)

### Battery and power management
The power management is composed of a battery 7.2V and two Buck converters set at 5V and 3V. The whole is inside a PETG casing.
![alt text](https://github.com/N-Pulse/BMI-Haptics/twisting_vibr/media/assembled_power.jpg?raw=true)
![alt text](https://github.com/N-Pulse/BMI-Haptics/twisting_vibr/media/open_power.jpg?raw=true)

Note: the battery is self made using 2 cells of Li-ion 18650 (Samsung) and a BMS 2s. Charging between 7.2V and 8V (hard limit at 8.4V), with 1.5A. Please, use commercial battery for next iteration (modify CAD accordingly).

## Structure of the repository 
```bash
├── CAD
│   ├── control_casing/
│   ├── power_holder/
│   ├── stimulation_device/
│   ├── rotating_disk/
│   ├── tpu_insulator/
│   ├── sensor_driver_support/
├── electronics
│   ├── resistive_sensor_pcb/
│   ├── elec_system.pdf
├── src
│   ├── haptic_controller_G431KB/
├── BOM.xlsx
├── README.md
```

## Setup
You can find the complete bill of material (BOM) under `BOM.xlsx`. This file regroups all components that will be used for this project. Some component might be chosen differently, but the 3D models should be modified accordingly.

### Electronics
The complete electronic system is available under `electronics/elec_system.pdf`. It shows the wiring in 3 pages: 

1) power management
2) sensory glove
3) controller and actuators

You will need to assemble the sensor driver, which is the only custom PCB used. Please follow the Kicad files for clear instructions.

You will also need to use a dev board (40x60mm) to place the Nucleo controller (Nucleo G431KB) and the motor driver (double H-bridge). For this project, female pin headers were used to avoid soldering those components. The wiring should be done following the electronic system.

### Hardware
Most of the structure is done using FDM 3D printing. All casing and support parts CAD are given and should be printed with PETG. Only the `tpu_insulator` should be printed with TPU. Warning: there is no assembly file for this project, please rely on the pictures if needed.

The other last components (other that the electronic parts) are the glove, and the velcro bands to maintain the structure attach to the arm. The glove should support the wrist, and have the possibility to be sewed. Both flexion and pressure sensors should be fixed by sewing directly on the glove (warning, do not sew through the sensors but around). Tape and textile can also be used to help fixing the sensors. The force sensor should be placed on the tip of the index finger of the glove, on the most sensitive part of the finger. The flexion sensor should be placed on top of the glove and cover the wrist articulation for flexion and extension. Please refer to images for sensor placement.

### Software/Firmware
The program was coded on `STM32CubeIDE`, using the `STM32CubeMX` to set the Nucleo (pins attribution, timers,...) 

The program works in two ways: 

1) Calibration phase: a first stimulation of 3 vibration pulses indicates the beginning of the calibration phase. [Static calibration] The first phase mesures the neutral position of the wrist: please let your wrist in neutral position until you feel one vibration pulse. This new pulse indicades the second phase of calibration. [Functional calibration] The second phase measures the maximum of force that you can apply naturally, it will delimitate your range of sensitivity (please avoid putting to much load or you will only feel on/off vibrations afterwards); and it also measures the extremums of wrist flexion and extension. 

The calibration is always launched when the system is turned on, and can be disabled to use standards values by directly commenting a line in the code (approx. l.167). A next itaration could also implement a push button for reset/calibration.

2) Haptic feedback stimulation: the device outputs stimulation depending on the sensors' input. The flexion sensor drives the vibration motors and the force sensor drives the servo motor for pinching.

The program can be directly flashed to the Nucleo board by connecting the board to the computer via micro usb, and using `STM32CubeIDE`. 

Once flashed, the device should be ready for use. 

## Disclaimer 
This project is provided for research, educational, and experimental purposes only. It is **not** a medically approved device, system, or application, and it has not been evaluated, certified, or authorized by any regulatory body for clinical or diagnostic use.

By using, testing, or interacting with this project, you acknowledge and agree that any use is entirely at your own risk. The contributors and maintainers of this project make no representations or warranties of any kind regarding its safety, accuracy, reliability, or suitability for any purpose.

Under no circumstances shall the contributors, maintainers, or associated parties be held liable for any direct, indirect, incidental, or consequential damages, including but not limited to personal injury, health-related issues, or any other harm arising from the use or misuse of this project.

If you require medical advice, diagnosis, or treatment, consult a qualified healthcare professional. Do not rely on this project for medical decisions.

## Contributions
We welcome all contributions. Please open an issue in the repo or fork, edit, and open a pull request. Please read section [CONTRIBUTING](profile/CONTRIBUTING.md).

## License
This project is licensed under [Mozilla Public Licence 2.0](https://choosealicense.com/licenses/mpl-2.0/) for code and [CC-BY-4.0](https://choosealicense.com/licenses/cc-by-4.0/) for hardware and documentation.
