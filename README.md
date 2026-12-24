# InputRedirectionClient-UPD

Input redirection client for the Nintendo 3DS, built with Qt 6 and SDL2.

Reads your PC gamepad(s) and forwards the controller state over UDP to the
InputRedirection server running on the 3DS. Multiple controllers can be
connected at the same time; their inputs are combined (per-device tracking,
so releasing a button on one pad does not affect the other).

## Supported controllers

Any controller recognized by [SDL](https://github.com/libsdl-org/SDL),
including:

* **PlayStation** — DualShock 4 (USB **and** Bluetooth) and DualSense, natively
* **Xbox** — 360 / One / Series controllers (Xbox 360 pads may still need
  x360ce on some systems)
* **Nintendo** — Switch Pro Controller
* Most other standard gamepads

Analog triggers (L2/R2, LT/RT) are thresholded into digital ZL/ZR, and the
sticks include a deadzone to avoid jitter.

### Note on 3DS models

The right stick is sent as the **C-stick** (C-pad), and the analog triggers
(L2/R2) as **ZL/ZR**. The C-stick and ZL/ZR exist only on the **New 3DS**
family (New 3DS / New 3DS XL / New 2DS XL); on an original 3DS, 3DS XL or 2DS
there is no C-stick and no ZL/ZR, so those inputs have no effect there. The
left stick is sent as the **circle pad**, which every 3DS has, so it works on
all models.

## Building

This project uses [conda-forge](https://conda-forge.org/) for a fully
reproducible, self-contained toolchain (Qt 6, SDL2, CMake, Ninja and the
compiler all live inside the environment — nothing is installed system-wide).

1. Install [Miniconda](https://docs.conda.io/en/latest/miniconda.html) if you
   don't have conda yet.

   **Windows only:** also install the free
   [Visual Studio Build Tools](https://visualstudio.microsoft.com/visual-cpp-build-tools/)
   and check the *Desktop development with C++* workload. All conda-forge
   Windows packages (Qt 6 included) are built with MSVC, so the Visual
   Studio compiler is required; MinGW is not compatible with them.
2. Create the environment and build:

   **Windows**
   ```bat
   conda create -y -n inputredir -c conda-forge "qt6-main>=6.9" sdl2 cmake ninja cxx-compiler pkg-config
   conda activate inputredir
   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
   cmake --build build
   ```
   The executable is `build\InputRedirectionClient.exe`.

   On Windows, start the program from the same activated terminal: the
   Qt and SDL DLLs are resolved through `PATH`. Double-clicking the
   `.exe` in Explorer will not work unless the required libraries are
   deployed next to it (e.g., with `windeployqt`).

   **Linux**
   ```sh
   conda create -y -n inputredir -c conda-forge "qt6-main>=6.9" sdl2 cmake ninja cxx-compiler pkg-config
   conda activate inputredir
   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
   cmake --build build
   ```
   The executable is `build/InputRedirectionClient`.

   Alternatively, recreate the exact environment from the committed
   `environment.yml`:
   ```sh
   conda env create -f environment.yml
   ```

   The source requires **Qt 6.9 or newer** (it uses
   `QCheckBox::checkStateChanged`), so the `qt6-main` package is pinned
   accordingly.

## Usage

1. Run the client and enter the 3DS's IP address (it turns red if the address
   is invalid; nothing is sent until a valid address is set).
2. Start the InputRedirection server on the 3DS.
3. Play — the client sends the current state on every input change and repeats
   it every 50 ms as a UDP keepalive (port 4950).

Options:

* **Invert Y axis** — flips the analog stick Y direction (also useful if a
  controller's axes feel reversed).
* **Invert A\<-\>B / Invert X\<-\>Y** — swaps the face button pairs.
* **HOME / POWER / POWER (long)** — on-screen buttons mirroring the 3DS system
  buttons; these can also be mapped to gamepad buttons.
* **BUTTON CONFIG** — remap every 3DS input (including Home/Power and two
  touch-screen shortcuts) to any controller button or trigger.
* The **touch screen** window mimics the 3DS screen with your mouse.

### Note on the SDL2 migration

Button mappings from the old QtGamepad-based versions are not compatible with
the SDL2 backend. On first launch after the migration, saved button mappings
are reset once (your saved IP address and invert options are kept) — please
reconfigure them in BUTTON CONFIG.

## Protocol

The client sends a 20-byte little-endian packet to UDP port 4950:

| Offset | Field |
|--------|-------|
| 0–3 | HID button mask (12 bits, active low) |
| 4–7 | Touch screen state (pressed + X/Y) |
| 8–11 | Circle pad (analog stick) |
| 12–15 | C-pad (C-stick, rotated 45°) + ZL/ZR |
| 16–19 | Interface buttons (Home / Power / Power-long) |

## Credits

Originally created by [TuxSH](https://github.com/TuxSH/InputRedirectionClient-Qt).
This fork modernizes the stack: Qt 6, CMake, SDL2 input (native DualShock 4/5
support), per-controller input tracking, and input validation.