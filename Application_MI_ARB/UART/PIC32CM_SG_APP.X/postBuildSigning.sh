#!/bin/bash

# ============================================================================
# Secure post-build script:
# - Normalizes flash contents
# - Hashes and signs application binary
# - Injects signature into application header
# - Generates final bootloader image

# Command: .${_/_}postBuildSigning${ShExtension} ${ImageDir} ${ProjectName} $(MP_CC_DIR)
# Post-build script arguments
#      $1 = IMAGE DIRECTORY
#      $2 = PROJECT NAME
#      $3 = xc32 objcopy directory
# ============================================================================

# Secure and Non-secure unified hex image
INPUT_IMAGE_PATH="$1/$2.X.production.unified.hex"

# Output firmware image
OUTPUT_IMAGE_PATH="PIC32CM_TestApp_v1.img"

# Bootloader configuration (memory layout, signature offsets)
CONFIG_FILE_PATH="../../../Bootloader/UART_secure/src/config/default/bootloader/configurations/bootloader_configuration.toml"

# ----------------------------------------------------------------------
# Address Variables (derived from APP_FOOTER structure)
# ----------------------------------------------------------------------
SECURE_START=C000000
SECURE_END=C01EFFF
NSC_START=C03F000
NSC_END=C03F7FF
NONSECURE_START=C040000
NONSECURE_END=C05FF9B
END_OF_APP=C05FFBB
SIGNATURE_START=C05FFBC
CRC_ADDR=C05FFFC
FLASH_END=C05FFFF

# ----------------------------------------------------------------------------
# Blank signature region so it is excluded from hash calculation
# ----------------------------------------------------------------------------
hexmate r${SECURE_START}-${FLASH_END},"${INPUT_IMAGE_PATH}" -O"$1/temp_original_copy.X.production.hex" -FILL=w1:0x00,0x00@0x${SIGNATURE_START}:0x${FLASH_END}

# ----------------------------------------------------------------------------
# Fill unused application flash with 0xFF for deterministic hashing
# ----------------------------------------------------------------------------
hexmate r0-FFFFFFFF,"$1/temp_original_copy.X.production.hex" -O"$1/temp_original_copy.X.production.hex" -FILL=w1:0xFF,0xFF@0x${SECURE_START}:0x${FLASH_END}

# ----------------------------------------------------------------------------
# Extract each region separately
# ----------------------------------------------------------------------------
hexmate r0x${SECURE_START}-0x${SECURE_END},"$1/temp_original_copy.X.production.hex" -O"$1/region_secure.hex"
hexmate r0x${NSC_START}-0x${NSC_END},"$1/temp_original_copy.X.production.hex" -O"$1/region_nsc.hex"
hexmate r0x${NONSECURE_START}-0x${NONSECURE_END},"$1/temp_original_copy.X.production.hex" -O"$1/region_nonsecure.hex"

# ----------------------------------------------------------------------------
# Convert each region HEX to binary
# ----------------------------------------------------------------------------
"$3/bin/pic32c-objcopy" -I ihex -O binary "$1/region_secure.hex" "$1/region_secure.bin"
"$3/bin/pic32c-objcopy" -I ihex -O binary "$1/region_nsc.hex" "$1/region_nsc.bin"
"$3/bin/pic32c-objcopy" -I ihex -O binary "$1/region_nonsecure.hex" "$1/region_nonsecure.bin"

# ----------------------------------------------------------------------------
# Concatenate binaries in same order as bootloader multi-step SHA
# ----------------------------------------------------------------------------
cat "$1/region_secure.bin" "$1/region_nsc.bin" "$1/region_nonsecure.bin" > "$1/$2.X.production.unified.bin"

# ----------------------------------------------------------------------------
# Generate SHA-256 hash of concatenated binary
# ----------------------------------------------------------------------------
openssl dgst -sha256 -binary "$1/$2.X.production.unified.bin" > "$1/hash.bin"

# ----------------------------------------------------------------------------
# Sign application binary (DER encoded signature)
# ----------------------------------------------------------------------------
openssl dgst -sha256 -sign ./private_key.pem "$1/$2.X.production.unified.bin" > "$1/$2.X.production.unified.bin.signature.der"

# ----------------------------------------------------------------------------
# Verify signature using public key (optional sanity check)
# ----------------------------------------------------------------------------
openssl dgst -sha256 -verify "public_key.pem" -signature "$1/$2.X.production.unified.bin.signature.der" "$1/$2.X.production.unified.bin"

# ----------------------------------------------------------------------------
# Convert DER signature to raw binary format (bootloader expects raw)
# ----------------------------------------------------------------------------
python "signature_der_to_bin.py" "$1/$2.X.production.unified.bin.signature.der" "$1/$2.X.production.unified.bin.signature.bin"

# ----------------------------------------------------------------------------
# Convert raw signature binary to HEX
# ----------------------------------------------------------------------------
"$3/bin/pic32c-objcopy" --remove-section=.gnu.sgstubs -I binary -O ihex "$1/$2.X.production.unified.bin.signature.bin" "$1/$2.X.production.unified.bin.signature.hex"

# ----------------------------------------------------------------------------
# Merge signature into application header
# ----------------------------------------------------------------------------
hexmate r0-3Fs${SIGNATURE_START},"$1/$2.X.production.unified.bin.signature.hex" r${SECURE_START}-${END_OF_APP},"$1/$2.X.production.unified.hex" r${CRC_ADDR}-${FLASH_END},"$1/$2.X.production.unified.hex" -O"$1/$2.X.production.unified.hex"

# ----------------------------------------------------------------------------
# Final flash fill and enforce INHX32 format
# ----------------------------------------------------------------------------
hexmate r0x${SECURE_START}-0x${FLASH_END},"$1/$2.X.production.unified.hex" -O"$1/$2.X.production.unified.hex" -FILL=w2:0xFFFF@0x${SECURE_START}:0x${FLASH_END} -format=inhx32

# ----------------------------------------------------------------------------
# Calculate and store the CRC32 Hash
# ----------------------------------------------------------------------------
hexmate "${INPUT_IMAGE_PATH}" -O"${INPUT_IMAGE_PATH}" +-CK=${SECURE_START}-0x${NONSECURE_END}@${CRC_ADDR}+FFFFFFFFg-5w-4p04C11DB7 -format=inhx32

# ----------------------------------------------------------------------------
# Build final bootloader-compatible image
# ----------------------------------------------------------------------------
pyfwimagebuilder build -i "$1/$2.X.production.unified.hex" -c "${CONFIG_FILE_PATH}" -o "${OUTPUT_IMAGE_PATH}"

# ----------------------------------------------------------------------------
# Cleanup temporary files
# ----------------------------------------------------------------------------
rm -f "$1/temp_original_copy.X.production.hex"
rm -f "$1/region_secure.hex"
rm -f "$1/region_nsc.hex"
rm -f "$1/region_nonsecure.hex"
rm -f "$1/region_secure.bin"
rm -f "$1/region_nsc.bin"
rm -f "$1/region_nonsecure.bin"
rm -f "$1/$2.X.production.unified.bin"
rm -f "$1/$2.X.production.unified.bin.signature.der"
rm -f "$1/$2.X.production.unified.bin.signature.bin"
rm -f "$1/$2.X.production.unified.bin.signature.hex"
rm -f "$1/hash.bin"
