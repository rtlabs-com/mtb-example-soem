
# EtherCAT Slave Discovery & Diagnostics

The **slaveinfo** application scans all connected EtherCAT slaves and displays detailed configuration and mapping information.

## Overview

This demo:
- Lists all connected slaves.
- Displays vendor IDs, product codes, PDO mappings, and SDO details.
- Useful for verifying EtherCAT network setup.

---

## CLI Usage

```bash
slaveinfo <interface> [options]

slaveinfo eth0
slaveinfo eth0 -sdo
slaveinfo eth0 -map

```

## Example Output

Tested with 3 XMC48 slaves running fw for xmc48demo.

```bash

> slaveinfo eth0

SOEM (Simple Open EtherCAT Master)
Slaveinfo
Starting slaveinfo
In evaluation versions, SOEM will run for 120 minutes only.
Ethernet connection manager initialized.
SUCCESS
ecx_init on eth0 succeeded.
3 slaves found and configured.
Calculated workcounter 9

Slave:1
 Name:Infineon slave
 Output size: 72bits
 Input size: 72bits
 State: 4
 Delay: 0[ns]
 Has DC: 1
 DCParentport:0
 Activeports:1.1.0.0
 Configured address: 1001
 Man: 00001337 ID: 00000000 Rev: 00000000
 SM0 A:1000 L: 128 F:00010026 Type:1
 SM1 A:1080 L: 128 F:00010022 Type:2
 SM2 A:1100 L:   9 F:00010064 Type:3
 SM3 A:1400 L:   9 F:00010020 Type:4
 FMMU0 Ls:00000000 Ll:   9 Lsb:0 Leb:7 Ps:1100 Psb:0 Ty:02 Act:01
 FMMU1 Ls:0000001b Ll:   9 Lsb:0 Leb:7 Ps:1400 Psb:0 Ty:01 Act:01
 FMMU2 Ls:00000036 Ll:   1 Lsb:0 Leb:7 Ps:080d Psb:0 Ty:01 Act:01
 FMMUfunc 0:1 1:2 2:3 3:0
 MBX length wr: 128 rd: 128 MBX protocols : 04
 CoE details: 23 FoE details: 00 EoE details: 00 SoE details: 00
 Ebus current: 0[mA]
 only LRD/LWR:0

Slave:2
 Name:Infineon slave
 Output size: 72bits
 Input size: 72bits
 State: 4
 Delay: 620[ns]
 Has DC: 1
 DCParentport:1
 Activeports:1.1.0.0
 Configured address: 1002
 Man: 00001337 ID: 00000000 Rev: 00000000
 SM0 A:1000 L: 128 F:00010026 Type:1
 SM1 A:1080 L: 128 F:00010022 Type:2
 SM2 A:1100 L:   9 F:00010064 Type:3
 SM3 A:1400 L:   9 F:00010020 Type:4
 FMMU0 Ls:00000009 Ll:   9 Lsb:0 Leb:7 Ps:1100 Psb:0 Ty:02 Act:01
 FMMU1 Ls:00000024 Ll:   9 Lsb:0 Leb:7 Ps:1400 Psb:0 Ty:01 Act:01
 FMMU2 Ls:00000037 Ll:   1 Lsb:0 Leb:7 Ps:080d Psb:0 Ty:01 Act:01
 FMMUfunc 0:1 1:2 2:3 3:0
 MBX length wr: 128 rd: 128 MBX protocols : 04
 CoE details: 23 FoE details: 00 EoE details: 00 SoE details: 00
 Ebus current: 0[mA]
 only LRD/LWR:0

Slave:3
 Name:Infineon slave
 Output size: 72bits
 Input size: 72bits
 State: 4
 Delay: 1260[ns]
 Has DC: 1
 DCParentport:1
 Activeports:1.0.0.0
 Configured address: 1003
 Man: 00001337 ID: 00000000 Rev: 00000000
 SM0 A:1000 L: 128 F:00010026 Type:1
 SM1 A:1080 L: 128 F:00010022 Type:2
 SM2 A:1100 L:   9 F:00010064 Type:3
 SM3 A:1400 L:   9 F:00010020 Type:4
 FMMU0 Ls:00000012 Ll:   9 Lsb:0 Leb:7 Ps:1100 Psb:0 Ty:02 Act:01
 FMMU1 Ls:0000002d Ll:   9 Lsb:0 Leb:7 Ps:1400 Psb:0 Ty:01 Act:01
 FMMU2 Ls:00000038 Ll:   1 Lsb:0 Leb:7 Ps:080d Psb:0 Ty:01 Act:01
 FMMUfunc 0:1 1:2 2:3 3:0
 MBX length wr: 128 rd: 128 MBX protocols : 04
 CoE details: 23 FoE details: 00 EoE details: 00 SoE details: 00
 Ebus current: 0[mA]
 only LRD/LWR:0
End slaveinfo, close socket
End program


# Dump SDO info on 1 slave

> slaveinfo eth0 -sdo
SOEM (Simple Open EtherCAT Master)
Slaveinfo
Starting slaveinfo
In evaluation versions, SOEM will run for 120 minutes only.
ecx_init on eth0 succeeded.
1 slaves found and configured.
Calculated workcounter 3

Slave:1
 Name:Infineon slave
 Output size: 72bits
 Input size: 72bits
 State: 4
 Delay: 0[ns]
 Has DC: 1
 DCParentport:0
 Activeports:1.0.0.0
 Configured address: 1001
 Man: 00001337 ID: 00000000 Rev: 00000000
 SM0 A:1000 L: 128 F:00010026 Type:1
 SM1 A:1080 L: 128 F:00010022 Type:2
 SM2 A:1100 L:   9 F:00010064 Type:3
 SM3 A:1400 L:   9 F:00010020 Type:4
 FMMU0 Ls:00000000 Ll:   9 Lsb:0 Leb:7 Ps:1100 Psb:0 Ty:02 Act:01
 FMMU1 Ls:00000009 Ll:   9 Lsb:0 Leb:7 Ps:1400 Psb:0 Ty:01 Act:01
 FMMU2 Ls:00000012 Ll:   1 Lsb:0 Leb:7 Ps:080d Psb:0 Ty:01 Act:01
 FMMUfunc 0:1 1:2 2:3 3:0
 MBX length wr: 128 rd: 128 MBX protocols : 04
 CoE details: 23 FoE details: 00 EoE details: 00 SoE details: 00
 Ebus current: 0[mA]
 only LRD/LWR:0
 CoE Object Description found, 18 entries.
0x1000      "Device type"                                 [VAR]
    0x00      "Device type"                                 [UNSIGNED32       R_R_R_]      0x00001389 / 5001
0x1001      "Error register"                              [VAR]
    0x00      "Error register"                              [UNSIGNED8        R_R_R_]      0x00 / 0
0x1008      "Device name"                                 [VAR]
    0x00      "Device name"                                 [VISIBLE_STR(56)  R_R_R_]      "XMC_ESC""
0x1009      "Manufacturer Hardware version"               [VAR]
    0x00      "Manufacturer Hardware version"               [VISIBLE_STR(24)  R_R_R_]      "1.0""
0x100a      "Manufacturer Software version"               [VAR]
    0x00      "Manufacturer Software version"               [VISIBLE_STR(32)  R_R_R_]      "5.13""
0x1018      "Identity Object"                             [RECORD  maxsub(0x04 / 4)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x04 / 4
    0x01      "Vendor ID"                                   [UNSIGNED32       R_R_R_]      0x00001337 / 4919
    0x02      "Product Code"                                [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x03      "Revision Number"                             [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x04      "Serial Number"                               [UNSIGNED32       R_R_R_]      0x00000000 / 0
0x10f1      "Error Settings"                              [RECORD  maxsub(0x02 / 2)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x02 / 2
    0x01      "Local Error Reaction"                        [UNSIGNED32       R_R_R_]      0x00000001 / 1
    0x02      "Sync Error Counter Limit"                    [UNSIGNED16       RWRWRW]      0x0004 / 4
0x10f8      "Timestamp Object"                            [VAR]
    0x00      "Timestamp Object"                            [UNSIGNED64       RWRWRW]      0x               lx / lu
0x1600      "OUT_GENERIC process data mapping"            [RECORD  maxsub(0x0c / 12)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x0c / 12
    0x01      "SubIndex 001"                                [UNSIGNED32       R_R_R_]      0x70000110 / 1879048464
    0x02      "SubIndex 002"                                [UNSIGNED32       R_R_R_]      0x70000210 / 1879048720
    0x03      "SubIndex 003"                                [UNSIGNED32       R_R_R_]      0x70000310 / 1879048976
    0x04      "SubIndex 004"                                [UNSIGNED32       R_R_R_]      0x70000410 / 1879049232
    0x05      "SubIndex 005"                                [UNSIGNED32       R_R_R_]      0x70000501 / 1879049473
    0x06      "SubIndex 006"                                [UNSIGNED32       R_R_R_]      0x70000601 / 1879049729
    0x07      "SubIndex 007"                                [UNSIGNED32       R_R_R_]      0x70000701 / 1879049985
    0x08      "SubIndex 008"                                [UNSIGNED32       R_R_R_]      0x70000801 / 1879050241
    0x09      "SubIndex 009"                                [UNSIGNED32       R_R_R_]      0x70000901 / 1879050497
    0x0a      "SubIndex 010"                                [UNSIGNED32       R_R_R_]      0x70000a01 / 1879050753
    0x0b      "SubIndex 011"                                [UNSIGNED32       R_R_R_]      0x70000b01 / 1879051009
    0x0c      "SubIndex 012"                                [UNSIGNED32       R_R_R_]      0x70000c01 / 1879051265
0x1a00      "IN_GENERIC process data mapping"             [RECORD  maxsub(0x0c / 12)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x0c / 12
    0x01      "SubIndex 001"                                [UNSIGNED32       R_R_R_]      0x60000110 / 1610613008
    0x02      "SubIndex 002"                                [UNSIGNED32       R_R_R_]      0x60000210 / 1610613264
    0x03      "SubIndex 003"                                [UNSIGNED32       R_R_R_]      0x60000310 / 1610613520
    0x04      "SubIndex 004"                                [UNSIGNED32       R_R_R_]      0x60000410 / 1610613776
    0x05      "SubIndex 005"                                [UNSIGNED32       R_R_R_]      0x60000501 / 1610614017
    0x06      "SubIndex 006"                                [UNSIGNED32       R_R_R_]      0x60000601 / 1610614273
    0x07      "SubIndex 007"                                [UNSIGNED32       R_R_R_]      0x60000701 / 1610614529
    0x08      "SubIndex 008"                                [UNSIGNED32       R_R_R_]      0x60000801 / 1610614785
    0x09      "SubIndex 009"                                [UNSIGNED32       R_R_R_]      0x60000901 / 1610615041
    0x0a      "SubIndex 010"                                [UNSIGNED32       R_R_R_]      0x60000a01 / 1610615297
    0x0b      "SubIndex 011"                                [UNSIGNED32       R_R_R_]      0x60000b01 / 1610615553
    0x0c      "SubIndex 012"                                [UNSIGNED32       R_R_R_]      0x60000c01 / 1610615809
0x1c00      "Sync manager type"                           [ARRAY  maxsub(0x04 / 4)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x04 / 4
    0x01      "SubIndex 001"                                [UNSIGNED8        R_R_R_]      0x01 / 1
    0x02      "SubIndex 002"                                [UNSIGNED8        R_R_R_]      0x02 / 2
    0x03      "SubIndex 003"                                [UNSIGNED8        R_R_R_]      0x03 / 3
    0x04      "SubIndex 004"                                [UNSIGNED8        R_R_R_]      0x04 / 4
0x1c12      "SyncManager 2 assignment"                    [ARRAY  maxsub(0x01 / 1)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x01 / 1
    0x01      "SubIndex 001"                                [UNSIGNED16       R_R_R_]      0x1600 / 5632
0x1c13      "SyncManager 3 assignment"                    [ARRAY  maxsub(0x01 / 1)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x01 / 1
    0x01      "SubIndex 001"                                [UNSIGNED16       R_R_R_]      0x1a00 / 6656
0x1c32      "SM output parameter"                         [RECORD  maxsub(0x20 / 32)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x20 / 32
    0x01      "Synchronization Type"                        [UNSIGNED16       RWR_R_]      0x0001 / 1
    0x02      "Cycle Time"                                  [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x04      "Synchronization Types supported"             [UNSIGNED16       R_R_R_]      0x401f / 16415
    0x05      "Minimum Cycle Time"                          [UNSIGNED32       R_R_R_]      0x0001e848 / 125000
    0x06      "Calc and Copy Time"                          [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x08      "Get Cycle Time"                              [UNSIGNED16       RWRWRW]      0x0000 / 0
    0x09      "Delay Time"                                  [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x0a      "Sync0 Cycle Time"                            [UNSIGNED32       RWRWRW]      0x00000000 / 0
    0x0b      "SM-Event Missed"                             [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x0c      "Cycle Time Too Small"                        [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x0d      "Shift Time Too Short Counter"                [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x20      "Sync Error"                                  [BOOLEAN          R_R_R_]      FALSE
0x1c33      "SM input parameter"                          [RECORD  maxsub(0x20 / 32)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x20 / 32
    0x01      "Synchronization Type"                        [UNSIGNED16       RWR_R_]      0x0022 / 34
    0x02      "Cycle Time"                                  [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x04      "Synchronization Types supported"             [UNSIGNED16       R_R_R_]      0x401f / 16415
    0x05      "Minimum Cycle Time"                          [UNSIGNED32       R_R_R_]      0x0001e848 / 125000
    0x06      "Calc and Copy Time"                          [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x08      "Get Cycle Time"                              [UNSIGNED16       RWRWRW]      0x0000 / 0
    0x09      "Delay Time"                                  [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x0a      "Sync0 Cycle Time"                            [UNSIGNED32       RWRWRW]      0x00000000 / 0
    0x0b      "SM-Event Missed"                             [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x0c      "Cycle Time Too Small"                        [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x0d      "Shift Time Too Short Counter"                [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x20      "Sync Error"                                  [BOOLEAN          R_R_R_]      FALSE
0x6000      "IN_GENERIC"                                  [RECORD  maxsub(0x0c / 12)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x0c / 12
    0x01      "IN_GEN_INT1"                                 [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x02      "IN_GEN_INT2"                                 [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x03      "IN_GEN_INT3"                                 [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x04      "IN_GEN_INT4"                                 [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x05      "IN_GEN_Bit1"                                 [BOOLEAN          R_R_R_]      TRUE
    0x06      "IN_GEN_Bit2"                                 [BOOLEAN          R_R_R_]      TRUE
    0x07      "IN_GEN_Bit3"                                 [BOOLEAN          R_R_R_]      FALSE
    0x08      "IN_GEN_Bit4"                                 [BOOLEAN          R_R_R_]      FALSE
    0x09      "IN_GEN_Bit5"                                 [BOOLEAN          R_R_R_]      FALSE
    0x0a      "IN_GEN_Bit6"                                 [BOOLEAN          R_R_R_]      FALSE
    0x0b      "IN_GEN_Bit7"                                 [BOOLEAN          R_R_R_]      FALSE
    0x0c      "IN_GEN_Bit8"                                 [BOOLEAN          R_R_R_]      FALSE
0x7000      "OUT_GENERIC"                                 [RECORD  maxsub(0x0c / 12)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x0c / 12
    0x01      "OUT_GEN_INT1"                                [UNSIGNED16       RWRWRW]      0x0000 / 0
    0x02      "OUT_GEN_INT2"                                [UNSIGNED16       RWRWRW]      0x0000 / 0
    0x03      "OUT_GEN_INT3"                                [UNSIGNED16       RWRWRW]      0x0000 / 0
    0x04      "OUT_GEN_INT4"                                [UNSIGNED16       RWRWRW]      0x0000 / 0
    0x05      "OUT_GEN_Bit1"                                [BOOLEAN          RWRWRW]      FALSE
    0x06      "OUT_GEN_Bit2"                                [BOOLEAN          RWRWRW]      FALSE
    0x07      "OUT_GEN_Bit3"                                [BOOLEAN          RWRWRW]      FALSE
    0x08      "OUT_GEN_Bit4"                                [BOOLEAN          RWRWRW]      FALSE
    0x09      "OUT_GEN_Bit5"                                [BOOLEAN          RWRWRW]      FALSE
    0x0a      "OUT_GEN_Bit6"                                [BOOLEAN          RWRWRW]      TRUE
    0x0b      "OUT_GEN_Bit7"                                [BOOLEAN          RWRWRW]      TRUE
    0x0c      "OUT_GEN_Bit8"                                [BOOLEAN          RWRWRW]      FALSE
0xf000      "Modular Device Profile"                      [RECORD  maxsub(0x02 / 2)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x02 / 2
    0x01      "Index distance "                             [UNSIGNED16       R_R_R_]      0x0010 / 16
    0x02      "Maximum number of modules "                  [UNSIGNED16       R_R_R_]      0x0000 / 0
End slaveinfo, close socket
End program
>


# Dump PDO info on 1 slave

K> slaveinfo eth0 -pdo
SOEM (Simple Open EtherCAT Master)
Slaveinfo
Starting slaveinfo
In evaluation versions, SOEM will run for 120 minutes only.
ecx_init on eth0 succeeded.
1 slaves found and configured.
Calculated workcounter 3

Slave:1
 Name:Infineon slave
 Output size: 72bits
 Input size: 72bits
 State: 4
 Delay: 0[ns]
 Has DC: 1
 DCParentport:0
 Activeports:1.0.0.0
 Configured address: 1001
 Man: 00001337 ID: 00000000 Rev: 00000000
 SM0 A:1000 L: 128 F:00010026 Type:1
 SM1 A:1080 L: 128 F:00010022 Type:2
 SM2 A:1100 L:   9 F:00010064 Type:3
 SM3 A:1400 L:   9 F:00010020 Type:4
 FMMU0 Ls:00000000 Ll:   9 Lsb:0 Leb:7 Ps:1100 Psb:0 Ty:02 Act:01
 FMMU1 Ls:00000009 Ll:   9 Lsb:0 Leb:7 Ps:1400 Psb:0 Ty:01 Act:01
 FMMU2 Ls:00000012 Ll:   1 Lsb:0 Leb:7 Ps:080d Psb:0 Ty:01 Act:01
 FMMUfunc 0:1 1:2 2:3 3:0
 MBX length wr: 128 rd: 128 MBX protocols : 04
 CoE details: 23 FoE details: 00 EoE details: 00 SoE details: 00
 Ebus current: 0[mA]
 only LRD/LWR:0
 CoE Object Description found, 18 entries.
0x1000      "Device type"                                 [VAR]
    0x00      "Device type"                                 [UNSIGNED32       R_R_R_]      0x00001389 / 5001
0x1001      "Error register"                              [VAR]
    0x00      "Error register"                              [UNSIGNED8        R_R_R_]      0x00 / 0
0x1008      "Device name"                                 [VAR]
    0x00      "Device name"                                 [VISIBLE_STR(56)  R_R_R_]      "XMC_ESC""
0x1009      "Manufacturer Hardware version"               [VAR]
    0x00      "Manufacturer Hardware version"               [VISIBLE_STR(24)  R_R_R_]      "1.0""
0x100a      "Manufacturer Software version"               [VAR]
    0x00      "Manufacturer Software version"               [VISIBLE_STR(32)  R_R_R_]      "5.13""
0x1018      "Identity Object"                             [RECORD  maxsub(0x04 / 4)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x04 / 4
    0x01      "Vendor ID"                                   [UNSIGNED32       R_R_R_]      0x00001337 / 4919
    0x02      "Product Code"                                [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x03      "Revision Number"                             [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x04      "Serial Number"                               [UNSIGNED32       R_R_R_]      0x00000000 / 0
0x10f1      "Error Settings"                              [RECORD  maxsub(0x02 / 2)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x02 / 2
    0x01      "Local Error Reaction"                        [UNSIGNED32       R_R_R_]      0x00000001 / 1
    0x02      "Sync Error Counter Limit"                    [UNSIGNED16       RWRWRW]      0x0004 / 4
0x10f8      "Timestamp Object"                            [VAR]
    0x00      "Timestamp Object"                            [UNSIGNED64       RWRWRW]      0x               lx / lu
0x1600      "OUT_GENERIC process data mapping"            [RECORD  maxsub(0x0c / 12)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x0c / 12
    0x01      "SubIndex 001"                                [UNSIGNED32       R_R_R_]      0x70000110 / 1879048464
    0x02      "SubIndex 002"                                [UNSIGNED32       R_R_R_]      0x70000210 / 1879048720
    0x03      "SubIndex 003"                                [UNSIGNED32       R_R_R_]      0x70000310 / 1879048976
    0x04      "SubIndex 004"                                [UNSIGNED32       R_R_R_]      0x70000410 / 1879049232
    0x05      "SubIndex 005"                                [UNSIGNED32       R_R_R_]      0x70000501 / 1879049473
    0x06      "SubIndex 006"                                [UNSIGNED32       R_R_R_]      0x70000601 / 1879049729
    0x07      "SubIndex 007"                                [UNSIGNED32       R_R_R_]      0x70000701 / 1879049985
    0x08      "SubIndex 008"                                [UNSIGNED32       R_R_R_]      0x70000801 / 1879050241
    0x09      "SubIndex 009"                                [UNSIGNED32       R_R_R_]      0x70000901 / 1879050497
    0x0a      "SubIndex 010"                                [UNSIGNED32       R_R_R_]      0x70000a01 / 1879050753
    0x0b      "SubIndex 011"                                [UNSIGNED32       R_R_R_]      0x70000b01 / 1879051009
    0x0c      "SubIndex 012"                                [UNSIGNED32       R_R_R_]      0x70000c01 / 1879051265
0x1a00      "IN_GENERIC process data mapping"             [RECORD  maxsub(0x0c / 12)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x0c / 12
    0x01      "SubIndex 001"                                [UNSIGNED32       R_R_R_]      0x60000110 / 1610613008
    0x02      "SubIndex 002"                                [UNSIGNED32       R_R_R_]      0x60000210 / 1610613264
    0x03      "SubIndex 003"                                [UNSIGNED32       R_R_R_]      0x60000310 / 1610613520
    0x04      "SubIndex 004"                                [UNSIGNED32       R_R_R_]      0x60000410 / 1610613776
    0x05      "SubIndex 005"                                [UNSIGNED32       R_R_R_]      0x60000501 / 1610614017
    0x06      "SubIndex 006"                                [UNSIGNED32       R_R_R_]      0x60000601 / 1610614273
    0x07      "SubIndex 007"                                [UNSIGNED32       R_R_R_]      0x60000701 / 1610614529
    0x08      "SubIndex 008"                                [UNSIGNED32       R_R_R_]      0x60000801 / 1610614785
    0x09      "SubIndex 009"                                [UNSIGNED32       R_R_R_]      0x60000901 / 1610615041
    0x0a      "SubIndex 010"                                [UNSIGNED32       R_R_R_]      0x60000a01 / 1610615297
    0x0b      "SubIndex 011"                                [UNSIGNED32       R_R_R_]      0x60000b01 / 1610615553
    0x0c      "SubIndex 012"                                [UNSIGNED32       R_R_R_]      0x60000c01 / 1610615809
0x1c00      "Sync manager type"                           [ARRAY  maxsub(0x04 / 4)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x04 / 4
    0x01      "SubIndex 001"                                [UNSIGNED8        R_R_R_]      0x01 / 1
    0x02      "SubIndex 002"                                [UNSIGNED8        R_R_R_]      0x02 / 2
    0x03      "SubIndex 003"                                [UNSIGNED8        R_R_R_]      0x03 / 3
    0x04      "SubIndex 004"                                [UNSIGNED8        R_R_R_]      0x04 / 4
0x1c12      "SyncManager 2 assignment"                    [ARRAY  maxsub(0x01 / 1)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x01 / 1
    0x01      "SubIndex 001"                                [UNSIGNED16       R_R_R_]      0x1600 / 5632
0x1c13      "SyncManager 3 assignment"                    [ARRAY  maxsub(0x01 / 1)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x01 / 1
    0x01      "SubIndex 001"                                [UNSIGNED16       R_R_R_]      0x1a00 / 6656
0x1c32      "SM output parameter"                         [RECORD  maxsub(0x20 / 32)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x20 / 32
    0x01      "Synchronization Type"                        [UNSIGNED16       RWR_R_]      0x0001 / 1
    0x02      "Cycle Time"                                  [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x04      "Synchronization Types supported"             [UNSIGNED16       R_R_R_]      0x401f / 16415
    0x05      "Minimum Cycle Time"                          [UNSIGNED32       R_R_R_]      0x0001e848 / 125000
    0x06      "Calc and Copy Time"                          [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x08      "Get Cycle Time"                              [UNSIGNED16       RWRWRW]      0x0000 / 0
    0x09      "Delay Time"                                  [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x0a      "Sync0 Cycle Time"                            [UNSIGNED32       RWRWRW]      0x00000000 / 0
    0x0b      "SM-Event Missed"                             [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x0c      "Cycle Time Too Small"                        [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x0d      "Shift Time Too Short Counter"                [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x20      "Sync Error"                                  [BOOLEAN          R_R_R_]      FALSE
0x1c33      "SM input parameter"                          [RECORD  maxsub(0x20 / 32)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x20 / 32
    0x01      "Synchronization Type"                        [UNSIGNED16       RWR_R_]      0x0022 / 34
    0x02      "Cycle Time"                                  [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x04      "Synchronization Types supported"             [UNSIGNED16       R_R_R_]      0x401f / 16415
    0x05      "Minimum Cycle Time"                          [UNSIGNED32       R_R_R_]      0x0001e848 / 125000
    0x06      "Calc and Copy Time"                          [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x08      "Get Cycle Time"                              [UNSIGNED16       RWRWRW]      0x0000 / 0
    0x09      "Delay Time"                                  [UNSIGNED32       R_R_R_]      0x00000000 / 0
    0x0a      "Sync0 Cycle Time"                            [UNSIGNED32       RWRWRW]      0x00000000 / 0
    0x0b      "SM-Event Missed"                             [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x0c      "Cycle Time Too Small"                        [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x0d      "Shift Time Too Short Counter"                [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x20      "Sync Error"                                  [BOOLEAN          R_R_R_]      FALSE
0x6000      "IN_GENERIC"                                  [RECORD  maxsub(0x0c / 12)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x0c / 12
    0x01      "IN_GEN_INT1"                                 [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x02      "IN_GEN_INT2"                                 [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x03      "IN_GEN_INT3"                                 [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x04      "IN_GEN_INT4"                                 [UNSIGNED16       R_R_R_]      0x0000 / 0
    0x05      "IN_GEN_Bit1"                                 [BOOLEAN          R_R_R_]      TRUE
    0x06      "IN_GEN_Bit2"                                 [BOOLEAN          R_R_R_]      TRUE
    0x07      "IN_GEN_Bit3"                                 [BOOLEAN          R_R_R_]      FALSE
    0x08      "IN_GEN_Bit4"                                 [BOOLEAN          R_R_R_]      FALSE
    0x09      "IN_GEN_Bit5"                                 [BOOLEAN          R_R_R_]      FALSE
    0x0a      "IN_GEN_Bit6"                                 [BOOLEAN          R_R_R_]      FALSE
    0x0b      "IN_GEN_Bit7"                                 [BOOLEAN          R_R_R_]      FALSE
    0x0c      "IN_GEN_Bit8"                                 [BOOLEAN          R_R_R_]      FALSE
0x7000      "OUT_GENERIC"                                 [RECORD  maxsub(0x0c / 12)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x0c / 12
    0x01      "OUT_GEN_INT1"                                [UNSIGNED16       RWRWRW]      0x0000 / 0
    0x02      "OUT_GEN_INT2"                                [UNSIGNED16       RWRWRW]      0x0000 / 0
    0x03      "OUT_GEN_INT3"                                [UNSIGNED16       RWRWRW]      0x0000 / 0
    0x04      "OUT_GEN_INT4"                                [UNSIGNED16       RWRWRW]      0x0000 / 0
    0x05      "OUT_GEN_Bit1"                                [BOOLEAN          RWRWRW]      FALSE
    0x06      "OUT_GEN_Bit2"                                [BOOLEAN          RWRWRW]      FALSE
    0x07      "OUT_GEN_Bit3"                                [BOOLEAN          RWRWRW]      FALSE
    0x08      "OUT_GEN_Bit4"                                [BOOLEAN          RWRWRW]      FALSE
    0x09      "OUT_GEN_Bit5"                                [BOOLEAN          RWRWRW]      FALSE
    0x0a      "OUT_GEN_Bit6"                                [BOOLEAN          RWRWRW]      TRUE
    0x0b      "OUT_GEN_Bit7"                                [BOOLEAN          RWRWRW]      TRUE
    0x0c      "OUT_GEN_Bit8"                                [BOOLEAN          RWRWRW]      FALSE
0xf000      "Modular Device Profile"                      [RECORD  maxsub(0x02 / 2)]
    0x00      "SubIndex 000"                                [UNSIGNED8        R_R_R_]      0x02 / 2
    0x01      "Index distance "                             [UNSIGNED16       R_R_R_]      0x0010 / 16
    0x02      "Maximum number of modules "                  [UNSIGNED16       R_R_R_]      0x0000 / 0
End slaveinfo, close socket
End program



```