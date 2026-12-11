# Password Generator
This is a simple password generator program written for an ESP32-C3 chipset. It allows you to create strong, random passwords based on your specified criteria.
## Features
- Customizable password length
- Option to include uppercase letters, lowercase letters, digits, and special characters
- Ability to generate and save password to SD card

## Prerequisites
- ESP32-C3 chipset
- CMake (version 3.13 or higher)
- ESP-IDF
- PlatformIO installed
- GCC (GNU Compiler Collection)
- Python 3 (for ESP-IDF setup)
- Git (for cloning repositories)
- A microcontroller with SD card support (e.g., ESP32 with SD card module)

## Installation
1. Clone this repository to your local machine.
  
    ```bash
    git clone https://github.com/ymcsoft/embedded-password-generator.git
    ```
    
2. Open the project in PlatformIO.
  
    ```bash
    pio run -e esp32c3
    ```
    
3. upload the code to your microcontroller.
  
    ```bash
    pio run --target upload -e esp32c3
    ```
## Layout
![diagram.png](diagram.png)
## Usage
1. Insert an SD card into the microcontroller's SD card slot.
2. Power on your microcontroller.
3. Select desired length for the password by rotating the rotary encoder.
2. Press the button on rotary encoder to start the password generation process.
4. The generated password will be displayed and saved to the SD card.
5. Eject the SD card and access the saved password file.

## License
This project is licensed under the [MIT License](LICENSE).

## Developed By
This project was developed by Yuri Moiseyenko, © YMC Software Inc. All rights reserved.[LICENSE](../esp-lightshow/LICENSE)
