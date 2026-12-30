<!-- GENERATED FILE — DO NOT EDIT -->

<h1 align="center">Renesas DA14531-00 Pro Development Kit · SmartBond SDK6</h1>
<h3 align="center">Bench supply · 3V0</h3>


<p align="right"><sub>captured on 2026-12-21 @ 23:29:41<br>generated on 2026-12-30 @ 00:01:01</sub></p>

## Activity

- Activity: Bluetooth Low Energy peripheral connection and GATT transaction
- Role: BLE peripheral
- PHY: LE 1M
- TX power: 0 dBm
- Advertising: connectable advertising used only to establish the connection
- Advertising payload: includes the BlueJoule-GATT service UUID in the primary advertising packet
- Scored window: begins with the connection transaction and excludes preceding advertising energy
- Transaction: connect, link-layer setup, targeted service discovery, targeted characteristic discovery, write `Command`, read `Status`, disconnect, return toward idle or sleep
- Discovery: targeted to the benchmark service and characteristics; full generic GATT enumeration is not required
- Service UUID: `0000b100-0000-1000-8000-00805f9b34fb`
- Status characteristic UUID: `0000b101-0000-1000-8000-00805f9b34fb`
- Status characteristic operation: read
- Command characteristic UUID: `0000b102-0000-1000-8000-00805f9b34fb`
- Command characteristic operation: write
- Handle discovery: benchmark central knows the UUIDs but discovers handles at runtime
- Primary measured quantity: energy per completed BlueJoule-GATT transaction
- Conformance basis: observable behavior, not a canonical source implementation


## Platform

- Board: Renesas DA1453x Pro motherboard (610-01-B)
- Daughterboard: DA14531-00 FCGQFN24 (376-04-F)
- MCU: Renesas DA14531-00 SmartBond TINY
- CPU: 16 MHz Arm Cortex-M0+
- SRAM: 48 KB
- OTP: 32 KB
- Boot flash: 2 Mbit Renesas AT25DF021A SPI flash on the motherboard
- Debug probe: onboard SEGGER J-Link using SWD
- Target supply configurations: 3.0 V Buck or 1.5 V Boost; J4 pins 3–4 select the motherboard Buck configuration
- Current measurement access: daughterboard J2 (VH+ / VH−) for high-rail measurement; motherboard J4 V1 for external 1.5 V supply measurement. Refer to the capture-specific setup.
- Software stack: Renesas SmartBond SDK6 6.0.24.1464 with the DA14531 ROM BLE stack
- Toolchain: GNU Arm Embedded Toolchain 10.3-2021.10 (GCC 10.3.1)
- Build environment: Windows, Python build helper, size optimization and link-time optimization
- Programmer: SmartSnippets Toolbox 5.0.28.4280 via the onboard J-Link
- Boot path: application executes from SRAM; boot from motherboard SPI flash at 3.0 V Buck or load into SRAM via SWD at 1.5 V Boost
- Low-power clock: SDK6 internal RCX oscillator (`LP_CLK_RCX20`)
- Application sleep mode: SDK6 extended sleep (`ARCH_EXT_SLEEP_ON`)
- Peripheral: Basic GATT using the native SDK6 build target `renesas-da14531-sdk6`
- Advertising: connectable, channel 37 only, requested TX power 0 dBm
- Current firmware recipe: nominal 30 ms advertising interval with advertising eligible to restart one second after connection establishment and after disconnect
- Benchmark supply (3V0-J): nominal 3.0 V, Buck mode, SPI-flash boot.
- Benchmark supply (1V5-J): nominal 1.5 V, Boost mode, SWD SRAM load; both motherboard J4 shunts removed, external supply through the analyzer to J4 pin 2 (V1), daughterboard J2 shunts fitted, and motherboard J1 V_FL (pins 1–2) open to isolate SPI flash from the boosted rail.
- Record actual voltage, analyzer connection, and firmware revision with each capture.

### References

- [DA1453x Pro Development Kit hardware manual](https://www.renesas.com/en/document/mat/da1453x-pro-development-kit-hardware-user-manual)
- [DA14531 datasheet](https://www.renesas.com/en/document/dst/da14531-datasheet)
- [DA14531 FCGQFN24 daughterboard schematic](https://www.renesas.com/en/document/sch/da14531-qfn24-pro-development-kit-daughter-board-schematic)
- [DA14531 product and SDK documentation](https://www.renesas.com/en/products/da14531)
- [SmartSnippets Toolbox documentation](https://lpccs-docs.renesas.com/UM-B-139-Getting-Started-with-DA14531-TINY-Module/Software_Development_Tools/Software_Development_Tools.html)

## Power Source

- Power source: regulated bench supply
- State of charge: not applicable
- Battery model: none



## EM&bull;Scope results · JS220

### 🟠&ensp;measured voltage

| &emsp;average&emsp; | &emsp;minimum&emsp; | &emsp;maximum&emsp; | &emsp;standard deviation&emsp;
|:---:|:---:|:---:|:---:|
| 2.997 V | 2.982 V | 3.008 V | 0.001 V |


### 🟠&ensp;sleep

| supply voltage | &emsp;current (avg)&emsp; | &emsp;current (std)&emsp; | &emsp;average power&emsp;
|:---:|:---:|:---:|:---:|
| 3.0 V |  1.1 µA |  7.4 µA |  3.2 µW |

### 🟠&ensp;boundary / closure

| accounting window | sleep window | event duty | closure residual | floor residual |
|:---:|:---:|:---:|:---:|:---:|
| 12.506 s | 0.100 s | 13.193% | 0.005% | -0.5 µA |

### 🟠&ensp;1&thinsp;s score

| &emsp;&emsp;event energy (avg)&emsp;&emsp; | &emsp;&emsp;event energy (std)&emsp;&emsp; | &emsp;&emsp;energy per period&emsp;&emsp; | &emsp;&emsp;energy per day&emsp;&emsp; | &emsp;&emsp;&emsp;**EM&bull;eralds**&emsp;&emsp;&emsp;
|:---:|:---:|:---:|:---:|:---:|
| 149.5 µJ | 10.6 µJ | 152.2 µJ | 13.2 J | 6.08 |

### 🟠&ensp;10&thinsp;s projection

| &emsp;&emsp;event energy (avg)&emsp;&emsp; | &emsp;&emsp;event energy (std)&emsp;&emsp; | &emsp;&emsp;energy per period&emsp;&emsp; | &emsp;&emsp;energy per day&emsp;&emsp; | &emsp;&emsp;&emsp;**EM&bull;eralds**&emsp;&emsp;&emsp;
|:---:|:---:|:---:|:---:|:---:|
| 149.5 µJ | 10.6 µJ | 181.1 µJ |  1.6 J | 51.13 |

## Typical Event

<p align="center"><img src="event-B.png" alt="Event" width="900"></p>

