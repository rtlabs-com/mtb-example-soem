
# U-Phy Industrial Ethernet Connectivity Example

This user example shows how to implement Industrial Ethernet connectivity using the SOEM Middleware

FIXME -- explain demo and use of xmc48, how to flash them etc etc




## About SOEM

See [SOEM Middleware](https://github.com/rtlabs-com/mtb-mw-uphy/blob/main/README.md) for more details.

## Features

**Note** : The runtime of SOEM stack library is limited to 2 hours. To obtain the full version, please contact your regional sales representative of Infineon Technologies AG.

## Getting started

### Building and program application using Modus Toolbox
1. Start modus toolbox 3.3 or later (Eclipse IDE)
2. New application -> KIT_XMC72_EVK -> Getting Started -> Industrial Communication -> EtherCAT Master Stack
3. Build project
4. Launch Industrial Ethernet onto XMC72_EVK using 'EtherCAT_master_stack Program (KitProg3_MiniProg4)' launch target from Quick Panel.
 
### Command Line Interface
The Command Line Interface (CLI) is available on the EVK USB serial interface. It is used to configure the active protocol and also to watch and set the current status of the I/O data. It is also possible to store the active protocol to nonvolatile memory which is useful for demos and testing.

```
Default UART setting :
    - 115200 baud
    - 8 bits
    - No parity
    - 1 stop bit
```

A list of supported commands are displayed using the help command:

```

FIXME


```

## Requirements

- [ModusToolbox&trade;](https://www.infineon.com/modustoolbox) v3.2 or later (tested with v3.4)
- Board support package (BSP) minimum required version for :
   - KIT_XMC72_EVK: v1.0.0
- Programming language: C

## Supported toolchains (make variable 'TOOLCHAIN')

- GNU Arm&reg; Embedded Compiler v11.3.1 (`GCC_ARM`) - Default value of `TOOLCHAIN`

## Supported kits (make variable 'TARGET')

- [XMC7200 Evaluation Kit](https://www.infineon.com/KIT_XMC72_EVK) (`KIT_XMC72_EVK`)
