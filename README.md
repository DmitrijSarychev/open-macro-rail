# Open Macro Rail

A low-cost, STM32-based automated positioning system for macro photography and focus stacking.

The project combines embedded firmware, stepper motor control, a custom graphical user interface, camera shutter synchronization and a 3D-printed electronics enclosure.

**Project status:** V1 functional prototype - completed, deployed and used for macro photography.

---

## Project Overview

Macro photography at high magnification produces images with a very shallow depth of field. Focus stacking addresses this limitation by combining multiple photographs taken at different focus positions.

Manually repositioning the camera or photographed object between individual exposures is time-consuming and difficult to reproduce consistently.

Open Macro Rail automates this process by controlling a motorized linear rail and synchronizing its movement with the camera shutter.

The project was initiated following a request from a macro photography enthusiast and developed as an independent personal engineering project.

## Design Objectives

- Automate focus-stacking photography.
- Provide fine, configurable linear movement.
- Allow independent configuration of start and end positions.
- Automatically calculate movement increments based on the selected photograph count.
- Synchronize camera triggering with mechanical movement.
- Provide configurable stabilization and shutter delays.
- Create an intuitive, standalone user interface.
- Minimize component cost and mechanical complexity.
- Utilize readily available electronic and mechanical components.

## Key Features

- Automated focus-stacking sequences.
- Manual bidirectional rail positioning.
- Configurable movement increments.
- User-defined start and end positions.
- Configurable photograph count.
- Automatic movement increment calculation.
- Stepper motor acceleration and deceleration.
- Adjustable mechanical stabilization delay.
- Adjustable camera shutter timing.
- Automatic return movement.
- Sequence cancellation.
- Color LCD graphical user interface.
- Rotary encoder and tactile button navigation.
- External DSLR shutter control.
- Standalone operation without a computer.

## Hardware Specifications

| Component | Specification |
|---|---|
| Microcontroller | STM32F411 Blackpill |
| Processor architecture | ARM Cortex-M4 |
| Stepper motor driver | TMC2209 |
| Stepper motor | 200 steps/revolution |
| Lead screw | 1 mm pitch |
| Linear travel | Approximately 100 mm |
| Display | 1.47-inch SPI color LCD |
| Display resolution | 172 x 320 pixels |
| User input | Rotary encoder and tactile buttons |
| Camera interface | Transistor-based shutter control |
| Input power | 12 V DC |
| Power supply | External 12 V / 2 A |
| Logic supply | 3.3 V switching regulator |
| Prototype construction | Custom perfboard assembly |
| Electronics enclosure | Custom-designed, 3D-printed |

The prototype was developed using readily available components, with component expenditure below 130 PLN, excluding the supplied linear rail and camera.

## System Architecture

The system is built around an STM32F411 microcontroller responsible for motion control, user interaction, display rendering and camera synchronization.

The main functional subsystems are:

- Motion control: hardware timers, stepper motor driver and linear positioning mechanism.
- User interface: rotary encoder, tactile buttons and SPI color LCD.
- Camera interface: transistor-based external shutter control.
- Power distribution: 12 V motor supply and regulated 3.3 V logic supply.

## Electronics Design

The V1 controller was assembled on a custom perfboard rather than a dedicated PCB.

The electronics integrate:

- STM32F411 Blackpill development board.
- TMC2209 stepper motor driver.
- 3.3 V switching voltage regulator.
- Two open-collector camera trigger outputs.
- SPI display interface.
- Rotary encoder and button inputs.
- External power and motor connections.

The Blackpill development board was selected to reduce component count, simplify assembly and provide sufficient processing power and peripheral availability.

A dedicated PCB is planned for the next hardware revision.

### Power Supply

The system operates from an external 12 V / 2 A DC power supply.

The stepper motor driver is supplied directly from the 12 V rail, while the logic circuitry operates from a regulated 3.3 V supply.

Initial experiments with a 5 V motor supply demonstrated reduced motor performance and increased driver heating under the tested conditions.

The 12 V configuration provided more satisfactory operating characteristics.

## Firmware

