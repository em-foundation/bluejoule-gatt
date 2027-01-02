# Changelog

## 26.12

- Added scored captures for Silicon Labs EFR32xG22E (Zephyr), ST STM32WBA55 (two revisions), TI CC2755P10 (EM•Script and Zephyr), and Renesas DA14531 (SDK6).
- Retained separate DA14531 operating points: 3.0 V buck/SPI flash boot and 1.5 V boost/SWD SRAM load.
- Added portable Zephyr peripheral build, load and size tooling, platform configurations, and exploratory platform notes.
- Updated reference central configuration and documentation.
- Refreshed capture metadata and PEDS platform declarations.
- Excluded the partial opening event from the DA14531 3.0 V event and sleep accounting. The score changed from 51.13 to 50.24 EM•eralds. The raw recording is preserved.
- Extended the nRF54L15 Zephyr accounting span by 7.75 ms to include the full final event window. The score remains 41.41 EM•eralds.
- Updated the README technical scorecard: 15 scored captures. Public comparisons are maintained at [BlueJoule](https://novelbits.io/bluejoule/).

## 26.10

Previous archived dataset: [Zenodo 26.10](https://doi.org/10.5281/zenodo.23781500).
