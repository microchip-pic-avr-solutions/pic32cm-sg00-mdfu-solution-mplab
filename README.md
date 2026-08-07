<a target="_blank" href="https://www.microchip.com/" id="top-of-page">
   <picture>
      <source media="(prefers-color-scheme: light)" srcset="images/mchp_logo_light.png" width="350">
      <source media="(prefers-color-scheme: dark)" srcset="images/mchp_logo_dark.png" width="350">
      <img alt="Microchip Technologies Inc." src="https://www.microchip.com/content/experience-fragments/mchp/en_us/site/header/master/_jcr_content/root/responsivegrid/header/logo.coreimg.100.300.png/1605828081463/microchip.png">
   </picture>
</a>

# Microchip Device Firmware Update (MDFU) Bootloader Solution for PIC32CM SG Curiosity Pro Development Kit

## Project Overview 

This repository provides the MDFU bootloader clients for the PIC32CM SG Curiosity Pro Development Kit. It demonstrates firmware update workflows using the MDFU Protocol over the Universal Asynchronous Receiver/Transmitter (UART) and Inter-Integrated Circuit (I2C) protocols. All code is standalone: required drivers were generated via MPLAB® Harmony 3, but Harmony is **not** required to run or modify the example.

**Included Projects**
- MDFU bootloader clients (UART and I2C implementations)
- Example applications

---
## Folder Structure and Contents

| Folder                       | Description                                                          |
| ---------------------------- | -------------------------------------------------------------------- |
| `Bootloader/Bootloader_UART/UART`            | Non-Secure MDFU bootloader client (UART transport)                   |
| `Bootloader/Bootloader_UART/UART_secure`     | Secure MDFU bootloader client (UART transport)                       |
| `Application/Application_UART/UART`           | Non-Secure example application (UART transport)       |
| `Application/Application_UART/UART_secure`    | Secure example application (UART transport)           |
| `Bootloader/Bootloader_I2C/I2C`            | Non-Secure MDFU bootloader client (I2C transport)                   |
| `Bootloader/Bootloader_I2C/I2C_secure`     | Secure MDFU bootloader client (I2C transport)                       |
| `Application/Application_I2C/I2C`           | Non-Secure example application (I2C transport)       |
| `Application/Application_I2C/I2C_secure`    | Secure example application (I2C transport)           |
| `Bootloader_MI_ARB/Bootloader_UART/UART`            | Non-Secure MDFU bootloader client (UART transport) with Multi-Image and Anti-Rollback support                |
| `Bootloader_MI_ARB/Bootloader_UART/UART_secure`     | Secure MDFU bootloader client (UART transport) with Multi-Image and Anti-Rollback support                        |
| `Application_MI_ARB/Application_UART/UART`           | Non-Secure example application with Multi-Image and Anti-Rollback support (UART transport)       |
| `Application_MI_ARB/Application_UART/UART_secure`    | Secure example application with Multi-Image and Anti-Rollback support (UART transport)        |
| `Bootloader_MI_ARB/Bootloader_I2C/I2C`            | Non-Secure MDFU bootloader client (I2C transport) with Multi-Image and Anti-Rollback support                |
| `Bootloader_MI_ARB/Bootloader_I2C/I2C_secure`     | Secure MDFU bootloader client (I2C transport) with Multi-Image and Anti-Rollback support                        |
| `Application_MI_ARB/Application_I2C/I2C`           | Non-Secure example application with Multi-Image and Anti-Rollback support (I2C transport)       |
| `Application_MI_ARB/Application_I2C/I2C_secure`    | Secure example application with Multi-Image and Anti-Rollback support (I2C transport)        |
| `docs`    | Documentation files        |
| `tests`    | Test files        |

---

## Related Documentation

