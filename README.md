**ArtnetNode-C5** is a lighting controller built around the brand-new STM32C5 NUCLEO-C5A3ZG development board. It integrates seamlessly with open-source lighting sequencers such as xLights, allowing you to design, animate and play your own lighting shows.

The controller operates as an Art-Net node on a local Ethernet network, driving strings of addressable LED pixels (sometimes referred to as pixel bullets). Lighting applications such as xLights can automatically discover the controller by sending ArtPoll messages.

![xLights streaming ArtNet DMX sequences](doc/images/xlights_seq.JPG)
﻿
The current implementation receives ArtDmx packets over UDP and supports two DMX universes. This allows up to 340 RGB LED pixels to be individually controlled at refresh rates of up to 40 frames per second.

The STM32C5 has considerably more processing power and memory available than this proof of concept currently requires. The implementation is deliberately kept relatively simple for now. The goal is to demonstrate the capabilities of the platform and, hopefully, encourage others to join in and contribute to future development.
﻿
﻿![DMX sequences to 100 pixel with 40fps](doc/images/proto2.jpeg)

**The reason and why the STM32C5?**

A while ago, I started experimenting with Christmas tree lighting. I bought quite a few 5V IP64-rated pixel strings using WS2811 RGB LEDs and started browsing the internet for inspiration and ideas.

I soon discovered a community of enthusiasts using the xLights sequencer to design and program elaborate lighting shows for Christmas, Halloween and just about any other occasion. Setups range from a few LED strings to completely over-the-top installations covering entire houses and gardens.
My family raised a few eyebrows when I started sharing my plans. I reassured them that I would keep things reasonably small. Just the Christmas tree, of course. (Yeah, right!)

Then ST announced its STM32Cube Innovation Challenge, featuring a NUCLEO development board equipped with an Ethernet interface. That seemed like the perfect opportunity to build an Art-Net lighting controller as a proof of concept.

I quickly found myself immersed in the world of STM32CubeMX 2, HAL2, lwIP, Art-Net, Wireshark (analysing both network traffic and Art-Net packets) and DMA controllers driving PWM signals.

A big thank you to ST for supplying the NUCLEO board for this project!

**Why the NUCLEO-C5A3ZG?**

The NUCLEO-C5A3ZG provides an integrated Ethernet MAC and PHY, with a standard RJ45 connector, making it an excellent starting point for an Art-Net node. It also offers plenty of RAM and processing power to receive, parse and process Art-Net DMX streams containing the individual RGB values for each pixel.

Another important feature of the STM32C5 is its rich set of peripherals. I use DMA to drive the PWM output, ensuring highly accurate and consistent timing when transmitting pixel data to the LEDs. This is particularly important for protocols such as WS2811, where timing tolerances are relatively tight.
﻿
﻿![STM32C5 toggling i/o using dma and pwm @800kHz](doc/images/SDS2504X_Plus_PNG_4.png)

For this proof of concept, I used outdoor-rated WS2811 LED pixel strings with an 800 kHz data rate. The implementation is designed with flexibility in mind, so support for other LED types and their respective timing protocols can be added in the future.

The setup

**Firmware architecture**

The firmware is developed using the STM32CubeMX2 ecosystem, which generates the Hardware Abstraction Layer (HAL v2), peripheral configuration and supporting initialization code. This provides a solid foundation for working with the STM32C5, a rather complex microcontroller with an extensive range of peripherals and configuration options. The application itself is entirely written in C.

**FreeRTOS**
﻿
﻿![FreeRTOS tasks](doc/images/RTOS_arch.JPG)

The networking functionality is built around the lwIP TCP/IP stack, running alongside FreeRTOS. The firmware is divided into three dedicated tasks:

Network task: Handles Ethernet communication using lwIP. It responds to Art-Net ArtPoll requests with ArtPollReply messages, enabling automatic discovery by lighting software. It also receives and parses incoming ArtDmx packets and stores the received universe data in double-buffered memory.
Pixel driver task: Takes the received Art-Net data and drives the LED pixel strings using PWM and DMA. The pixel data is continuously shifted out to the WS2811 LEDs at their required 800 kHz data rate. DMA handles the actual data transfer from memory to the PWM peripheral, freeing the CPU from having to manage every individual bit. This ensures consistent timing while the processor remains available for networking and other tasks.
Logger task: Provides diagnostic output during development. It periodically sends informational messages, warnings and errors to the virtual COM port exposed through the USB-C interface. I usually keep a PuTTY terminal open to monitor the firmware's operation and troubleshoot issues.
﻿
﻿![ArtNet monitoring using the Wireshark application](doc/images/artnet_wireshark.JPG)

