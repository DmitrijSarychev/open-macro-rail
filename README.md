# Open Macro Rail

An open-source automated macro photography rail for focus stacking.

The project is designed to automate the movement of a camera through a series of positions, allowing hundreds of focus-stacked photographs to be taken without manually moving the camera.

> **Project status:** Working prototype — approximately 98% complete.
> The prototype has already been used to produce consistent focus-stack photographs. A more reproducible version is currently under development.

## Why?

Focus stacking requires taking many photographs at slightly different focus positions.

Commercial motorized macro rails exist, but they can be surprisingly expensive. This project started as an engineering experiment to build a simple, inexpensive alternative using readily available components.

The main goals are:

- Keep the electronics inexpensive.
- Use readily available components.
- Make the design reproducible.
- Keep the firmware simple.
- Release the complete design as open source.
- Make the project accessible to hobbyists who want to experiment with automated focus stacking.

I am not aiming to build a high-end commercial photography product. The main goal is to build something useful, document it properly, and make it possible for other people to build their own.

## Features

- Automated focus-stacking sequence
- Configurable start and end positions
- Configurable number of photographs
- Automatic calculation of movement between photographs
- Adjustable stabilization delay
- Adjustable exposure delay
- Bidirectional movement
- Manual positioning mode
- Rotary encoder control
- Colour graphical display
- Camera trigger through a simple wired remote interface
- STM32-based firmware
- Open-loop stepper control
- 100 mm prototype travel
- Approximately 200–250 PLN estimated component cost for the reproducible version

## Hardware

### Controller

The prototype uses a **KAmod BlackPill STM32F411CE** development board.

The STM32F411 was selected because it provides substantially more processing power and memory than the older STM32F103-based boards I initially considered.

It also provides a hardware floating-point unit and DSP instructions, which are useful capabilities for future development.

Interestingly, the complete BlackPill module was approximately **36 PLN**, while a bare STM32F411 MCU was approximately **38 PLN** at the time of selection.

Using the complete module therefore made sense both financially and from a development standpoint.

### Main controller specifications

- MCU: STM32F411CE
- Core: ARM Cortex-M4
- Clock: 100 MHz
- Firmware language: C
- Development environment: STM32CubeIDE / CMake
- Debugging: SWD / ST-Link

### MCU Peripherals

The current firmware uses the following STM32 peripherals:

| Peripheral | Function |
|---|---|
| TIM1 CH1 | Stepper STEP PWM |
| TIM2 CH1/CH2 | Rotary encoder |
| TIM3 CH1 | Display backlight PWM |
| TIM4 | Encoder processing |
| TIM5 | Stepper acceleration/deceleration |
| SPI1 | Display |
| GPIO / EXTI | Buttons |

## Stepper Driver

The prototype uses a **TMC2130 V1.3** stepper driver.

The main reason for selecting the TMC2130 was its relatively low cost combined with quiet operation using StealthChop.

The driver is currently controlled using:

- STEP
- DIR

The SPI interface is connected but is not currently used for active runtime configuration.

The current prototype uses **true 1/16 microstepping**.

I initially considered drivers advertised as providing 1/256 microstepping, but discovered that much of this is interpolation rather than actual 1/256 positional microstepping.

For this application, true 1/16 microstepping proved to be sufficient.

A TMC2226 is being considered for a future revision because of its UART interface and additional features.

---

## Motion System

The prototype uses:

- NEMA17 stepper motor
- Approximately 1 A motor current
- M6 × 1 mm lead screw
- Linear ball bearing rail
- Flexible aluminium motor coupling

The reproducible version is designed around a smaller:

- NEMA11 stepper
- Approximately 0.6 A
- Integrated motor/lead-screw/linear-bearing rail

The reproducible rail is based on an inexpensive commercially available linear rail assembly containing:

- Aluminium housing
- Linear bearing
- Trapezoidal lead screw
- Brass nut
- Integrated NEMA11 motor

The rail costs approximately 60 PLN from Chinese suppliers.

The prototype has **100 mm of travel**.

Rails with different travel lengths are also available, so the basic design can potentially be adapted to approximately 50–300 mm travel.

---

## Step Resolution

With:

- 1 mm lead screw pitch
- 3200 commanded microsteps per revolution

the theoretical commanded movement per microstep is:

**0.3125 µm**

This is a **commanded step resolution**, not a measurement of mechanical accuracy or repeatability.

The actual mechanical accuracy depends on factors such as:

- Lead screw accuracy
- Backlash
- Bearing movement
- Frame rigidity
- Motor behaviour
- Microstepping linearity
- Mechanical loading

I currently do not have measurement equipment capable of characterising these effects accurately.

No significant backlash has been observed during practical testing.

---

## Motor Speed

The highest tested step frequency is approximately **5 kHz**.

Above this frequency, the motor began to lose steps.

Maximum motor RPM is not particularly important for this application. Focus stacking requires controlled small movements rather than high-speed travel.

---

## Display

The prototype uses a:

**Waveshare 1.47" colour SPI display**

Resolution:

**320 × 172 pixels**