- [Microchip Device Firmware Update (MDFU) Protocol Specification](https://onlinedocs.microchip.com/oxy/GUID-58904FDA-338A-488F-A88D-766D29B27E37-en-US-1/index.html)
- [PIC32CM SG00/GC00 Family Data Sheet](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU32/ProductDocuments/DataSheets/PIC32CM-SG00-GC00-Family-Data-Sheet-DS60001839.pdf)
- [MPLAB® X IDE](https://www.microchip.com/en-us/tools-resources/develop/mplab-x-ide)
- [MPLAB® Harmony](https://www.microchip.com/mplab/mplab-harmony)

---

## Software Used

- [MPLAB® X Integrated Development Environment (IDE)](https://www.microchip.com/en-us/tools-resources/develop/mplab-x-ide) v6.30 or newer
- [XC32 C/C++ Compiler](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers/xc32) v5.10 or newer
- [PIC32CM-SG00 Device Family Pack (DFP)](https://packs.download.microchip.com/) v1.0.31 or newer
- [pymdfu](https://pypi.org/project/pymdfu/) v2.5.1.9 or newer
- [pyfwimagebuilder](https://pypi.org/project/pyfwimagebuilder/) v1.3.0.16 or newer

## Hardware Used

- [PIC32CM SG Curiosity Pro Development Kit (EA51N28A)](https://www.microchip.com/en-us/development-tool/ea51n28a)

---

## Features

- MDFU Protocol file transfer over UART and I2C
- Secure Hash Algorithm (SHA) and Elliptic Curve Digital Signature Algorithm (ECDSA) image verification
- Software re-entry into the bootloader from the application via the Random Access Memory (RAM) region
- Light-Emitting Diode (LED) status indication

---

## Getting Started
The following steps use the UART as an example, but the same procedures apply to all communication protocols available in this repository (I2C, etc.). If the UART is not being used, substitute the appropriate protocol folder path (i.e., `Bootloader/I2C` instead of `Bootloader/UART`) when opening the projects.

### 1. Generate ECDSA Key Pair

An ECDSA key pair is required for image signing and verification. The private key signs the application images, and the public key is embedded in the bootloader to verify signatures. For more information on key generation and provisioning the secure element, see the [Secure Element Provisioning Guide](https://onlinedocs.microchip.com/oxy/GUID-1D8916F8-A6DA-4CDD-9079-AEB87E9AE7B7-en-US-1/GUID-1A3517F9-10E8-4168-AA2C-A43552F10882.html).

> Note: These commands requires a Unix shell environment. On macOS and
  Linux, use the default terminal. On Windows, use Git Bash, WSL, or another Unix-compatible shell.

1. Open the terminal at the file path of the non-secure application project, `<repository>/Application/UART/PIC32CM_SG_APP.X`.

2. Run the following command to generate a private key:
   ```
   openssl ecparam -name secp256r1 -genkey -noout -out private_key.pem
   ```

3. Run the following command to generate a public key:
   ```
   openssl ec -in private_key.pem -pubout -out public_key.pem
   ```
4. Run the following command to extract the public key as raw hex bytes:
   ```
   openssl ec -pubin -in public_key.pem -outform DER 2>/dev/null | tail -c 64 | xxd -i | sed 's/unsigned char \w*\[\]/uint8_t public_key[64]/'
   ```
   Example output:
   ```
   0xfb, 0xc3, 0x7b, 0xdb, 0x67, 0x33, 0x1f, 0xcf, 0x95, 0xec, 0x0a,...
   ```

5. Open the bootloader's ECDSA verification source file: `Bootloader/Bootloader_UART/UART_secure/src/ecdsa.c`.

6. Locate the `ecdsa_verify_stored()` function and populate the `publicKey` array with the generated public key bytes, **after** the uncompressed point prefix. The following code displays an example.
   ```c
   static const uint8_t publicKey[] = {
      (uint8_t)0x04,  // Uncompressed point prefix
       0xFB, 0xC3, 0x7B, 0xDB, ...
   };
   ```


### 2. Build and Program the Bootloader

1. Launch MPLAB® X IDE.
2. Open the bootloader project group from File > Open Project. After expanding the required folders, hold "Ctrl" while selecting the following projects.
   - Project group: `<repository>/Bootloader/Bootloader_UART/UART/PIC32CM_SG_Bootgroup`
   - Non-Secure project: `<repository>/Bootloader/Bootloader_UART/UART/PIC32CM_SG_Boot.X`
   - Secure project: `<repository>/Bootloader/Bootloader_UART/UART_secure/PIC32CM_SG_Boot_secure.X`
3. In the **Projects** tab, right-click the Non-Secure project and select **Set as Main Project**.
4. Right-click the Non-Secure project again and select **Clean and Build**.
5. Right-click the Non-Secure project once more and select **Make and Program Device**.

When the bootloader is running and ready to receive an image, the on-board green LED is lit.

> **Note:** If the green LED is not lit, perform a power-on reset by disconnecting and reconnecting the kit.

### 3. Build the Example Application

1. Open the application project group from File > Open Project:
   - Project group: `<repository>/Application/Application_UART/UART/PIC32CM_SG_APPgroup`
   - Non-Secure project: `<repository>/Application/Application_UART/UART/PIC32CM_SG_APP.X`
   - Secure project: `<repository>/Application/Application_UART/UART_secure/PIC32CM_SG_APP_secure.X`

2. **(Optional)** Modify the LED blink rate to visually confirm a custom image is running:
   - Open `app.c` located under "Source Files" within the non-secure project
   - Locate the `APP_LED_COUNTER` macro (around line 43). The default value is `500` (blinks every ~25 seconds with a 50ms SysTick)
   - Change the value to something noticeably different, for example `100` for faster blinking or `1000` for slower blinking

3. Configure the post-build signing step on the Non-Secure project (generates the signed MDFU application image):
   - Right-click the Non-Secure project and select **Properties**
   - Select the compiler version `XC32 > v5.10`
   - Select the **Building** category
   - Enable the second **Execute this line after build** checkbox
   - Paste the following command into the field:

      `
      .${_/_}postBuildSigning${ShExtension} ${ImageDir} ${ProjectName} $(MP_CC_DIR)
      `
   - Select **Apply** then **OK** to save
   - The postBuildSigning script should already be present under **Important Files** in the Non-Secure project. If not, add it manually: right-click **Important Files > Add Existing Item** and select `postBuildSigning.bat` (Windows) or `postBuildSigning.sh` (macOS/Linux)

4. Right-click the Non-Secure project and select **Clean and Build**. The post-build step generates the signed MDFU application image (`PIC32CM_TestApp.img`) in `Application/Application_UART/UART/PIC32CM_SG_APP.X/`.

### 4. Update the Device

1. In MPLAB® X IDE, open the application project's **Important Files** tab and locate the update script for the target platform:
   - Windows: `Application/Application_UART/UART/PIC32CM_SG_APP.X/run.bat`
   - macOS / Linux: `Application/Application_UART/UART/PIC32CM_SG_APP.X/run.sh`
2. Edit the script and set the correct serial port (for example, communication port `COM3` on Windows or `/dev/ttyACM0` on Linux). This step is skipped for I2C applications.
3. Run the script by right-clicking the file in MPLAB® X IDE and selecting **Run**.

> **Note:** The script invokes the `pymdfu update` command. If `pymdfu` is not available from the MPLAB® X console, copy the command from the script into any terminal where `pymdfu` is installed.

### 5. Verify Signature Validation (Optional)

To confirm that the bootloader correctly rejects images with invalid signatures, modify the public key and observe a verification failure:

1. Open the bootloader's ECDSA verification source file. Under the Bootloader's secure project expand the "Source Files" category then double-click the `ecdsa.c` source file.
2. Locate the `publicKey` array (around line 62) and change one or more bytes. For example, change `0x27U` to `0x00U`.
3. Rebuild and reprogram the bootloader (Clean and Build, then Make and Program Device).
4. Repeat Step 4 to attempt an update using the same signed application image.
5. The update should **fail** because the modified public key no longer matches the private key used to sign the image.
6. Restore the original `publicKey` values and reprogram the bootloader to resume normal operation.

### 6. Testing Multi-Image and Anti-Rollback (MI_ARB Projects)

#### Open the Projects

1. Launch MPLAB® X IDE.
2. Open the bootloader project group:
   - Project group: `<repository>/Bootloader_MI_ARB/Bootloader_UART/UART/PIC32CM_SG_Bootgroup`
   - Non-Secure project: `<repository>/Bootloader_MI_ARB/Bootloader_UART/UART/PIC32CM_SG_Boot.X`
   - Secure project: `<repository>/Bootloader_MI_ARB/Bootloader_UART/UART_secure/PIC32CM_SG_Boot_secure.X`
3. Open the application project group:
   - Project group: `<repository>/Application_MI_ARB/Application_UART/UART/PIC32CM_SG_APPgroup`
   - Non-Secure project: `<repository>/Application_MI_ARB/Application_UART/UART/PIC32CM_SG_APP.X`
   - Secure project: `<repository>/Application_MI_ARB/Application_UART/UART_secure/PIC32CM_SG_APP_secure.X`
4. Copy the ECDSA key pair from Step 1 into the  `Application_MI_ARB/Application_UART/UART/PIC32CM_SG_APP.X/`folder and update the public key in `Bootloader_MI_ARB/Bootloader_UART/UART_secure/src/ecdsa.c`.
5. Build and program the bootloader (see Step 2).

#### Testing Anti-Rollback

To test the anti-rollback feature, build three application images with different version numbers. For each version, modify `Application_MI_ARB/Application_UART/UART/src/app.c` and change the `applicationVersion` field in the `imageFooterData` structure. Optionally, modify `APP_LED_COUNTER` to visually distinguish each version.

**Step 1: Build and update to version 1**

1. Set `applicationVersion = 1` in `app.c` (line 61).
2. Open `Application_MI_ARB/Application_UART/UART/PIC32CM_SG_APP.X/postBuildSigning.bat` and set the output image name:
   ```batch
   set OUTPUT_IMAGE_PATH="PIC32CM_TestApp_v1.img"
   ```
3. Build the application.
4. Edit `Application_MI_ARB/Application_UART/UART/PIC32CM_SG_APP.X/run.bat` and set the command to:
   ```batch
   pymdfu update -v debug --tool serial --port <insert port number> --baudrate 115200 --image PIC32CM_TestApp_v1.img
   ```
5. Run the script.

> **Observation:** The update succeeds.

**Step 2: Build and update to version 2**

1. Set `applicationVersion = 2` in `app.c`.
2. Open `postBuildSigning.bat` and set the output image name to "PIC32CM_TestApp_v2.img".
3. Build the application.
4. Press **SW0** on the kit to re-enter bootloader mode (green LED lit).
5. Edit `run.bat` to use `PIC32CM_TestApp_v2.img` and run the script.

> **Observation:** The update succeeds.

**Step 3: Attempt rollback to version 1 (should fail)**

1. Press **SW0** on the kit to re-enter bootloader mode (green LED lit).
2. Edit `run.bat` to use `PIC32CM_TestApp_v1.img` and run the script.

> **Observation:** The update fails. The bootloader rejects the image because version 1 is older than the currently installed version 2. The device remains in bootloader mode (green LED lit). Power cycling the board by unplugging and replugging the device causes version 2 to run, demonstrating that the currently installed code was not corrupted despite the update failure.

**Step 4: Build and update to version 3 (should succeed)**

1. Set `applicationVersion = 3` in `app.c`.
2. Open `postBuildSigning.bat` and set the output image name "PIC32CM_TestApp_v3.img".
3. Build the application.
4. Edit `run.bat` to use `PIC32CM_TestApp_v3.img` and run the script.

> **Observation:** The update succeeds.

---

## Modifying Multi-Image Layout

The single-image bootloader solution uses contiguous Program Flash Memory (PFM), allowing the bootloader and application to occupy separate, non-overlapping regions without additional configuration. However, the multi-image solution (MI_ARB) must divide PFM into fragmented regions to support execution and staging slots across TrustZone security domains. This fragmentation means that changing memory allocation requires coordinated updates across multiple configuration files to ensure the bootloader, linker, application footer, and post-build signing script all agree on memory boundaries.

The following steps describe the files that must be updated when adjusting slot sizes or image count for specific memory requirements.

### Slot Size Constraints

Before deciding on application memory sizes, keep these alignment requirements in mind:

- **Secure and Non-Secure slots** must be **page-aligned** (multiples of `FCW_FLASH_PAGESIZE` = 4096 bytes / 0x1000)
- **NSC slots** must be **row-aligned** (multiples of `FCW_FLASH_ROWSIZE` = 1024 bytes / 0x400)

These constraints ensure that slot boundaries align with Flash erase boundaries, allowing independent erase operations without affecting adjacent slots.

### Memory Layout Overview

The following table shows the **default 2-image configuration** included in this repository. The PIC32CM SG has three TrustZone security domains, each split into execution and staging slots:

| Region | Execution Slot (IMAGE_0) | Staging Slot (IMAGE_1) |
|--------|--------------------------|------------------------|
| Secure | 0xC000000 – 0xC01EFFF | 0xC01F000 – 0xC03EFFF |
| NSC | 0xC03F000 – 0xC03F7FF | 0xC03F800 – 0xC03FFFF |
| Non-Secure | 0xC040000 – 0xC05FFFF | 0xC060000 – 0xC07FFFF |

To modify this layout try the following example. Add a third image slot (backup) or adjust the slot sizes to match application memory requirements. Use the following steps.

### User-Defined vs. Auto-Calculated Definitions

The bootloader configuration in `bl_config.h` uses a mix of user-defined values and auto-calculated values. Understanding this relationship is key to correctly configuring the memory layout.

**User-Defined:**

| Definition | Description |
|------------|-------------|
| `BL_APPLICATION_IMAGE_COUNT` | Number of image slots (2 for exec+staging, 3 for exec+staging+backup) |
| `BL_SECURE_REGION_AVAILABLE` | Total secure memory available for all application slots |
| `BL_NSC_REGION_AVAILABLE` | Total NSC memory available (typically 4KB) |
| `BL_NONSECURE_REGION_AVAILABLE` | Total non-secure memory available for all application slots |
| `BL_NSC_SLOT_SIZE` | Size of each NSC slot (must be row-aligned) |
| `BL_IMAGE0_SECURE_START` | Base address of secure region |
| `BL_IMAGE0_NSC_START` | Base address of NSC region |
| `BL_IMAGE0_NONSECURE_START` | Base address of non-secure region |
| `BL_IMAGE0_FOOTER_START` | Footer address for IMAGE_0 (calculated manually, see formula below) |

**Auto-Calculated (derived from user-defined values):**

| Definition | Formula |
|------------|---------|
| `BL_SECURE_SLOT_SIZE` | `BL_SECURE_REGION_AVAILABLE / BL_APPLICATION_IMAGE_COUNT` (rounded down to page alignment) |
| `BL_NONSECURE_SLOT_SIZE` | `BL_NONSECURE_REGION_AVAILABLE / BL_APPLICATION_IMAGE_COUNT` (rounded down to page alignment) |
| `BL_STAGING_IMAGE_START` | `BL_IMAGE0_SECURE_START + (BL_STAGING_IMAGE_ID * BL_SECURE_SLOT_SIZE)` |

> **Note:** `BL_NSC_SLOT_SIZE` is **not** auto-calculated because the NSC region is typically too small (4KB) for meaningful page-aligned division. This value must be set manually based on row-alignment requirements.

### Example: 3-Image Configuration

The following example shows the values needed to convert from a 2-image (exec + staging) to a 3-image (exec + staging + backup) configuration. With 3 images, the auto-calculated slot sizes become:
- `BL_SECURE_SLOT_SIZE` = 0x15000 (86016 bytes)
- `BL_NONSECURE_SLOT_SIZE` = 0x15000 (86016 bytes)
- `BL_IMAGE0_FOOTER_START` = 0x0C054F9C

**Step 1: Bootloader Configuration**

**File:** `Bootloader_MI_ARB/Bootloader_UART/UART_secure/src/config/default/bootloader/library/core/bl_config.h`

```c
typedef enum
{
    IMAGE_0 = 0x00,
    IMAGE_1,
    IMAGE_2
} bl_image_id_t;

#define BL_APPLICATION_IMAGE_COUNT      (3U)
#define BL_NSC_SLOT_SIZE                (0x400U)
#define BL_RESTORATION_FROM_BACKUP_ENABLED (1U)
```

**Step 2: Application Linker Scripts**

**Secure linker script:** `Application_MI_ARB/Application_UART/UART_secure/src/PIC32CM5112SG00100.ld`

```
SECURE_ROM_LENGTH    = 0x15000;
ANSC_LENGTH          = 0x400;
NONSECURE_ROM_LENGTH = 0x15000;
```

**Non-secure linker script:** `Application_MI_ARB/Application_UART/UART/src/config/default/PIC32CM5112SG00100.ld`

Complete the same changes made to the secure linker script as well as update the `app_footer` memory region and section name to match the new footer address:
```
app_footer (rw)      : ORIGIN = 0x0C054F9C, LENGTH = 0x64

.address.0x0C054F9C.applicationFooter :
{
    KEEP(*(.address.0x0C054F9C.applicationFooter))
} > app_footer
```

**Step 3: Application Footer Structure**

**File:** `Application_MI_ARB/Application_UART/UART/src/app.c`

```c
__attribute__((keep, address(0x0C054F9C)))
const bl_footer_data_t imageFooterData = {
    // ...
    .secureEndAddress    = 0x0C014FFF,  // 0x0C000000 + 0x15000 - 1
    .nscEndAddress       = 0x0C03F3FF,  // 0x0C03F000 + 0x400 - 1
    .nonsecureEndAddress = 0x0C054F9B,  // 0x0C054F9C - 1
    // ...
};
```

**Step 4: Post-Build Signing Script**

**File:** `Application_MI_ARB/Application_UART/UART/PIC32CM_SG_APP.X/postBuildSigning.bat`

```batch
set SECURE_END=0x0C014FFF
set NSC_END=0x0C03F3FF
set NONSECURE_END=0x0C054F9B
set SIGNATURE_START=0x0C054FBC
set CRC_ADDR=0x0C054FFC
set FLASH_END=0x0C054FFF
```

### Verification Checklist

After updating all files, verify:
- [ ] Linker script lengths match `bl_config.h` slot sizes
- [ ] Footer address in `app.c` matches `BL_IMAGE0_FOOTER_START`
- [ ] End addresses in footer structure are one byte less than the next region's start
- [ ] Post-build script addresses match footer structure offsets
- [ ] Application builds without linker errors
- [ ] Post-build script generates valid signed image

---

## Debugging Tips

### Useful `pymdfu` commands

```
$ pymdfu -V
pymdfu version 2.5.1.9
MDFU protocol version 1.2.0

$ pymdfu update --tool serial --port <insert port number> --baudrate 115200 --image PIC32CM_TestApp.img
Upgrade finished successfully
```

- Append `-v debug` to the `pymdfu` command to enable verbose logging and inspect the data transfers.

### Viewing application output

Open the MPLAB® Data Visualizer and select **Display as text in terminal** on the Curiosity Pro's serial port to view the application's `printf` output.

Recommended Data Visualizer settings:

| Setting       | Value  |
| ------------- | ------ |
| Baud rate     | 115200 |
| Char Length   | 8      |
| Parity Bit    | None   |
| Stop Bits     | 1      |
| Data Terminal Ready (DTR)  | Enabled |
| Request To Send (RTS)      | Enabled |

### General tips

- Use the MPLAB® Data Visualizer to confirm the port and monitor serial output
- The on-board green LED indicates bootloader status; the red LED blinks at application entry
- Press **SW0** on the kit to re-enter bootloader mode and reinitiate an update

[Back to Top](#top-of-page)
