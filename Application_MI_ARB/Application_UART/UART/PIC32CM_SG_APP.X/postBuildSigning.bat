@echo off

REM ============================================================================
REM Secure post-build script:
REM - Normalizes flash contents
REM - Hashes and signs application binary
REM - Injects signature into application header
REM - Generates final bootloader image

REM Command: .${_/_}postBuildSigning${ShExtension} ${ImageDir} ${ProjectName} $(MP_CC_DIR)
REM Post-build script arguments
REM      %1 = IMAGE DIRECTORY
REM      %2 = PROJECT NAME
REM      %3 = xc32 objcopy directory
REM ============================================================================

REM Secure and Non-secure unified hex image
set INPUT_IMAGE_PATH=%1\%2.X.production.unified.hex

REM Output firmware image
set OUTPUT_IMAGE_PATH="PIC32CM_TestApp.img"

REM Bootloader configuration (memory layout, signature offsets)
set CONFIG_FILE_PATH="..\..\..\..\Bootloader\Bootloader_UART\UART_secure\src\config\default\bootloader\configurations\bootloader_configuration.toml"

REM ----------------------------------------------------------------------
REM Address Variables (continuous memory layout)
REM ----------------------------------------------------------------------
set APP_START=C000000
set APP_END=C07FFBB
set SIGNATURE_START=C07FFBC
set CRC_ADDR=C07FFFC
set FLASH_END=C07FFFF

REM ----------------------------------------------------------------------------
REM Blank signature region so it is excluded from hash calculation
REM ----------------------------------------------------------------------------
hexmate r%APP_START%-%FLASH_END%,%INPUT_IMAGE_PATH% -O%1\temp_original_copy.X.production.hex -FILL=w1:0x00,0x00@0x%SIGNATURE_START%:0x%FLASH_END%

REM ----------------------------------------------------------------------------
REM Fill unused application flash with 0xFF for deterministic hashing
REM ----------------------------------------------------------------------------
hexmate r0-FFFFFFFF,%1\temp_original_copy.X.production.hex -O%1\temp_original_copy.X.production.hex -FILL=w1:0xFF,0xFF@0x%APP_START%:0x%FLASH_END%

REM ----------------------------------------------------------------------------
REM Extract application region used for verification/signature
REM ----------------------------------------------------------------------------
hexmate r%APP_START%-%APP_END%,%1\temp_original_copy.X.production.hex -O%1\temp_original_copy.X.production.hex

REM ----------------------------------------------------------------------------
REM Convert application HEX to binary
REM ----------------------------------------------------------------------------
"%~3\bin\pic32c-objcopy.exe" --remove-section=.gnu.sgstubs -I ihex -O binary %1\temp_original_copy.X.production.hex %1\%2.X.production.unified.bin

REM ----------------------------------------------------------------------------
REM Generate SHA-256 hash of application binary
REM ----------------------------------------------------------------------------
openssl dgst -sha256 -binary %1\%2.X.production.unified.bin > %1\hash.bin

REM ----------------------------------------------------------------------------
REM Sign application binary (DER encoded signature)
REM ----------------------------------------------------------------------------
openssl dgst -sha256 -sign .\private_key.pem %1\%2.X.production.unified.bin > %1\%2.X.production.unified.bin.signature.der

REM ----------------------------------------------------------------------------
REM Verify signature using public key (optional sanity check)
REM ----------------------------------------------------------------------------
openssl dgst -sha256 -verify "public_key.pem" -signature %1\%2.X.production.unified.bin.signature.der %1\%2.X.production.unified.bin

REM ----------------------------------------------------------------------------
REM Convert DER signature to raw binary format (bootloader expects raw)
REM ----------------------------------------------------------------------------
python "signature_der_to_bin.py" %1\%2.X.production.unified.bin.signature.der %1\%2.X.production.unified.bin.signature.bin

REM ----------------------------------------------------------------------------
REM Convert raw signature binary to HEX
REM ----------------------------------------------------------------------------
"%~3\bin\pic32c-objcopy.exe" --remove-section=.gnu.sgstubs -I binary -O ihex %1\%2.X.production.unified.bin.signature.bin %1\%2.X.production.unified.bin.signature.hex

REM ----------------------------------------------------------------------------
REM Merge signature into application header
REM ----------------------------------------------------------------------------
hexmate r0-3Fs%SIGNATURE_START%,%1\%2.X.production.unified.bin.signature.hex r%APP_START%-%APP_END%,%1\%2.X.production.unified.hex r%CRC_ADDR%-%FLASH_END%,%1\%2.X.production.unified.hex -O%1\%2.X.production.unified.hex

REM ----------------------------------------------------------------------------
REM Final flash fill and enforce INHX32 format
REM ----------------------------------------------------------------------------
hexmate r0x%APP_START%-0x%FLASH_END%,%1\%2.X.production.unified.hex -O%1\%2.X.production.unified.hex -FILL=w2:0xFFFF@0x%APP_START%:0x%FLASH_END% -format=inhx32

REM ----------------------------------------------------------------------------
REM Calculate and store the CRC32 Hash
REM ----------------------------------------------------------------------------
hexmate %INPUT_IMAGE_PATH% -O%INPUT_IMAGE_PATH% +-CK=%APP_START%-0x%APP_END%@%CRC_ADDR%+FFFFFFFFg-5w-4p04C11DB7 -format=inhx32

REM ----------------------------------------------------------------------------
REM Build final bootloader-compatible image
REM ----------------------------------------------------------------------------
pyfwimagebuilder build -i %1\%2.X.production.unified.hex -c %CONFIG_FILE_PATH% -o %OUTPUT_IMAGE_PATH%

REM ----------------------------------------------------------------------------
REM Cleanup temporary files
REM ----------------------------------------------------------------------------
del %1\temp_original_copy.X.production.hex
del %1\%2.X.production.unified.bin
del %1\%2.X.production.unified.bin.signature.der
del %1\%2.X.production.unified.bin.signature.bin
del %1\%2.X.production.unified.bin.signature.hex
del %1\hash.bin