In addition to the Art-Net protocol handling, an embedded HTTP web interface has been added for basic configuration and live monitoring. All user settings are stored directly in the microcontroller's Flash memory, ensuring they persist across power cycles. To aid with troubleshooting and verification, the web page features a status indicator showing when live DMX packets are actively being forwarded to the LEDs, along with a real-time FPS counter displaying the current framerate.
﻿
﻿![Webpage for basic monitoring en settings](doc/images/webpage.JPG)

**Hardware**
﻿
﻿
![Straightforward levelshifting  to 5V and low impedance driver](doc/images/proto.jpeg)

The hardware setup itself is relatively straightforward. The STM32C5 GPIO outputs operate at 3.3 V, whereas the WS2811 pixel strings expect a 5 V logic signal at their data input. I therefore used a suitable logic-level converter (74HCT02) from my junk box to translate the 3.3 V signal to 5 V.
Because the data signal travels over relatively long wires, a low-impedance driver is important to maintain signal integrity. I also added a small series resistor to the data line to help damp signal reflections and reduce ringing. In a final design a 74AHCT125 is a good choice.
﻿
﻿![NUCLEO-C5A3ZG Arduino mount pixeldriver schematic](doc/images/hdwr_schematic.JPG)

Addressable LED pixel strings are available in several supply voltage variants, typically 5 V, 12 V and even 24 V. Using a higher supply voltage reduces the current for a given power level, which in turn reduces voltage drop across long power cables. This makes power distribution easier and reduces the need for additional power injection points along the LED strings.

These pixel strings can draw a considerable amount of current, especially when displaying full white. A single pixel will consume approximately 50 mA, meaning that 200 pixels could draw as much as 10 A when fully illuminated.

In my setup, only 5 V pixel strings were available, so I powered the LEDs using a separate 5 V / 10 A Mean Well power supply. The NUCLEO board itself is powered independently through its USB-C connection. The LED power supply and the NUCLEO board share a common ground to ensure that the data signal has a proper reference.

**I used AI. Was it useful and why?**

As an EE lecturer, I see students using AI tools more and more in their daily work. I agree that AI can significantly speed up development, but only if you know what to expect and have enough technical knowledge to evaluate the results.

So, how did AI perform during this proof-of-concept project?

One of the first challenges was the STM32C5 and its NUCLEO board, which use the new STM32CubeMX2 ecosystem (version 2). I quickly discovered that many AI-generated answers were still based on the previous version. This often led to dead ends, outdated instructions and code that simply didn't work with the new environment.

For generating code and finding my way through the details of STM32CubeMX2, AI was therefore not particularly helpful. ST's own example projects turned out to be much more useful, although understanding their structure and implementation still took some time.

On the other hand, AI performed remarkably well when analysing communication protocols, interpreting datasheets and reviewing code. These are areas where it can be a valuable development assistant.

As we already know: AI is a powerful tool, provided you have enough technical knowledge to judge its output. If you already understand what you are trying to achieve, for example configuring PWM with DMA, you can recognise incorrect suggestions and steer the process in the right direction.

But if you don't know what to expect, whether you are an experienced developer working outside your area of expertise or a student just starting out, AI can easily lead you down the wrong path. To conclude: AI can accelerate development, but it cannot/will replace engineering judgement.

**Status and results**

The result so far is a stable, working Art-Net controller capable of driving two universes of addressable LED pixels. It integrates nicely with xLights and has proven to be a solid starting point for further development.

But this is only the beginning. There are plenty of possibilities to explore:

* Multiple outputs: Supporting multiple independent LED pixel outputs.
* Standalone operation: Storing DMX sequences in external flash memory and playing them back without a network connection. The NUCLEO board even has an M.2 interface that could open up some interesting possibilities!
* Display and controls: Adding a small display for status information, configuration and manual control. Added a basic http webp[age for basic status and settings.
* More LED types: Supporting other addressable LED protocols, LED strips and dot-matrix displays.

In the meantime, I'm taking a closer look at FreeRTOS, particularly task scheduling, synchronization and timing behaviour. I suspect there is still room for improvement in how the different tasks interact. That's very much work in progress!
﻿
﻿![xLights puts out an ArtNet DMX message every 50ms (20fps), DMA updates all pixels every 50ms](doc/images/SDS2504X_Plus_PNG_6.png)

All source code is available on GitHub in the link below. Feel free to explore it, experiment with it, and contribute ideas or improvements. I'm particularly interested in seeing where others might take this project.

Happy coding, and let the lights shine!

Quick links: 
* [Art-Net home page](https://art-net.org.uk/)
* [xLights home page](https://xlights.org)
* [NUCLEO-C5A3ZG overview](https://www.st.com/en/evaluation-tools/nucleo-c5a3zg.html)
