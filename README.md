# 🚀 Custom STM32 Bluetooth Bootloader

An asynchronous, DMA-driven custom bootloader for **STM32F4** microcontrollers (specifically **NUCLEO-F439ZI**, ARM Cortex-M4). Designed for wireless Over-The-Air (OTA) and wired firmware deployment via serial interfaces (HC-05 / BLE modules or ST-LINK VCP).

> **Status — Work in Progress:** This is an ongoing personal hobby project built for hands-on embedded learning rather than production use. Bootloader jumping and circular DMA UART reception are working; the binary packet protocol and internal Flash programming are still under active development.

---

## 🌟 Features

- **Dual-Mode Startup Selection**:
  - Sampled hardware user button (`B1` on `PC13`) at power-on/reset.
  - **Button Held**: Enters **Bootloader Mode** (steady Blue LED, listens for incoming packets).
  - **Button Released**: Performs application sanity checks, blinks a countdown warning, and gracefully jumps to the user application.
- **Robust Jump-to-Application Routine**:
  - **Stack Pointer Validation**: Inspects the target Vector Table at `0x08010000` to ensure the Main Stack Pointer (MSP) points to valid SRAM (`0x20000000` – `0x20030000`).
  - **Clean Peripheral Tear-Down**: Disables interrupts (`__disable_irq`), resets the SysTick timer, and calls `HAL_RCC_DeInit()` and `HAL_DeInit()` so the user application starts from a fresh, unpolluted state.
  - **Vector Table Relocation**: Re-maps `SCB->VTOR` to the application address, sets the new MSP, and executes the target `Reset_Handler`.
- **Zero-Loss Circular DMA UART Ring Buffer**:
  - Non-blocking circular DMA reception (`HAL_UART_Receive_DMA`) into a 512-byte ring buffer.
  - Dynamic head-pointer calculation using the hardware DMA remaining transfer counter register (`__HAL_DMA_GET_COUNTER`).
  - Completely prevents UART Overrun Errors (`ORE`), ensuring zero data loss during high-speed Bluetooth serial bursts.
- **Visual Status Telemetry**:
  - Onboard tri-color LED indicators for instantaneous state tracking without a debugger attached.

---

## 🗺️ Flash Memory Layout

The STM32F439ZI features 2 MB of dual-bank Flash memory organized into sectors of varying sizes. The bootloader occupies the first four 16 KB sectors:

| Memory Region | Address Range | Size | Purpose |
| :--- | :--- | :--- | :--- |
| **Bootloader** (Sectors 0–3) | `0x08000000` – `0x0800FFFF` | 64 KB | Custom Bootloader & DMA Drivers |
| **User Application** (Sectors 4+) | `0x08010000` – `0x081FFFFF` | 1984 KB | Main Firmware (`APP_START_ADDR`) |

---

## 📍 Pinout & Hardware Configuration

Configured for the **STMicroelectronics NUCLEO-F439ZI** (Nucleo-144) board:

### User Interface & Status LEDs

| Component | Pin | Label | Function |
| :--- | :--- | :--- | :--- |
| **User Button (B1)** | `PC13` | `USER_Btn_Pin` | Bootloader trigger on reset (Active-HIGH) |
| **LED 1 (Green)** | `PB0` | `LD1_Pin` | RX/TX communication toggle & packet activity |
| **LED 2 (Blue)** | `PB7` | `LD2_Pin` | Bootloader state indicator (Solid = Bootloader, 6x blink = jumping to App) |
| **LED 3 (Red)** | `PB14` | `LD3_Pin` | Error / trap indicator |

### Serial Communication (UART)

| Peripheral | Pins | Default Baud | Description |
| :--- | :--- | :--- | :--- |
| **USART3** | `PD8` (TX), `PD9` (RX) | 115200 8N1 | Connected to ST-LINK Virtual COM Port (`/dev/ttyACM0`) |
| **USART6 / Wireless** | `PG14` (TX), `PG9` (RX) | 9600 / 115200 | Jumpered to HC-05 Bluetooth module |

---

## 🔄 Boot Sequence & Operation

```mermaid
flowchart TD
    A[Power On / Reset] --> B[Initialize Clock & GPIO]
    B --> C{User Button PC13 Pressed?}
    C -- Yes --> D[Turn ON Blue LED LD2]
    D --> E[Enter bootloader_loop]
    E --> F[Init UART DMA Ring Buffer]
    F --> G[Listen for Commands / Flash Packets]
    C -- No --> H[Blink Blue LED 6 Times]
    H --> I{Valid Stack Pointer at 0x08010000?}
    I -- Valid --> J[De-Init HAL, SysTick & Peripherals]
    J --> K[Relocate SCB->VTOR to 0x08010000]
    K --> L[Set __set_MSP & Jump to Reset_Handler]
    I -- Invalid / Empty --> M[Stay in Bootloader / Trap Red LED]
```

---

## 🛠️ Configuring User Applications

To build a firmware application that runs happily under this bootloader, make two small adjustments to your user project:

### 1. Update Linker Script (`STM32F439ZITX_FLASH.ld`)
Offset the Flash memory origin from `0x08000000` to `0x08010000`:

```ld
/* Specify the memory areas */
MEMORY
{
  RAM   (xrw) : ORIGIN = 0x20000000, LENGTH = 192K
  CCMRAM (rw) : ORIGIN = 0x10000000, LENGTH = 64K
  FLASH  (rx) : ORIGIN = 0x08010000, LENGTH = 1984K /* Offset by 64KB */
}
```

### 2. Update Vector Table Offset (`system_stm32f4xx.c`)
Ensure the CPU vectors look up interrupt handlers from the new base:

```c
#define USER_VECT_TAB_ENABLE
#define VECT_TAB_BASE_ADDRESS  FLASH_BASE
#define VECT_TAB_OFFSET        0x00010000U /* Vector Table base offset */
```

---

## 💻 Building & Flashing

### Using STM32CubeIDE
1. Clone the repository:
   ```bash
   git clone https://github.com/SepiJzadeh/Custom-STM32-Bluetooth-Bootloader.git
   ```
2. Open **STM32CubeIDE** $\rightarrow$ `File` $\rightarrow$ `Open Projects from File System...` $\rightarrow$ select the repository folder.
3. Build the project (`Ctrl + B`).
4. Connect your NUCLEO-F439ZI via USB and click **Run** (`Ctrl + F11`) or **Debug** (`F11`).

### Testing Serial Echo
Open your terminal emulator:
```bash
picocom -b 115200 --echo --omap crcrlf /dev/ttyACM0
```
Hold the blue button on reset. Once in bootloader mode, any character sent over the terminal will be echoed back through the DMA ring buffer while the Green LED (`PB0`) toggles with every byte!

---

## 📄 License
This project is licensed under the Apache 2.0 / MIT License - see repository headers for full details.
