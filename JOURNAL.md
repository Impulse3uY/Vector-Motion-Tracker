---
title: "Vector - Motion Tracker "
github: "https://github.com/Impulse3uY/Vector-Motion-Tracker.git"
description: "It is a custom PCB with an IMU and Magnetometer embedded into it which can help us calculate the absolute orientation of the body. The data can then be sent via WIfi or USB to external devices which allows us to make cool stuff like steering wheel for car simulator, Flight controller for drones etc..."
created_at: "2026-10-17"
total_time: "22h 42m"
---

# October 17, 2026: Added a USB receptacle to the ESP32 S3 Wroom1

Today, I spent most of my time learning about PCB design and its nomenclature since I am completely new to this, I found the guide from fabricate to be a good roadmap (it would have been better if they could have explained what each pin actually does). I also found a YT channel called phils lab which had very good content on PCB design.<br/>
<br/>  


I actually couldnt find out if the MCU needed an external clock source since it wasnt explicitly mentioned (Yes, I completely missed the block diagram at the beginning T_T) but was able to find the documentation and hardware guidelines for ESP32 here[https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32c3/schematic-checklist.html#clock-source]. I spent most of the time here outside of watching YT and I think it helped me alot with getting familiar with the nomenclature and values for capacitors and resistors.
![](https://fabricate.hackclub-assets.com/acac632ae3bf67cf8d0f3a662fa4e3e9996e266955f38710b7cc3e7a074aefd0/image-png/image.png)
TOTAL TIME SPENT:"0.5h"(excluding watching YT and other guides)

**Total time spent: 30m**

# October 19, 2026: Added OLED screen and IMU

Today I was able to add an OLED screen(C5248080) and an IMU (C967633) to my schematic 

The connections to the Screen were pretty easy since most of the work such as pulling the SCL and SDA high, configuring I2C R/W bit etc.. was done by the manufacturers. I just had to connect SCL and SDA to gpios on the esp32.

Then comes the addition of IMU.... It is safe to say I struggled with it quite a lot majorly due to my lack of knowledge on how I2C works. So I spent most of my time reading the datasheet provided for the IMU and it was very helpful especially the digital interfaces topic in the datasheet. ([https://www.lcsc.com/datasheet/C967633.pdf](https://)) It not only contained information about the IMU but also how I2C works. They gave all the pin definitions and also included notes on how to connect them with a reference diagram at the end. I actually made a mistake in the beginning, The datasheet said pullup both SCL and SDA by connecting it to VDD_IO and I connected it using 1 wire after some time while reviewing my connections I realized that when SDA goes LOW SCL would also go LOW and I immediately changed it adding 2 separate pull-up resistors, However the datasheet doesn't mention the recommended value for those pullup-resistors so I chose a safe value of 10K ohms. I want to use the IMU with an Interrupt service that calls a different task and calculates the inclination of the fluid.

After learning more I also want to add a rotary encoder that changes the viscosity of liquid (If i can compute it properly). Here is the schematic 

![](https://fabricate.hackclub-assets.com/f31e83a6d9688007fd8198864087544bb6d983668ef9f0fa19c5d9cfbe6917f4/image-png/Screenshot%202026-10-19%20172627.png)
![](https://fabricate.hackclub-assets.com/e796aa50edd8a032917c077414adf46eaa456c2d29b1adeaad656da56a3ab7fe/image-png/Screenshot%202026-10-19%20172703.png)
![](https://fabricate.hackclub-assets.com/b67b6d3b56f26470b3b0529ac8f162514de8fac5e260d697a0b4c20b45c8edc0/image-png/Screenshot%202026-10-19%20172724.png)
![](https://fabricate.hackclub-assets.com/2a1687dd77ee4fe18b3698c06f008224eaeaffc669095199ad4cf49e3124106e/image-png/Screenshot%202026-10-19%20172733.png)

**Total time spent: 1h**

# October 20, 2026: Added battery bypass circuit and a rotary encoder

Today was a very rough day, I was completely lost on what I was supposed to do, I initially planned to add a magnetometer, Battery safety and a rotary encoder and get started with the firmware. I couldn't really find a proper datasheet for my rotary encoder (I haven't used rotary encoders until now) I was really confused with the pinout since the datasheet really didn't provide pin definitions and just labelled them A B C D E. I had to spend around half an hour learning about rotary encoders and realized that the type I was using a very standard version. I had to connect A and B to a GPIO pulled up or down based on C (pull down if C is connected to 3v3 and pullup if C is connected to GND). I initially thought that D and E were the input pins only to realize that they don't really do anything. I might also add an external RC low pass filter since I don't understand it properly as of now (I spent a lot of time on learning the math behind RC filters and I still don't understand it properly T_T).

The battery bypass circuit was the hardest challenge I faced till now since I couldn't find proper documentation for this (There are BMS ICs that can be used but I couldn't really understand the datasheets) Then I realized that my knowledge on basic electrical items like PMOSFETs, NMOSFETs, Schottky Diode and Capacitors were lacking although I learnt the theory I didn't really understand their use which probably led me to this situation. I found websites like electrical stack exchange, electrical flux, r/electrical_circuits to be very useful for sample circuits and gaining intuition on those items. While going through the circuits I noticed a bypass circuit that changes input source when charging. It was very similar to what I was imagining. 

I was then able to design my own battery bypass circuit using a Schottky diode and PMOS. The drain of the PMOS is connected to the battery and the source is connected to an LDO. The VBUS from the USB-C receptacle is connected as the gate and a schottky diode is connected in parallel to it. Since PMOS is on by default it allow the battery to send current but when VBUS is on, The gate is closed and current flows through the schottky diode from the VBUS. The gate is pulled down using a 10K resistor. Here is the schematic for the circuit
![](https://fabricate.hackclub-assets.com/88e2f0512fc745ebc2901ff0dbcc5c51d1a86815b33eeb2b1f83e62c42e3e4ac/image-png/image.png)
**SOME MAJOR CHANGES:**
- I realized that the direction I am going in is very similar to sensor fusion I was trying to achieve
- Since a motion tracker also needs the same as fluid simulator ( accelerometer,gyro,magnetometer) I am planning to make this a motion tracker as well since I wouldnt really have to change the hardware that much
- For the motion tracker I am planning to use the bluetooth from the S3 to send the data.

This is the progress for now.
![](https://fabricate.hackclub-assets.com/6bd351f2f435b56903fb478581e96cfbe8394daf93516ad7cb2dc307f51fb159/image-png/Screenshot%202026-10-20%20222407.png)
![](https://fabricate.hackclub-assets.com/75b85154f3194d32546718aa0e877f7d50bb989ed5ee61e6c2703a18822a97ae/image-png/image.png)

**Total time spent: 1h**

# December 6, 2026: Added a magnetometer,removed rotary encoder,minor changes

Today, I added a magnetometer in addition to the IMU since the IMU only contained accelerometer and a gyroscope. The addition of magnetometer was very similar to IMU since both have I2C/SPI communication capabilities and the pinout was also very similar to the IMU. The datasheet also had a reference wiring diagram. The datasheet also had some layout guidelines such as the capacitor to c1 must have low ESR (I actually didn't understand what it meant but it apparently means the internal resistance due to a capacitor), So I plan on being careful with the final capacitor I choose. 

I choose to completely pivot from fluid simulator to a general motion tracking PCB so I can use it for much more stuff. Hence why I removed the rotary encoder.

I made some errors in connecting the SCL and SDA pins of the IMU to GPIO45 and GPIO46 which are bootstrapping pins (Kudos to one of my friends for pointing it out) and I also got the wiring for the PMOS wrong. Since I am High-side switching I had to connect the +battery to source instead of drain (found this error out while testing it out on Falstad)

So, this is the Schematic for now, it's mostly done and I have to get started with the layout and traces. Thank God, I downloaded all the datasheets so I can follow their guidelines for each component.

![](https://fabricate.hackclub-assets.com/14b2a6cd41370bf0240fe6b24dd6104e2bdb87de84545f1d0c823e7d97123ae2/image-png/image.png)
  

![](https://fabricate.hackclub-assets.com/bab2440e645db8e209c7d811ff63f4629f8fef01bd56123bac604e986715e9c8/image-png/image.png)

PS: I haven't updated in so long because it was finals month and I was trying to get a good grade, So I had to put HCB aside for some time. Anyway, it's my winter break right now So I should be able to publish a journal everyday :). I spent most of time reading my own journals T_T to recall my progress.

**Total time spent: 42m**

# December 7, 2026: Added footprints,minor changes and fixed some errors

Today I spent most of my time reading datasheets to select components such as PMOS, Diode, resistor, capacitor etc. for my PCB (Yes, I didn't select them while making the circuits don't ask me why). Since I am going to hand solder the PCB, I chose the 0805 variant over the 0603 since the 0603 are way too small. I also had to change the symbol for switch since I couldn't find a proper footprint for the switch. So, I chose a part in lcsc and got its footprint. Choosing the Diode was hardest since I didn't really understand what the terminology meant especially maximum load current and minimum diode rating eventually after some googling and electrical stack exchange later, I got an intuitive idea on what they were. Since my components don't draw more than 1A I can choose a diode of rating 2-3A. I ended up choosing ss34 since it is very popular and can easily be hand soldered. I then fixed most of my circuits which was basically adding power flags and adding pull up resistors to I2C devices which I forgot to do for the magnetometer even though the datasheet explicitly told me to and made sure my circuit is readable.
Here is the schematic for now, I plan on adding all the footprints, Traces(which might be easier than expected since I labelled all my net classes). I spent most of my time learning about the learning about the PCB Stackup, parameters, constraints and other features of KiCad outside of reading datasheets.
![](https://fabricate.hackclub-assets.com/c9728f10127f0886ee2f867821b65755b0acd7866858bf0634e4ea9ed3188462/image-png/image.png)
![](https://fabricate.hackclub-assets.com/b2099bc1fa9814883995fa2db460591df52c015bd4a40d59d786a306310cbeee/image-png/image.png)

**Total time spent: 2h**

# December 9, 2026: Added BMS, Battery percentage checker, boot swich

Today, I thought I was ready to start routing the PCB oh boy was I wrong. Before starting the routing I had to get my schematic sanity checked.

******************* **AI USAGE DISCLOSURE** *******************

I used GEMINI to get my schematic sanity checked. The following are what were flagged.
- Missing boot button -> Added a boot button
- The previous LDO can only handle up to 250mA -> changed it to AP2112K (600mA) since I am using Wifi
- Suggested using 4.7K Ohms for I2C -> kept at 10K Ohms since I am using different I2C buses at 100KHz

*********************************
I also had one of my friends check it, He suggested adding a BMS like TP4056 to charge the battery when it is plugged in to USB-C and a battery percentage checker. He also told me to add a 1uF capacitor to VIN and VOUT of LDO (it was written in the datasheet but I completely forgot T_T  )) and remove the OLED screen which I did because right now it serves no purpose and takes up way too much space in layout (I want to make it as small as possible).

For the battery percentage checker we can use ADC, however even with 12-bit attenuation the maximum we can read is 2.7V So using a voltage divider to read V_battery/2 which can then be multiplied by 2(in firmware) to get the battery voltage.

Adding the TP4056 wasn't really hard since there was a reference diagram. There was one tricky part though, the symbol contained 9 pins even though the pinout in the data sheet didn't mention any 9th pin, looking at the footprint, I was able to deduce that it is a ground plane and finally connected the ninth pin to ground.

After all this, I though my schematic was ready and I wanted to get started with routing. I thought I had assigned net classes for all the wires but I had not and spent most of my time assigning net classes to differential pairs, I2C wires etc... I also realized I can assign colour to a netclass to make it more readable and understandable. 

I also added test points for all the pins that were free on the esp32s3 for debugging purposes. I initially thought that there was no symbol (I didn't know what it was called) so I made my own symbol and assigned a testpoint footprint 2x2mm. Although I was able to update the PCB from the schematic I was having warnings and the test points had no rat lines. I was able to fix this by changing the symbol to have a bidirectional wire (I think I only drew a line that was not a wire) that fixed the problem.


Here is the schematic for now, Hopefully I can get started with routing tomorrow.
![](https://fabricate.hackclub-assets.com/c8c207ceeebe1104f487a180413f60ce5f871c7b7a8572a24e6c20400a2289ad/image-png/image.png)
![](https://fabricate.hackclub-assets.com/5acd041d4f39c93eeebcdaba08def6142d19b12ae9eea51445a14c600d26c9ab/image-png/image.png)
![](https://fabricate.hackclub-assets.com/7e5d0c9ff33878650967930b87742daba07d649f95bf75dd1988091b473734d8/image-png/image.png)
![](https://fabricate.hackclub-assets.com/871bdc11f0a81ded2a9de7ce88af29a7fc9bc81bf05cd1872834ad8041666213/image-png/image.png)

**Total time spent: 2h**

# December 12, 2026: Laid out the PCB and Routing of the PCB

Today, I was able to complete the layout (spent most of time thinking of a good layout) and routed the signals. The PCB was slightly bigger than what I had in mind mostly because the resistors and capacitors are bigger than the actual ICs T_T. I also made minor tweaks to the schematic so that routing of the PCB is easier and the components fit nicely. I also learned that you could place components at the back So I placed all the debug/test points at the back to achieve a sleek design. I initially made a mistake in routing the Differential pair of the USB; I chose the D+ and D- that were farther apart but I later fixed it. I am going to be using 3v3 plane at the top and GND plane at the bottom. I added a zone fill for VBUS since all the components are together and it reduces the inductance.

Here is the schematic and the PCB for now,
![](https://fabricate.hackclub-assets.com/2102d1ebf98211ac148d83257e1e4ad7a9f9d6cd8931bef93c6f232faf72289a/image-png/image.png)
![](https://fabricate.hackclub-assets.com/4c9c6953e7fa8d83a8b3ad5d9a9785dfc1927652e8a4d2b47e52ab3111308a07/image-png/image.png)
![](https://fabricate.hackclub-assets.com/7ba84df73438335431ae1224971381003841cafe219d07df4ff32df79b3d7146/image-png/image.png)
![](https://fabricate.hackclub-assets.com/03c590207b45bc910984da26817ce7975847a220c9bd45a7c484502b2e69a643/image-png/image.png)

PS: I am really happy with how this turned out especially after arranging bunch of components and routing them and achieving something that actually looks like PCB :)

**Total time spent: 5h**

# December 12, 2026: Routed the grounds, Fixing DRC errors

Today, I routed the grounds of the PCB it was pretty easy since all the grounds were to close to each other and I used the zone fill option and multiple vias (my bottom copper layer is ground) to connect them. I was pretty happy until then, since I was nearing the end of my routing and I just had to add all the test pads in their designated areas. I ran DRC oh boy...... I had 204 errors most of which were me taking the annular ring size wrong, It was a pretty easy fix since Kicad has a selection filter which I used to select all the vias and increase the size of the annular rings. There were still 46 errors which I have to fix tomorrow. (Like seriously what is the point of constraints if you are gonna allow me to do them and complain after routing???) 
![](https://fabricate.hackclub-assets.com/6425a68b0dae1428d8dce0ea5bf74e783206bea9fdaa5a971ddbdf5211d7109d/image-png/Journal.png)
TT_TT
![](https://fabricate.hackclub-assets.com/a68c98cb8a5e979f1af27d6776bf8ff7485ba941db07e8c0b5f13b8295c3b69d/image-png/image.png)

**Total time spent: 1h**

# December 14, 2026: Fixed DRC errors, PCB completion 

Today, I started by fixing all the errors and warnings (mostly based on silkscreen) that popped up in DRC. It wasn't really that hard but time consuming since I just had to move some many traces here and there so I can obey the constraints. However there were some exceptions to those errors so I excluded them with a comment. Here are the exclusions: 
![](https://fabricate.hackclub-assets.com/032947d8919f64d1022751906f7a85038ca49835c1cfd8ecc7cbdeea4b0bdb49/image-png/image.png)
![](https://fabricate.hackclub-assets.com/0b5c9417be2e1dafede47e2b361c44b320cde2a09841d42260e8cf85bf3bfb01/image-png/image.png)

After the completion of fixing of the DRC errors, I mapped all the remaining test/debug points at the bottom of the PCB and added curved edges to the PCB so It looks neat and refined. The final dimensions of the PCB came out to be 68.4 x 34.1 mm which is bigger than I intended Since I was hoping to make it as big as a esp32 s3 devkit (approx. 60x 25 mm) but it can't be helped since I am using 0805 caps and resistors which are pretty big compared to 0402. 
I plan on writing the firmware tomorrow. I am yet to learn the math behind Kalman filter for sensor fusion (If it is too hard then I will probably use an external library) and the enclosure will hopefully be made by the day after tomorrow. 
Here is the Schematic, layout and the 3D view of the PCB
![](https://fabricate.hackclub-assets.com/3d4ac4ec44a6535229bd5655f6ccfb234a1d22fb2dce122d269cf4d42d318293/image-png/image.png)
![](https://fabricate.hackclub-assets.com/a685faf449b56a8daaa9bb898fcbc19a8c7447eb979aa7db10b88feff10af97e/image-png/image.png)
0 errors and 0 warnings YAY!!!! :)
![](https://fabricate.hackclub-assets.com/dcd8bd9f15efff4feeee42dfd1610593a737a194be9576aef431a36af5a1336d/image-png/image.png)
Layout of the test points at the bottom, the reference indicating the gpio number (g40-> GPIO NUM 40).
![](https://fabricate.hackclub-assets.com/54608f334e7f6db8fa6f9156a4ed309289bd8e29e2b7e80b8de96a9c93b1bc58/image-png/image.png)
![](https://fabricate.hackclub-assets.com/158c1c30b84113c52c03b2951525d24d2be718817f37fbd57823c63fdc435b7c/image-png/image.png)

**Total time spent: 1h 30m**

# December 20, 2026: Added the ADC, I2C, Fusion algorithm drivers (Firmware)

The past few days I have just been trying to learn the math behind good sensor fusion algorithms especially the Kalman filter but the math behind them is more complicated than expected (It also has parts of probability which I don't feel comfortable with) so I gave up and decided to use an external library. The library I am using is from Xiotechnologies [https://github.com/xioTechnologies/Fusion](https://), It actually uses AHRS algorithm that works pretty similar to Kalman filter i.e. uses a variable to trust one of the readings more than the other. This reduces the drift from the gyro (since it is integrated) and maintains stable readings throughout. I am going to calibrate the HardIronOffset for the gyro and magnetometer directly using the hardware since both of the ICs have registers that support it. SoftIron Offset is managed by firmware using the library. The Analog digital converter and I2C drivers, I have already worked with so it was pretty easy. I just have to add the wifi driver, calibrate the sensors and make the functions freertos tasks with proper function parameters.

![](https://fabricate.hackclub-assets.com/6b6ce367884db834a2262463dac75752c03f40eca095598aefbe1862aa461497/image-png/image.png)
![](https://fabricate.hackclub-assets.com/803689e91c2f553623c5bcb23cac33d70b54af1118e6ff776026b810a79d5438/image-png/image.png)
![](https://fabricate.hackclub-assets.com/5ccfbd129c8a3c84bd008189651f622dbdfbc0e7e34874dae582a65c503cec08/image-png/image.png)
![](https://fabricate.hackclub-assets.com/2ce345daddac3290fb670418dfc9620db1a05595b09223ed355cd410ad5faf61/image-png/image.png)

**Total time spent: 1h 30m**

# December 30, 2026: Completed the code, Made enclosure

**MINOR CHANGES TO THE PCB**
- replaced the 10K pullups for I2C with 4.7K so fast speed mode is supported
- Added two through hole terminals for battery.
- Replaced the II2MDCTR (out of stock) with LIS2MDLTR (has the same pinout, footprint and capabilities)   
Here is the updated schematic, and PCB
![](https://fabricate.hackclub-assets.com/70565af469b6e9e84a1aef32173fd91d3425b5609f02bbfc38fda6b278daf0c7/image-png/image.png)
![](https://fabricate.hackclub-assets.com/8b97ae10ec49460f8421a7b419ec179f58149af1137101bc68c1860d9a9b7dc8/image-png/image.png)
![](https://fabricate.hackclub-assets.com/febd1f1abdc04af5f14a0aea9853131cf1daaeb6aaaf437c313c6f83df37fe24/image-png/image.png)






I have been working on the code for the past few days, I have moved all the I2C initialization and ADC initialization to separate functions, Scaled the data from the 16-bit registers from sensors according to the default values given in their respective datasheets. The firmware for wifi was proving to be quite difficult in comparison since there are no simple clients for it. I don't want to use HTTPs client since it is very slow and has very high overhead, I thought about UDP but it doesn't preserve the order and has packet loss. So in the end I have decided to raw dog it with TCP and send packets. I forgot to mention this but the firmware consists of two tasks- The reading from sensors and obtaining the data from AHRS algorithm and the second task to send the data using wifi. These data from one task to the other will be sent using a queue. The wifi event handler and wifi initialization as station are very standard and directly taken from examples with minor tweaks(0.5Hr spent coding, I spent most of my time watching videos on wifi)
![](https://fabricate.hackclub-assets.com/32ee67e08818854e0213fe504ce75968d8f73e180cc59bedfdedbed0fe3cb5e2/image-png/image.png)
![](https://fabricate.hackclub-assets.com/70dc11ce14ec77fa8ee73e03f0382e13ce45c7d3b7fdc1398141ade65440de96/image-png/image.png)
**NOTE:** The code is not completely done just yet since many arrays and sample rate is to be determined experimentally. The code may also have some mistakes since I don't have hardware to check but it was done to the best of my abilities.  

Today, I completed the enclosure for the PCB (I regret not having lapsed this since I don't know what to journal about this, So I am just gonna take you through the enclosure). The enclosure has 3 parts the lid, the battery holder and the battery cap. The top lid will be fitted using M2 screws, The battery holder is 70mm in length (excluding the cap), A standard 1s LiPo(18650) is ~66mm in length leaving us just enough space for the wires. The battery holder also has a cavity the directly leads to +BATT and GND to connect the battery I was initally planning to directly connect the wires to the corner plated mounting holes but it was proving quite difficult so in the end I added two more holes for the battery. The bottom lid is also to be fitted using M2 screws. (4Hrs)

![](https://fabricate.hackclub-assets.com/be18766f2dbad780b319ca1386d40dad3173d3b679d99d70bda495dfac54d49f/image-png/image.png)
![](https://fabricate.hackclub-assets.com/30e0c8a166849abf3295e7a70748776f72f11b08a890ce232b8926e967f5cff6/image-png/image.png)
![](https://fabricate.hackclub-assets.com/92616cddc097029541f1ea3be147216693ab51fc452e59c38095739d49d5ba78/image-png/image.png)
![](https://fabricate.hackclub-assets.com/a338fe1152ce0391f7cfa9ae03d88350ca544abe92132a3c9ea0faff87574764/image-png/image.png)

**Total time spent: 4h 30m**

# December 30, 2026: Finished the BOM, Generated gerber etc. Submitting project

Today, I finished all the requirements for submitting the project for review such as adding a README, making a BOM, and generating the Gerber files. Making the BOM took the most amount of time, I initially got all my parts in lcsc.com but the shipping was way too high approx. 40$, So I spent some time searching for good alternatives for my country. I found lcscindia.com to be a very good alternative, and they had all the parts with the same LCSC ID, so it was very easy to get all the links to each part as well. I also added in an extra magnetometer and IMU just in case since I am hand soldering it (will probably use heat gun). I also got solder paste and solder flux since I don't have both of them and some M2 screws for the enclosure. I am using Lion circuits for the PCB and the total is ~$11 with shipping. The grand total for this project is $72.32.  
The generated Gerber.zip in gerber viewer.
![](https://fabricate.hackclub-assets.com/320ef16036f3eec03285c5ea2973f076fd07c4265e5f428a8aa485c62231a424/image-png/image.png)
The PCB in Lion Circuits (from the generated gerber.zip)
![](https://fabricate.hackclub-assets.com/dcd65974babd4059beea65999bd9fa0a44f655c6527f47133606fcc56016c810/image-png/LionCircuits-top-2D%20%281%29.png)

The BOM  
![](https://fabricate.hackclub-assets.com/bf13559448e645ecc77046a64554f82aef51cd67d4d6d812ab963bc039600187/image-png/image.png)

**Total time spent: 2h**

# Final notes 
Final me here, I just wanted to clairfy some things you might have been confused about while reading the journal  

I initially wanted to make a fluid simulator as a beginner project(then move onto motion tracker) that uses an OLED screen to show the fluid depending on the orientation along a single plane, this would be quite simple as all I needed to do was check if the plane we are in and gravity are perpendicular if yes then make sure surface is normal toward the direction of gravity. As I kept learning I realized that simple motion capture devices aren't that hard to make and I decided to completely pivot from fluid simulator to motion tracker that is why you would see the addition and removal of certain components. Overall, I am very happy with how this turned out to be and I learn quite on lot while making this PCB (Also raging while reading datasheets and realizing you got wiring completely wrong).