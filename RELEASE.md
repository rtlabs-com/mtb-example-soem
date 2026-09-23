# Simple Open EtherCAT Master (SOEM) Sample Application

### v0.6.2

* Fix an issue with loss of incoming characters in the shell

### v0.6.1

* fix(osal_rt): extend 32-bit timer to 64-bit
* fix(oshw_xmc72): delay after init

### v0.6.0

* First release of SOEM integration for Modus Toolbox
* Baseline SOEM V2

Note : Due to limitations in modus toolbox environment there is currently no easy way of managing setting up a raw ethernet interface without using lwip and lwip integration repos. Hence we will rely on using LWIP_HOOK_UNKNOWN_ETH_PROTOCOL to intercept incoming frames and transmitting frames via netif_default->linkoutput api. This will be improved in future releases.

##### Limitations :
* Only Eclipse IDE for ModusToolbox supported.

* Previous version of ECM (ethernet connection manager) allowed setting mac address in cy_ecm_ethif_init(). The latest version of ECM (v2.1.0) have this configuration done in device configurator. No alternative option of setting mac address in runtime has been found.

* **The versions of middleware libraries used and tested in code examples, as well as those utilized by the RT-Labs' middleware:**


  | Library                                 |       Version        |
  | --------------------------------------- | :------------------: |
  | **ethernet-core-freertos-lwip-mbedtls** |    release-v2.2.0    |
  | **ethernet-phy-driver**                 |    release-v1.1.0    |
  | **littlefs**                            |        v2.4.0        |
  | **retarget-io**                         |    release-v1.7.0    |
  | **serial-flash**                        |    release-v1.4.2    |
  | **abstraction-rtos**                    |    release-v1.10.0    |
  | **cat1cm0p**                            |    release-v1.8.0    |
  | **clib-support**                        |    release-v1.6.0    |
  | **cmsis**                               |    release-v5.8.2    |
  | **SEARCH_connectivity-utilities**       |    release-v4.5.1    |
  | **core-lib**                            |    release-v1.4.3    |
  | **core-make**                           |    release-v3.4.1    |
  | **ethernet-connection-manager**         |    release-v2.1.1    |
  | **freertos**                            |  release-v10.5.004   |
  | **SEARCH_lwip-freertos-integration**    |    release-v1.1.0    |
  | **lwip-network-interface-integration**  |    release-v1.6.0    |
  | **lwip**                                | STABLE-2_1_2_RELEASE |
  | **mbedtls**                             |    mbedtls-3.4.0     |
  | **mtb-hal-cat1**                        |    release-v2.7.0    |
  | **mtb-pdl-cat1**                        |   release-v3.16.0    |
  | **recipe-make-cat1c**                   |    release-v1.4.1    |
  | **secure-sockets**                      |    release-v3.10.0    |
