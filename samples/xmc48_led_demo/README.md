# XMC48 LED Demo

The **xmc48demo** demonstrates synchronized LED animations on Infineon **XMC4800** slaves using ethercat PDOs. 

---

## Flashing XMC4800 binaries

### XMC Flasher Tool (XMCFlasher2) installation

The **XMC Flasher Tool** is a lightweight GUI and CLI utility for flashing Infineon XMC microcontrollers, including the **XMC4800**, over **J-Link (SWD/JTAG)** or UART (ASC BSL).

### 🔗 Download

1. Open this page in a browser:  
   [XMC Flasher Tool](https://softwaretools.infineon.com/tools/com.ifx.tb.tool.xmcflasher2?redirId=159477)
2. Log in when prompted (need infineon account).
3. Install with default settings

---

### Flashing XMC4800

![XMC4800](./xmc48_fw/xmc48.png)

1. Start XMCFlasher tool
2. Attach xmc48 board via micro USB to debug port
3. Press Connect
4. Select XMC4800-1024 in list of devices
5. Press Select File... and locate hex file in /xmc48_fw folder
6. Press Program

## Setup

Attach ethernet cables in between XMC72 master and all XMC48 slaves.

```text
+--------+    +------------+    +-------------+   +------------+
| XMC72  |    |  XMC48 S1  |    |  XMC48 S2  |    |  XMC48 S3  |
| MASTER | -- |[IN]  [OUT] | -- |[IN]  [OUT] | -- |[IN]  [OUT] |
+--------+    +------------+    +------------+    +------------+
```

---

## CLI Usage

- Start the demo:
```bash
xmc48demo
```


## Example Output

```bash
xmc48demo
SOEM (Simple Open EtherCAT Master)
XMC48 Led Demo
Press button 1 or 2 on any slave to change the LED effect.
Starting XMC48 led demo (SOEM 2.0 API)
In evaluation versions, SOEM will run for 120 minutes only.
Ethernet connection manager initialized.
>
> SUCCESS
ecx_init on eth0 succeeded.
3 slaves found and configured.
Slaves mapped, state to SAFE_OP.
segments : 1 : 57 0 0 0
Request operational state for all slaves
Calculated workcounter 9
Operational state reached for all slaves.
starting soem cycle @ 1000 us


> help xmc48demo
Usage: xmc48demo [cycle_period_us]
  cycle_period_us: optional, set the SOEM cycle period in microseconds.
  Default is 1000 microseconds (1 ms).

# change cycle time to 250 us
> xmc48demo 250
Setting XMC48 SOEM cycle period to 250 microseconds.



```

## Switch LED Effects
- Press **Button 1** on any slave to switch to the next LED effect.
- Press **Button 2** on any slave to switch to the previous LED effect.