The display was selected mainly because it was inexpensive and readily available.

The display interface currently operates at approximately **50 Mbit/s SPI**.

The UI was written specifically for this project rather than using a graphical framework.

---

## Display Memory

One of the more difficult problems during development was the display framebuffer.

A complete framebuffer was initially attempted, but this caused memory problems and eventually HardFaults.

The current implementation uses approximately one quarter of the screen framebuffer at a time.

The quarter buffer requires approximately:

**27.5 KB**

The screen is updated in quarters rather than keeping the entire framebuffer in RAM.

I also modified the original Waveshare display library so that pixels are loaded into a buffer and transferred in bulk instead of being drawn individually.

This removed the visible "drawing" effect during screen updates and made the display appear to refresh instantly.

The current implementation does not use DMA.

## User Interface

The controller has:

- UP button
- DOWN button
- RETURN button
- ENTER button
- Rotary encoder

The encoder is used for numerical values such as:

- Position
- Number of photographs
- Delays
- Other configuration values

The encoder provides a much smoother interface than trying to change positions using buttons alone.

---

## Manual Mode

Manual mode allows the user to position the camera manually.

Available movement increments include:

- 10 mm
- 1 mm
- Smaller increments
- Down to the theoretical microstep resolution

The display shows the current position.

UP and DOWN select the movement increment.

The rotary encoder moves the camera.

---

## Automatic Mode

Automatic mode performs a complete focus-stacking sequence.

The basic procedure is:

1. Set the initial position.
2. Set the final position.
3. Select the number of photographs.
4. Start the sequence.
5. The rail moves to each required position.
6. The system waits for stabilization.
7. The camera is triggered.
8. The system waits for the exposure delay.
9. The next position is calculated.
10. The process repeats.
11. The rail returns to the original position when finished.

The distance between photographs is calculated from the selected start and end positions and the number of photographs.

There is currently no direct "distance between photographs" setting.

---

## Settings

The current settings include:

- Stabilization delay
- Exposure delay
- Steps per revolution
- Button debounce delay

Persistent settings storage is planned for a future revision.

---

# Firmware

The firmware is written in **C**.

The current architecture is deliberately simple:

- Superloop
- Interrupt-driven peripherals
- Hardware timers
- Simple state machine for the UI
- Separate source files for major functional areas

The compiled firmware is approximately **30 KB**.

The UI menu is implemented as a state machine divided into states and substates.

The automatic focus-stacking sequence itself is intentionally simple.

Conceptually it performs:

```text
    move to next position
    wait for stabilization
    trigger camera
    wait for exposure
    increment photo counter
    repeat until done
    return to initial position
```
# Mechanical Design

The mechanical design was created in **Onshape**.

The prototype enclosure was printed using:

- Bambu Lab P1S
- Black PLA

The complete system with camera weighs approximately:

**1 kg**

The intended camera payload is approximately:

**0.5 kg**

The camera mount uses the standard:

**1/4" camera mounting screw**

A lens support may be added in a future revision.

The prototype required a custom motor adapter and camera mounting link.

The reproducible version is designed to minimise the number of custom mechanical parts by using an inexpensive integrated motor/rail assembly.

---

# Electronics

The first prototype was built using perfboard.

This was useful for rapid experimentation but is obviously not ideal as a reproducible design.

The next version will use a dedicated PCB.

The prototype power supply is:

- 12 V DC
- 2 A
- Generic 230 V AC wall adapter

The main electronics are powered from this supply.

---

# Development Story

The project started as a one-off engineering experiment rather than as a planned open-source product.

The development process roughly followed:

1. Build the basic electronics.
2. Get the stepper motor working.
3. Implement the display.
4. Build the basic UI.
5. Implement camera triggering.
6. Implement automatic movement.
7. Test focus-stacking sequences.
8. Design and print an enclosure.
9. Improve the mechanical arrangement.
10. Convert the one-off prototype into a reproducible open-source design.

The prototype was initially quite clunky.

It worked, but the electronics were mounted on perfboard and the mechanical arrangement was not particularly elegant.

Once the basic system proved that it could actually produce useful focus stacks, the project evolved into something intended to be reproducible by other people.

---

# Interesting Engineering Problems

## Display Memory

The display framebuffer caused one of the most interesting debugging problems.

The build analyzer suggested that only a relatively small portion of RAM was being used, but attempting to use a complete framebuffer resulted in memory problems and HardFaults.

The eventual solution was to use a quarter-screen framebuffer and transfer the screen in sections.

This also made the display implementation considerably more predictable.

---

## Microstepping

The project also changed my understanding of microstepping.

I initially considered drivers advertised as having 1/256 microstepping.

After looking more closely at how the drivers actually operate, I realised that the advertised resolution was based partly on interpolation.

The project therefore settled on true 1/16 microstepping for the prototype.

---

## Motor Control

Getting the stepper motor to accelerate and decelerate reliably was another part of the development process.

The current implementation uses hardware timers to generate the step signal and control acceleration/deceleration.

The motor was tested up to approximately 5 kHz step frequency before step losses became noticeable.

