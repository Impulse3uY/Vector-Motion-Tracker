
# Vector - Motion Tracker

A PCB that uses Accelerometer, Gyroscope and Magnetometer to calculate the orientation of the body. It combines the data obtained from the sensors using a sensor fusion algorithm so as to prevent noise, drift and other causes of errors. This PCB can be used to make a steering wheel for car simulator, Drones, Motion capture for Vtubing etc...
| Top|Bottom|
|:---:|:----:|
|![](/Images/The%20PCB.png)|![](/Images/The%20PCB_BOT.png)|

# Features

- External Magnetometer for dependable readings.
- AHRS algorithm for Sensor Fusion
- ESP32S3 for multithreaded operations and IoT
- Multiple Testpoints for Debugging
- Powered by 1S LiPo
- In-Built TP4056 to charge the Battery
- Supports I2C Fast speed mode (400KHz)
- Supports USB-C for debugging and Data transfer

# Specifications

- ESP32S3-WROOM-1 N8R8
- LSM6DS3TR-C 6-axis IMU (Accelerometer and Gyroscope)
- LIS2MDLTR 3-axis Magnetometer
- TP4056 Battery charging IC
- 0805 Resistors and Capacitors
- AO3401A P-MOSFET
- SS34    Schottky Diode
- XL-2012SURUGC Red-Green LED

## Component Ratings
| Component | Voltage Rating | Operating Temperature|
|:---------:|:--------------:|:--------------------:|
|ESP32S3    | 3.3V           |-40C - 65C            |
|LSM6DS3TR  | 1.71V-3.6V     |-40C - 85C            |
|LIS2MDLTR  | 1.71V-3.6V     |-40C - 85C            |
|TP4056     | 4V-6.5V        |-40C - 85C            |
| Resistors | Upto 150V      |-55  - 155C           |
|Cap -(22uF) | Upto 50V      |NA                    |
|22uF Cap   |  Upto 6.3V     |NA                    |
|P-MOSFET   |  30V DS        |-55C  - 150C          |
|Diode      | 40V (V<sub>r</sub>)   -3A|-55C   - 125C|

**NOTE:** The 22uF Capacitor is a decoupling capacitor that is connected to 3.3V powerline. The other capacitors can also be replaced with 6.3V-10V since the PCB operates on 3.3V-5V

# Reason for fabrication

Already existing alternatives like MPU-6050 don't do a good job in reading data and are mostly filled with data that is not reliable for proper use. I wanted to build this project to have a reliable device for motion capture and learn PCB design along the way. I can also make cool stuff using this as the base (first on my bucket list is a steering wheel for car simulator). I wanted this PCB to be as robust as possible hence many debug pads, multiple power input and other features.

# Schematic and Layout

![](/Images/Schematic.png)

|Routing (F+B)| Routing (F) | Routing (B) |
|:------------:|:----------:|:-----------:|
|![](/Images/Routing.png)|![](/Images/TOP.png) | ![](/Images/Bottom.png)|

# Enclosure  
The link to the onshape is [here](https://cad.onshape.com/documents/016043596bdc735dec9ec9fc/w/fe52ec90bab9d5e7031202f6/e/6d74f60c9a5ad934c33dda10)

|Layout|Exploded View|Isometric View|
|:----:|:------------:|:------------:|
|![](/Images/Layout.png)|![](/Images/ExplodedView.png)|![](/Images/Isometric.png)|

# Dependencies 
- Sensor Fusion AHRS algorithm from Xiotechnologies [Link Here](https://github.com/xioTechnologies/Fusion)
- Firmware on ESP-IDF v6.0.2

# Parts for Reproductability
| Component name | MPN | LCSC part number | Quantity | Link |
|:--------------:|:---:|:-----------------:|:-------:|:----:|
| ESP32 S3 | ESP32-S3-WROOM-1-N8R8 | C2913201 | 1 | [LCSC_INDIA](https://lcscindia.com/part/C2913201) |
| IMU | LSM6DS3TR-C | C967633 | 1 | [LCSC_INDIA](https://lcscindia.com/part/C967633) |
| USB-C receptacle | TYPE-C 16PIN 2MD(073) | C2765186 | 1 | [LCSC_INDIA](https://lcscindia.com/part/C2765186) |
| Voltage regulator | AP2112K-3.3TRG1 | C51118 | 1 | [LCSC_INDIA](https://lcscindia.com/part/C51118) |
| Magnetometer | LIS2MDLTR | C919695 | 1 | [LCSC_INDIA](https://lcscindia.com/part/C919695) |
| TP4056 (BMS) | TP4056 | C725790 | 1 | [LCSC_INDIA](https://lcscindia.com/part/C725790) |
| Tactile Switches | HX 3x4x2.5-PA-4N | C55200589 | 2 | [LCSC_INDIA](https://lcscindia.com/part/C55200589) |
| Resistors (1.2K) | FRC0805F1201TS | C2933293 | 1 | [LCSC_INDIA](https://lcscindia.com/part/C2933293) |
| Resistors (1M) | FRC0805F1004TS | C2933280 | 2 | [LCSC_INDIA](https://lcscindia.com/part/C2933280) |
| Resistors (4.7K) | FRC0805F4701TS | C2907264 | 4 | [LCSC_INDIA](https://lcscindia.com/part/C2907264) |
| Resistors (10K) | FRC0805J103TS | C2930231 | 8 | [LCSC_INDIA](https://lcscindia.com/part/C2930231) |
| Resistors (5.1K) | FRC0805J512TS | C2930296 | 2 | [LCSC_INDIA](https://lcscindia.com/part/C2930296) |
| P-MOSFET | AO3401A | C347476 | 1 | [LCSC_INDIA](https://lcscindia.com/part/C347476) |
| Schottky Diode | SS34 | C8678 | 1 | [LCSC_INDIA](https://lcscindia.com/part/C8678) |
| LED | XL-2012SURUGC | C965845 | 1 | [LCSC_INDIA](https://lcscindia.com/part/C965845) |
| Capacitors (220nF) | 0805B224K500CT | C152875 | 1 | [LCSC_INDIA](https://lcscindia.com/part/C152875) |
| Capacitors (10uF) | CL21A106KPFNNNE | C17024 | 4 | [LCSC_INDIA](https://lcscindia.com/part/C17024) |
| Capacitors (1uF) | TCC0805X7R105K500FT | C879294 | 5 | [LCSC_INDIA](https://lcscindia.com/part/C879294) |
| Capacitors (100nF) | FCC0805B104K500DT | C5137467 | 6 | [LCSC_INDIA](https://lcscindia.com/part/C5137467) |
| Capacitors (22uF) | CL21A226MQQNNNE | C5674 | 1 | [LCSC_INDIA](https://lcscindia.com/part/C5674) |
| Li-ion Battery | INR18650 | NA | 1 | [ROBU](https://robu.in/product/samsung-inr18650-25r-2500mah-li-ion-battery/) |
| M2-Screws| SS 304 | NA|8|[Only_screws](https://onlyscrews.in/products/m2-x-10mm-hex-allen-socket-head-ss-304-screw-dia-2mm-length-10mm?variant=51656108441913)|