The firmware was developed in C using STM32CubeIDE and STM32 HAL.

V1 uses a bare-metal, interrupt-driven architecture.

The main firmware responsibilities include:

- User input processing.
- Button debouncing.
- Hardware-based rotary encoder processing.
- Menu navigation.
- Motion parameter calculation.
- Hardware timer configuration.
- Stepper motor pulse generation.
- Acceleration and deceleration.
- Automated photography sequence control.
- Camera shutter synchronization.
- LCD communication and rendering.

An RTOS was not required for the initial implementation. The bare-metal architecture also allowed more RAM to remain available for graphical rendering.

### Motion Control

Stepper motor control is implemented using hardware-generated step pulses.

Hardware timers are responsible for pulse generation, with firmware adjusting the pulse frequency to implement acceleration and deceleration.

An initial implementation used a separate timer for acceleration control. This approach was subsequently replaced by integrating acceleration and deceleration into the existing step pulse generation mechanism.

This reduced peripheral usage and simplified the timing relationship between motor movement and speed adjustment.

Acceleration and deceleration are used to reduce:

- Mechanical vibration.
- Abrupt changes in motor speed.
- Risk of missed steps.
- Disturbance of the photography setup.

### Positioning Resolution

The theoretical commanded movement increment is determined by the lead screw pitch, motor step count and externally commanded microstepping configuration.

For a 1 mm lead screw, a 200-step motor and 1/16 microstepping:

    Movement increment = 1 mm / (200 x 16)
                       = 0.0003125 mm
                       = 0.3125 µm
                       = 312.5 nm

This value represents theoretical commanded movement resolution, not independently measured positioning accuracy.

Actual positioning performance depends on mechanical backlash, lead screw tolerances, motor characteristics, loading and microstep linearity.

Internal microstep interpolation performed by the motor driver should not be confused with externally addressable positioning resolution.

### Relative Positioning

V1 implements open-loop relative positioning.

The operator manually establishes the required start and end positions before initiating an automated sequence.

Absolute position referencing, homing and automatic travel limit detection were deliberately omitted from the initial prototype to reduce hardware complexity and component cost.

The operator is responsible for keeping the rail within its mechanical travel limits.

Automatic travel limit protection and sensorless homing are being considered for future revisions.

## Camera Interface

The camera interface emulates the electrical operation of an external wired DSLR remote shutter release.

The interface was developed after examining the original remote trigger and verifying its electrical behavior and signal polarity.

Two open-collector transistor outputs reproduce the contact closures used by the original remote trigger.

The hardware provides independent outputs for focus and shutter control, allowing the triggering sequence to be adapted to camera requirements.

The original remote trigger operated using a focus-then-shutter sequence. Practical testing established that a dedicated autofocus operation was unnecessary for the intended macro photography workflow.

Adjustable timing parameters allow the operator to account for mechanical stabilization and camera exposure requirements.

Compatibility has been verified with the camera used during prototype development.

Compatibility with other camera models and manufacturers has not yet been established.

## Graphical User Interface

The user interface was designed specifically for standalone operation, eliminating the need for a computer or external control application.

A color SPI LCD provides access to manual positioning, configuration and automated photography functions.

The interface uses four button functions:

- UP
- DOWN
- ENTER
- BACK

The ENTER button is integrated into the rotary encoder.

The encoder is used for manual rail movement and numerical parameter adjustment.

### Independent Positioning Controls

A key interface design decision was to separate movement increment selection from movement execution.

The UP and DOWN buttons select the movement increment, while rotating the encoder moves the rail by the selected amount.

This allows the operator to switch between coarse and fine positioning without repeatedly entering and exiting configuration menus.

The same encoder is used to adjust numerical parameters such as the photograph count, allowing large numerical adjustments without repeated button presses.

The interface was independently designed and evaluated with the intended end user.

### LCD Driver and Rendering

The display interface uses SPI communication and controller-specific LCD commands.

Development involved working with the display controller documentation, adapting existing driver code and implementing graphical rendering functionality.

Due to the limited RAM available on the microcontroller, full-screen framebuffer rendering was avoided.