Maximum motor RPM is not particularly important for this application. Focus stacking requires controlled small movements rather than high-speed travel.

---

# Testing

Testing is currently performed using a working camera setup and an external tester.

The prototype has already produced usable and consistent focus-stack photographs.

The tester provides feedback on:

- User interface
- Movement behaviour
- Sequence operation
- Practical usability
- Bugs and unexpected behaviour

The prototype is currently approximately **98% complete**.

The remaining work is primarily refinement rather than proving that the basic concept works.

# Current Limitations

The current prototype deliberately keeps the control system simple.

There is currently:

- No homing procedure
- No limit switches
- No motor encoder
- No step-loss detection
- No closed-loop position feedback
- No camera feedback
- No persistent settings
- No watchdog
- No advanced error handling
- No wireless communication
- No automatic camera configuration

The system is therefore fundamentally an **open-loop motion controller**.

This is considered an acceptable compromise for the current project because the application does not require industrial-grade positioning accuracy.

---

# Reliability and Safety

The current firmware does not implement extensive fault handling.

For example, it does not currently detect:

- Mechanical obstruction
- Motor stall
- Lost steps
- Camera failure
- Unexpected power loss

The project should therefore be considered experimental equipment rather than safety-critical machinery.

Do not rely on it for unattended operation where failure could damage expensive equipment.

---

# Reproducible Version

The next version is intended to make the project easier to reproduce.

The goal is not to manufacture a large commercial product.

Instead, the aim is to make the design inexpensive enough that an individual hobbyist can build one without spending hundreds of dollars on specialised macro equipment.

People who do not have the tools or time to build one themselves could potentially have one assembled for them, but the complete design will remain open.

---

# Planned Development

The following improvements are planned:

- Dedicated PCB
- Complete BOM
- Test reproducible rail assembly
- Firmware cleanup
- External Flash memory
- Store graphics on external Flash
- Experiment with direct DMA transfers from external Flash to display
- Persistent settings
- Improved user interface
- More convenient firmware update mechanism
- Improve component availability
- Reduce the number of custom mechanical parts
- Stability testing
- Additional testing of the reproducible mechanical design
- More polished documentation

# Possible Future Improvements

Some ideas are being considered but are not currently part of the core design:

- TMC2226 driver
- UART configuration of the stepper driver
- Improved stepper diagnostics
- Limit switches
- Homing
- Additional display options
- Larger travel ranges
- Improved camera compatibility
- Additional automation features

Camera-specific communication is deliberately not a current priority.

Different camera manufacturers use different electronic interfaces and protocols, while the simple wired-trigger approach already provides the functionality required for the project.

---

# Open Source

The intention is to release the complete project.

The repository is intended to eventually contain:

- Firmware
- Source code
- Schematics
- PCB design
- CAD files
- 3D-print files
- Bill of Materials
- Assembly information
- Documentation
- Photos
- Example configurations

The project is being developed with reproducibility in mind rather than keeping the design as a personal one-off prototype.

---

# What I Learned

This project started primarily as an embedded development experiment.

Some of the more useful lessons were:

- Microstepping specifications require careful reading.
- RAM usage in embedded systems can be less obvious than build reports suggest.
- Display libraries designed around individual pixel operations can become a bottleneck.
- A simple framebuffer strategy can dramatically improve display performance.
- Cheap development boards can sometimes be more economical than individual MCUs.
- Mechanical design matters just as much as firmware when building a motion system.
- A prototype that works is very different from a design that someone else can reproduce.
- Open-loop control can be perfectly adequate when the application requirements are understood and kept reasonable.

The project also provided a useful opportunity to combine:

**embedded firmware + electronics + motion control + mechanical design + user interface + 3D printing**

into one complete system.

---

# Current Status

### Prototype

**Working**

- Motor control
- Manual movement
- Automatic focus stacking
- Camera triggering
- Display
- User interface
- Enclosure
- Real-world focus-stack testing

### Reproducible Version

**In development**

- Mechanical design
- Dedicated PCB
- BOM
- Component validation
- Firmware cleanup
- Documentation

---

# Acknowledgements

This project uses components and development resources from various manufacturers and suppliers.

Particular thanks go to:

- Waveshare for the display hardware and example resources
- STMicroelectronics for the STM32 ecosystem
- Trinamic / Analog Devices for the TMC stepper-driver technology
- The open-source embedded development community

Third-party software and library licenses will be documented separately before release.

---

# License

The project is intended to be released as open source.

The final repository will specify appropriate licenses for:

- Firmware/software
- Hardware designs
- CAD files
- Documentation

Third-party libraries and resources remain subject to their respective licenses.

---

# Disclaimer

This is an experimental open-source project.

The hardware and firmware are provided for experimentation and personal use.

No guarantee is made regarding:

- Mechanical accuracy
- Positioning repeatability
- Long-term reliability
- Camera compatibility
- Safe unattended operation

Use appropriate precautions when operating the system with expensive cameras or other equipment.

---

# Project Goal

The ultimate goal is simple:

**Build a useful macro rail, make it inexpensive, document how it works, and let other people build one too.**
