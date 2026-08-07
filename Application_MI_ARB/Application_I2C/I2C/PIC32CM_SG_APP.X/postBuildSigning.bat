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
REM ============================================================================

REM Secure and Non-secure unified hex image
set INPUT_IMAGE_PATH=%1\%2.X.production.unified.hex

REM Output firmware image
set OUTPUT_IMAGE_PATH="PIC32CM_TestApp_v3.img"

REM Bootloader configuration (memory layout, signature offsets)
set CONFIG_FILE_PATH="..\..\..\..\Bootloader\Bootloader_I2C\I2C_secure\src\config\default\bootloader\configurations\bootloader_configuration.toml"

REM ----------------------------------------------------------------------
REM Address Variables (derived from APP_FOOTER structure)
REM ----------------------------------------------------------------------
set SECURE_START=C000000
set SECURE_END=C01EFFF
set NSC_START=C03F000
set NSC_END=C03F7FF
set NONSECURE_START=C040000
set NONSECURE_END=C05FF9B
set END_OF_APP=C05FFBB
set SIGNATURE_START=C05FFBC
set CRC_ADDR=C05FFFC
set FLASH_END=C05FFFF

REM ----------------------------------------------------------------------------
REM Blank signature region so it is excluded from hash calculation
REM ----------------------------------------------------------------------------
hexmate r%SECURE_START%-%FLASH_END%,%INPUT_IMAGE_PATH% -O%1\temp_original_copy.X.production.hex -FILL=w1:0x00,0x00@0x%SIGNATURE_START%:0x%FLASH_END%

REM ----------------------------------------------------------------------------
REM Fill unused application flash with 0xFF for deterministic hashing
REM ----------------------------------------------------------------------------
hexmate r0-FFFFFFFF,%1\temp_original_copy.X.production.hex -O%1\temp_original_copy.X.production.hex -FILL=w1:0xFF,0xFF@0x%SECURE_START%:0x%FLASH_END%

REM ----------------------------------------------------------------------------
REM Extract each region separately
REM ----------------------------------------------------------------------------
hexmate r0x%SECURE_START%-0x%SECURE_END%,%1\temp_original_copy.X.production.hex -O%1\region_secure.hex
hexmate r0x%NSC_START%-0x%NSC_END%,%1\temp_original_copy.X.production.hex -O%1\region_nsc.hex
hexmate r0x%NONSECURE_START%-0x%NONSECURE_END%,%1\temp_original_copy.X.production.hex -O%1\region_nonsecure.hex

REM ----------------------------------------------------------------------------
REM Convert each region HEX to binary
REM ----------------------------------------------------------------------------
"%~3\bin\pic32c-objcopy.exe" -I ihex -O binary %1\region_secure.hex %1\region_secure.bin
"%~3\bin\pic32c-objcopy.exe" -I ihex -O binary %1\region_nsc.hex %1\region_nsc.bin
"%~3\bin\pic32c-objcopy.exe" -I ihex -O binary %1\region_nonsecure.hex %1\region_nonsecure.bin

REM ----------------------------------------------------------------------------
REM Concatenate binaries in same order as bootloader multi-step SHA
REM ----------------------------------------------------------------------------
copy /b %1\region_secure.bin + %1\region_nsc.bin + %1\region_nonsecure.bin %1\%2.X.production.unified.bin

REM ----------------------------------------------------------------------------
REM Generate SHA-256 hash of concatenated binary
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
hexmate r0-3Fs%SIGNATURE_START%,%1\%2.X.production.unified.bin.signature.hex r%SECURE_START%-%END_OF_APP%,%1\%2.X.production.unified.hex r%CRC_ADDR%-%FLASH_END%,%1\%2.X.production.unified.hex -O%1\%2.X.production.unified.hex

REM ----------------------------------------------------------------------------
REM Final flash fill and enforce INHX32 format
REM ----------------------------------------------------------------------------
hexmate r0x%SECURE_START%-0x%FLASH_END%,%1\%2.X.production.unified.hex -O%1\%2.X.production.unified.hex -FILL=w2:0xFFFF@0x%SECURE_START%:0x%FLASH_END% -format=inhx32

REM ----------------------------------------------------------------------------
REM Calculate and store the CRC32 Hash
REM ----------------------------------------------------------------------------
hexmate %INPUT_IMAGE_PATH% -O%INPUT_IMAGE_PATH% +-CK=%SECURE_START%-0x%NONSECURE_END%@%CRC_ADDR%+FFFFFFFFg-5w-4p04C11DB7 -format=inhx32

REM ----------------------------------------------------------------------------
REM Build final bootloader-compatible image
REM ----------------------------------------------------------------------------
pyfwimagebuilder build -i %1\%2.X.production.unified.hex -c %CONFIG_FILE_PATH% -o %OUTPUT_IMAGE_PATH%

REM ----------------------------------------------------------------------------
REM Cleanup temporary files
REM ----------------------------------------------------------------------------
del %1\temp_original_copy.X.production.hex
del %1\region_secure.hex
del %1\region_nsc.hex
del %1\region_nonsecure.hex
del %1\region_secure.bin
del %1\region_nsc.bin
del %1\region_nonsecure.bin
del %1\%2.X.production.unified.bin
del %1\%2.X.production.unified.bin.signature.der
del %1\%2.X.production.unified.bin.signature.bin
del %1\%2.X.production.unified.bin.signature.hex
del %1\hash.bin