Instead, a smaller reusable rendering buffer is used to prepare and transfer individual graphical elements.

This approach significantly reduces memory requirements for text-based graphical interfaces.

Display elements are refreshed when their content changes rather than continuously redrawing the entire screen.

This reduces unnecessary SPI traffic and processing overhead while maintaining a responsive, flicker-free user interface under the tested operating conditions.

### Alternative Display Support

An alternative 1.28-inch round LCD with a resolution of 240 x 240 pixels has also been successfully evaluated during preliminary development for V2.

The rectangular and round displays use different display controllers.

Although their higher-level rendering operations are similar, controller-specific initialization sequences and commands differ.

Future firmware revisions are intended to introduce a common display abstraction with separate controller-specific driver implementations.

The proposed architecture separates:

- Application and menu logic.
- Graphical rendering functions.
- Display-specific layout and configuration.
- Controller-specific initialization and commands.
- Low-level SPI communication.

This approach is intended to simplify the introduction of additional display variants and reduce dependency on the availability of a single LCD module.

Alternative display support is currently experimental and is not part of the deployed V1 configuration.

## Automated Photography Workflow

A typical photography sequence consists of the following steps:

1. Configure the required stabilization and exposure delays.
2. Manually position the rail at the desired starting point.
3. Confirm the start position.
4. Move the rail to the desired end position.
5. Confirm the end position.
6. Configure the required photograph count.
7. Start the automated sequence.
8. Allow the controller to perform successive positioning and camera triggering operations.
9. Complete the sequence and automatically return to the starting position.

Once configured, the system performs the photography sequence without requiring continuous operator interaction.

## Mechanical Design

The project uses a commercially available linear positioning mechanism combined with a stepper motor and mechanical coupling.

The mechanical approach prioritizes:

- Low component cost.
- Minimal custom manufacturing.
- Readily available replacement components.
- Simple assembly.
- Ease of maintenance.

A custom electronics enclosure was designed and manufactured using 3D printing.

The enclosure provides access to the display, controls and external connections while allowing the electronics to remain accessible for maintenance and future modifications.

A 3 mm rubber sheet attached to the underside of the enclosure prevents unwanted sliding during operation.

The next hardware revision will retain the same design philosophy, minimizing the number of custom mechanical components required to reproduce the system.

## Testing and Validation

The prototype was evaluated through subsystem testing, repeated positioning tests and practical photography sessions.

### Motion Repeatability

A simple mechanical reference indicator was constructed using a reference mark on the lead screw knob and a stationary pointer.

The indicator was used to observe lead screw rotation and detect cumulative rotational positioning errors during repeated movements.

The rail was repeatedly moved in both directions using different commanded movement increments, including:

- 10 mm
- 1 mm
- 0.1 mm
- Finer increments available through the user interface

With a lead screw pitch of 1 mm, each complete revolution corresponds to a nominal linear displacement of 1 mm.

Testing was performed across the entire 100 mm travel range.

Repeated return movements showed consistent alignment with the mechanical reference within the observation limits of the test method.

No cumulative rotational positioning errors were observed under the tested operating conditions.

This provided qualitative verification of motion repeatability without requiring expensive displacement measurement equipment.

The test method does not establish absolute linear positioning accuracy, mechanical backlash or individual microstep accuracy.

Laboratory-grade displacement measurement has not been performed.

### Functional Testing

Functional evaluation covered the following system functions:

- Manual bidirectional positioning.
- Movement increment selection.
- Repeated positioning across the available travel range.
- Start and end position configuration.
- Automated photography sequences.
- Motor acceleration and deceleration.
- Camera shutter triggering.
- Adjustable stabilization and exposure delays.
- Automatic return movement.
- Display rendering and refresh behavior.
- Rotary encoder and button input processing.

### End-User Evaluation

The prototype was provided to a macro photography enthusiast for practical evaluation under real operating conditions.

Feedback from photography sessions resulted in several improvements:

- Adjustable shutter timing.
- Adjustable mechanical stabilization delay.
- Improved button debouncing.
- Firmware bug fixes.

