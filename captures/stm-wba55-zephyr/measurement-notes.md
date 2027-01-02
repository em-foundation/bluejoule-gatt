# Basic GATT measurement validation

Retain both 3.0 V Zephyr results. The v1 and v2 opening selected events measured 501.53 µJ and 497.43 µJ. They start 1.34825 s and 1.48125 s into their respective recordings. Both show a separate advertising-like burst about 35 ms before the window, a distinct onset, and a roughly 7.5 ms connection cadence. The main burst train ends around 133 ms in both 150 ms windows. In v2, the second event ends at nearly the same point despite its higher energy. The waveform provides no evidence of clipping and gives no basis to exclude either opening event.

An earlier WBA55 packet trace documented 37 complete Basic GATT transactions with 0x84 readback and about 129.1 ms from CONNECT_IND to LL_TERMINATE_IND. That evidence establishes prior workload behavior for the platform. The two opening events lack matching protocol logs or synchronized packet traces, so their individual readbacks and disconnects cannot be confirmed from the archived power data. The unexplained powered-up intervals remain a measured implementation cost.

The retained scores are 14.21 EM•eralds for v1 and 14.29 for v2.
