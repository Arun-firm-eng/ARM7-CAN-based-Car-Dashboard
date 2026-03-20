# ARM7-Based CAN Car Dashboard System

A multi-node automotive dashboard system built on ARM7 LPC2129 microcontrollers, communicating over a CAN Bus network. Each node handles a dedicated sensor function — temperature sensing via SPI, passenger detection via IR, and real-time data display on an LCD.

---

## 🔧 Hardware Used

| Component | Purpose |
|---|---|
| ARM7 LPC2129 (x3) | Master display node + 2 sensor nodes |
| CAN Bus (125 Kbps) | Inter-node data communication |
| SPI Temperature Sensor | Ambient temperature acquisition |
| IR Sensor | Passenger presence detection |
| LCD (4-bit mode) | Live vehicle data display |

---

## 🏗️ System Architecture

```
+------------------+     CAN Bus     +------------------+
|   NODE 2         | --------------> |   NODE 1         |
| (SPI Temp Sensor)|                 | (Master Display) |
+------------------+                 |   LCD Output     |
                                     +------------------+
+------------------+         ^
|   NODE 3         | --------+
| (IR Passenger    |  CAN Bus
|  Detection)      |
+------------------+
```

- **Node 1 (CAN_NODE1_MAIN.c):** Master node — receives CAN frames from both sensor nodes and renders aggregated telemetry on LCD
- **Node 2 (CAN_NODE2_spi.c):** Reads temperature via SPI and transmits data over CAN
- **Node 3 (CAN_NODE3_IR.c):** Detects passenger presence via IR sensor and transmits over CAN

---

## 📁 Project Structure

```
ARM7-Car-Dashboard/
├── src/
│   ├── CAN_NODE1_MAIN.c   # Master node: LCD display + CAN receive
│   ├── CAN_NODE2_spi.c    # Sensor node: SPI temperature acquisition
│   ├── CAN_NODE3_IR.c     # Sensor node: IR passenger detection
│   ├── 4BIT_LCD_header.h  # LCD driver header
│   ├── SPI_header.h       # SPI driver header
│   ├── UART_header.h      # UART driver header
│   ├── uart0_header.h     # UART0 configuration header
│   └── delay.h            # Software delay utilities
├── .gitignore
└── README.md
```

---

## ⚙️ CAN Configuration

- **Baud Rate:** 125 Kbps
- **Controller:** CAN1/CAN2 on LPC2129
- **Frame Format:** Standard 11-bit ID
- **Data:** 8-byte payload per frame

---

## 🚀 How to Build

1. Open Keil uVision 5
2. Create a new project targeting **LPC2129**
3. Add the respective node's source file from `src/`
4. Include all header files
5. Build and flash each node separately

---

## 💡 Key Concepts Demonstrated

- Multi-node CAN Bus network design (automotive style)
- SPI peripheral interfacing for sensor data acquisition
- IR-based digital input sensing
- Real-time multi-sensor data aggregation on master node
- 4-bit LCD display driver implementation

---

## 🛠️ Tools & Environment

- **IDE:** Keil uVision 5
- **Target MCU:** NXP LPC2129 (ARM7TDMI-S)
- **Language:** Embedded C
- **Simulation:** Proteus 8 Professional