The resulting prototype is operational and has been successfully used to produce focus-stacked macro photographs.

The operator can configure the required positioning range and photograph count, initiate the sequence and leave the equipment to complete the photography process independently.

The positive end-user feedback confirmed that the prototype fulfilled its primary functional and usability objectives.

## Development Constraints and Engineering Decisions

The project was developed with a strong emphasis on affordability, practical functionality and ease of operation.

The initial development objective was to validate the complete system and deliver a usable device before investing in a dedicated PCB and a more generalized firmware architecture.

Several engineering decisions were made specifically to address these constraints:

| Constraint | Design decision |
|---|---|
| Limited budget | Readily available development boards and electronic modules |
| Limited RAM | Reusable partial rendering buffer |
| Peripheral usage | Integrated motion timing and acceleration control |
| Mechanical complexity | Commercially available linear positioning mechanism |
| User interaction | Independent movement selection and execution controls |
| Camera compatibility | Electrical emulation of an existing wired remote |
| Display processing overhead | Content-driven display updates |
| Prototype development effort | Perfboard construction and bare-metal firmware |
| Maintenance | Accessible, removable electronics enclosure |

The active development effort required several weekends.

The functional prototype was subsequently refined based on feedback from the intended end user.

## V1 Firmware Status

The source code included in this repository represents the original functional prototype.

Development prioritized hardware bring-up, motion control, user interaction and practical photography validation.

The current implementation contains prototype-stage design decisions and technical debt that will be addressed in subsequent revisions.

Areas identified for improvement include:

- Separation of application logic from peripheral and display drivers.
- Modularization of motion control.
- Replacement of blocking sequence execution with a more structured execution model.
- Review of shared data access between interrupt handlers and application code.
- Improved sequence cancellation and error handling.
- Improved parameter validation.
- Expanded firmware documentation and testing.

V1 is intentionally retained as a functional development baseline and as a record of the original implementation.

The next revision will focus on firmware maintainability, robustness, hardware reproducibility and support for alternative components.

## Known Limitations

- No dedicated controller PCB.
- No automatic homing.
- No automatic travel limit detection.
- Open-loop relative positioning.
- No hardware watchdog implementation.
- No independently measured absolute positioning accuracy.
- Camera compatibility verified only with the tested setup.
- Display implementation currently tied to the selected controller.
- Prototype-stage firmware architecture.
- Incomplete electrical and assembly documentation.

The current version is a functional engineering prototype rather than a production-ready or fully documented reference design.

## V2 Development Roadmap

The next revision will build upon the functionality and practical experience gained during V1 development.

Rather than significantly expanding the feature set, V2 will primarily focus on hardware reproducibility, firmware architecture, maintainability and operational robustness.

### Hardware Improvements

- Dedicated controller PCB designed in KiCad.
- Complete electrical schematic.
- Improved connector selection and placement.
- Hardware filtering of mechanical button inputs.
- Improved power distribution and decoupling.
- Evaluation of alternative stepper motor drivers.
- Evaluation of sensorless homing and travel limit detection.
- Improved camera connection interface.
- Revised electronics enclosure.
- Identification of readily available linear positioning mechanisms.
- Improved camera mounting solution.

### Firmware Improvements

- Modular firmware architecture.
- Clear separation between application logic and hardware interfaces.
- Dedicated motion control module.
- Non-blocking photography sequence state machine.
- Improved interrupt handling and shared data management.
- Improved movement increment calculation and rounding.
- Robust sequence cancellation and recovery.
- Input parameter validation.
- Hardware watchdog implementation.
- Improved fault detection and handling.
- Removal of unused development and demonstration code.
- Consistent coding conventions and documentation.

### Display Architecture

V2 will introduce a common display interface supporting multiple LCD configurations.

Controller-specific implementations will handle initialization sequences, addressing, orientation and other hardware-dependent operations.

Higher-level graphical rendering and application logic will remain independent of the selected display controller wherever practical.

Display-specific layouts will accommodate differences in resolution, aspect ratio and physical display geometry.

Initially considered display variants:

