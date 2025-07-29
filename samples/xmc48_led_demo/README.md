# XMC48 LED Demo

The **XMC48 LED Demo** is an example application that demonstrates the use of the **Simple Open EtherCAT Master (SOEM)** library to control and monitor EtherCAT slaves. The demo is designed to showcase real-time communication with EtherCAT devices, specifically focusing on controlling LED outputs, monitoring button inputs, and achieving synchronized timing across connected slaves.

---

## Flashing XMC4800 binaries

# XMC Flasher Tool (XMCFlasher2)

The **XMC Flasher Tool** is a lightweight GUI and CLI utility for flashing Infineon XMC microcontrollers, including the **XMC4800**, over **J-Link (SWD/JTAG)** or UART (ASC BSL).

## 🔗 Download

1. Open this page in a browser:  
   [XMC Flasher Tool](https://softwaretools.infineon.com/tools/com.ifx.tb.tool.xmcflasher2?redirId=159477)
2. Log in when prompted (need infineon account).
3. Install with default settings
4. After installation, open a terminal **in the installation folder** or navigate to it

---

## Flashing XMC4800

![XMC4800](./xmc48_image/xmc48.png)


1. Start XMCFlasher tool
2. Attach xmc48 board via micro USB to debug port
3. Press Connect
4. Select XMC4800-1024 in list of devices
5. Press Select File... and locate image file
   ```<path to ModusWorkspace> \EtherCAT_master_stack\examples\xmc48_led_demo/xmc48_install/ETHCAT_SSC_XMC48.hex -s ```
6. Press Program

## Setup

Attach ethernet cables in between XMC72 master and all XMC48 slaves.

```text
+--------+    +------------+    +-------------+   +------------+
| XMC72  |    |  XMC48 S1  |    |  XMC48 S2  |    |  XMC48 S3  |
| MASTER | -- |[IN]  [OUT] | -- |[IN]  [OUT] | -- |[IN]  [OUT] |
+--------+    +------------+    +------------+    +------------+
```

Start Modus toolbox example application and type 
`xmc48demo` in command console.



## Demo Overview



## Key Features

### Dynamic Slave Management
- Automatically detects and handles EtherCAT slaves.
- If a slave becomes non-operational, it is removed from the operational loop.
- Lost slaves are detected and re-added to the loop when they recover.

### Synchronized Timing
- Demonstrates precise synchronization of EtherCAT slaves using distributed clocks.
- Ensures that LED effects and button monitoring occur in a coordinated manner across all slaves.
- Leverages EtherCAT's distributed clock mechanism to achieve sub-microsecond synchronization accuracy.

### LED Effects
The demo includes multiple pre-defined LED effects:
- **Bounce**: A sequential LED pattern that moves back and forth.
- **Arrow**: A symmetrical expanding and contracting LED pattern.
- **Icicle**: A dimming effect that simulates dripping icicles.
- **Traveling LED**: A single LED moves sequentially across all slaves, creating a traveling effect.

### Button Monitoring
- Monitors button inputs from EtherCAT slaves.
- **Button 1**: Cycles to the next LED effect.
- **Button 2**: Cycles to the previous LED effect.


### Command-Line Interface
- The demo can be started using the `xmc48demo` shell command.
- **Example**: `xmc48demo` runs the demo on the default interface (`eth0`).

---

## How It Works

### Initialization
1. The demo initializes the SOEM library and binds to the specified network interface.
2. It discovers and configures all connected EtherCAT slaves.
3. The slaves are mapped to process data and transitioned to the operational state.
4. Distributed clocks are configured to synchronize all slaves to a common time reference.

### Cyclic Operation
In the cyclic loop:
- Process data is exchanged with all operational slaves.
- Button inputs are monitored to change LED effects.
- The active LED effect is applied to the outputs of the slaves.
- Timing is synchronized across all slaves to ensure consistent behavior.

### Error Handling
- A separate thread (`ecatcheck`) monitors the state of the slaves.
- If a slave enters an error state or becomes lost, the thread attempts to recover it.
- Recovered slaves are re-added to the operational loop.

### LED Control
- The demo uses PDOs (Process Data Objects) to control the LED outputs of the slaves.
- Each effect is implemented as a callback function, allowing for modular and customizable behavior.

---

## Usage

### Start the Demo
1. Run the command: `xmc48demo`.
2. The demo will initialize the EtherCAT network and start the cyclic operation.

### Switch LED Effects
- Press **Button 1** on any slave to switch to the next LED effect.
- Press **Button 2** on any slave to switch to the previous LED effect.

### Monitor Output
- The demo prints the state of the EtherCAT network and the active LED effect to the console.

---

## Applications
- Demonstrates real-time EtherCAT communication for industrial automation.
- Provides a starting point for developing custom EtherCAT applications.
- Useful for testing and debugging EtherCAT networks and devices.
- Highlights the use of distributed clocks for precise synchronization in time-critical applications.

---

This demo highlights the capabilities of SOEM and provides a practical example of controlling EtherCAT devices in a real-time environment with synchronized timing.