| Display | Resolution | Development status |
|---|---|---|
| 1.47-inch rectangular LCD | 172 x 320 | Operational in V1 |
| 1.28-inch round LCD | 240 x 240 | Preliminary evaluation completed |

Additional display variants may be introduced depending on component availability and application requirements.

### Documentation and Reproducibility

The long-term objective is to provide sufficient documentation for independent construction, modification and further development of the system.

Planned documentation includes:

- Electrical schematics.
- KiCad PCB design files.
- Bill of materials.
- Mechanical design files.
- Printable enclosure models.
- Assembly instructions.
- Firmware build and programming instructions.
- Hardware configuration guide.
- User manual.
- Testing and validation procedures.
- Supported component variants.

## Technologies and Engineering Competencies

### Embedded Software

- Embedded C
- ARM Cortex-M4
- STM32F4
- STM32 HAL
- STM32CubeIDE
- Bare-metal firmware development
- Interrupt-driven architecture
- Hardware timers
- PWM generation
- SPI communication
- GPIO and EXTI
- Hardware rotary encoder interface
- Memory-efficient graphical rendering
- Application state management

### Electronics

- Stepper motor driver integration
- Switching voltage regulation
- Transistor-based signal interfaces
- Digital input processing
- Hardware prototyping
- Peripheral integration
- Electrical troubleshooting

### Motion Control

- Open-loop stepper motor control
- Microstepping
- Acceleration and deceleration
- Relative positioning
- Automated movement sequences
- Qualitative motion repeatability testing

### Mechanical Design

- Electromechanical system integration
- Electronics enclosure design
- Additive manufacturing
- Design for assembly and maintenance

### System Engineering

- Functional requirement definition
- Component selection
- Cost optimization
- Hardware and software integration
- User interface design
- Functional prototyping
- Practical system validation
- Iterative development based on end-user feedback

## Engineering Contributions

The project was independently developed, covering the complete development process from initial requirements to a functional, deployed prototype.

My responsibilities included:

- Functional requirement definition in cooperation with the end user.
- System architecture and component selection.
- Electronics design and prototype assembly.
- Embedded firmware development.
- Stepper motor control implementation.
- Camera shutter interface development.
- LCD driver adaptation and graphical rendering.
- User interface design and implementation.
- Mechanical integration and enclosure design.
- Hardware and firmware troubleshooting.
- Functional testing and practical validation.
- Iterative improvements based on end-user feedback.

## Project Status

### V1 - Functional Prototype

- [x] Functional electronics prototype
- [x] Embedded firmware
- [x] Manual positioning
- [x] Automated focus-stacking sequences
- [x] Graphical user interface
- [x] Camera shutter synchronization
- [x] Electronics enclosure
- [x] Functional testing
- [x] End-user evaluation
- [x] Practical photography validation

### V2 - Planned Development

- [ ] Dedicated controller PCB
- [ ] Complete electrical documentation
- [ ] Refactored firmware architecture
- [ ] Common display abstraction
- [ ] Multiple LCD controller variants
- [ ] Improved motion control robustness
- [ ] Automatic travel limit protection
- [ ] Improved mechanical integration
- [ ] Complete bill of materials
- [ ] Assembly and configuration instructions
- [ ] Expanded testing and validation

## Open-Source Development

Open Macro Rail is intended to evolve into an accessible, reproducible and modifiable open-source macro photography platform.

The objective is to provide photographers and embedded systems enthusiasts with an affordable alternative to commercial automated focus-stacking equipment.

The original V1 firmware is published as a functional prototype and development baseline.

Future revisions will progressively introduce improved firmware, dedicated hardware designs and comprehensive documentation.

Third-party software components retain their respective licenses and copyright notices.

## Author

**Dmitrij Sarychev**

Embedded Software Engineer

Interests and areas of development:

- Embedded systems
- Microcontroller-based control systems
- Electronics design
- Real-time firmware
- Electromechanical system integration
- Measurement and automation systems

GitHub: [DmitrijSarychev](https://github.com/DmitrijSarychev)

---

*Open Macro Rail - making automated macro photography more accessible through embedded engineering and open-source development.*
