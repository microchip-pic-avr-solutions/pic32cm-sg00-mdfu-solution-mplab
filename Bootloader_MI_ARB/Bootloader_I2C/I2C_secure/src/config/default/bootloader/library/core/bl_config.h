/*
 * � 2025 Microchip Technology Inc. and its subsidiaries.
 *
 * Subject to your compliance with these terms, you may use Microchip
 * software and any derivatives exclusively with Microchip products.
 * It is your responsibility to comply with third party license terms
 * applicable to your use of third party software (including open
 * source software) that may accompany Microchip software.
 *
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES,
 * WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE,
 * INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,
 * MERCHANTABILITY, AND FITNESS FOR A PARTICULAR PURPOSE.
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL,
 * PUNITIVE, INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE
 * OF ANY KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED,
 * EVEN IF MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE
 * DAMAGES ARE FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW,
 * MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN ANY WAY RELATED TO
 * THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY, THAT YOU
 * HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 */

/**
 * @file        bl_config.h
 * @ingroup     mdfu_client_32bit
 *
 * @brief       Contains macros and type definitions related to the
 *              bootloader client device configuration and bootloader settings.
 */

#ifndef BL_BOOT_CONFIG_H
/* cppcheck-suppress misra-c2012-2.5; This is a false positive. */
#define BL_BOOT_CONFIG_H
#include "../../../peripheral/fcw/plib_fcw.h"

/*============================================================================= 
 * General Bootloader Definitions
 ============================================================================= */
/**
 * @ingroup mdfu_client_32bit
 * @def BL_IMAGE_FORMAT_MAJOR_VERSION
 * @brief Represents the major version of the image format that is
 * understood by the bootloader core. \n
 */
#define BL_IMAGE_FORMAT_MAJOR_VERSION (0x1)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_IMAGE_FORMAT_MINOR_VERSION
 * @brief Represents the minor version of the image format that is
 * understood by the bootloader core. \n
 */
#define BL_IMAGE_FORMAT_MINOR_VERSION (0x0)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_IMAGE_FORMAT_PATCH_VERSION
 * @brief Represents the patch version of the image format that is
 * understood by the bootloader core. \n
 */
#define BL_IMAGE_FORMAT_PATCH_VERSION (0x0)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_VECTORED_INTERRUPTS_ENABLED
 * @brief Indicates that the bootloader supports vectored interrupts in the application.
 *
 * @note Not needed by all architectures.
 */
#define BL_VECTORED_INTERRUPTS_ENABLED (0)
/**
 * @ingroup mdfu_client_32bit
 * @def ASM_VECTOR
 * @brief Macro defined to jump the program to the application reset location.
 */
#define ASM_VECTOR              asm("bx %0"::"r" (reset_vector))
/*============================================================================= 
 * Device Specific Definitions
 ============================================================================= */
/**
 * @ingroup mdfu_client_32bit
 * @def BL_DEVICE_ID_START_ADDRESS_U
 * @brief Device ID address.
 */
#define BL_DEVICE_ID_START_ADDRESS_U (DSU_BASE_ADDRESS + 0x120)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_APPLICATION_START_ADDRESS
 * @brief Start of the application memory space.
 */
#define BL_APPLICATION_START_ADDRESS (0xC000000)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_APPLICATION_END_ADDRESS
 * @brief End of the application memory space.
 */
#define BL_APPLICATION_END_ADDRESS (0xC080000)

/*============================================================================= 
 * Entry Pattern and Verification Definitions
 ============================================================================= */
/**
 * @ingroup mdfu_client_32bit
 * @def BL_SOFTWARE_ENTRY_PATTERN_START
 * @brief Start address of the software entry pattern array.
 */
#define BL_SOFTWARE_ENTRY_PATTERN_START (0x20000000U + (0x00020000U - 16U))
/**
 * @ingroup mdfu_client_32bit
 * @def BL_SOFTWARE_ENTRY_PATTERN
 * @brief 32-bit pattern used to indicate that a software entry has been requested.
 */
#define BL_SOFTWARE_ENTRY_PATTERN (0x5048434DU)
/**
 * @ingroup mdfu_client_32bit
 * @def HASH_DATA_SIZE
 * @brief Size of the verification hash data in bytes.
 */
#define BL_HASH_DATA_SIZE (4U)
/**
 * @ingroup mdfu_client_8bit_core
 * @def SIGNATURE_LENGTH
 * The size of the ECDSA signature.
 */
#define SIGNATURE_LENGTH      (64U)

/**
* @ingroup mdfu_client_8bit_core
* @struct bl_footer_data_t
* @brief Contains metadata for the bootloader footer.
* @var bl_footer_data_t::applicationId
* Contains the identifier for the application. The high byte identifies where the image can be executed from (0x00 in most cases). The low byte identifies the image space where it will be stored.
* @var bl_footer_data_t::applicationVersion
* Contains the version of the application.
* @var bl_footer_data_t::verificationEndAddress
* Contains the end address for verification.
* @var bl_footer_data_t::verificationStartAddress
* Contains the start address for verification.
* @var bl_footer_data_t::signature
* Contains the application signature.
* @var bl_footer_data_t::verificationData
* Contains the verification hash value for verification.
*/
typedef struct
  {
      uint32_t applicationId;
      uint32_t applicationVersion;
      uint32_t secureStartAddress;
      uint32_t secureEndAddress;
      uint32_t nscStartAddress;
      uint32_t nscEndAddress;
      uint32_t nonsecureStartAddress;
      uint32_t nonsecureEndAddress;
      uint8_t signature[SIGNATURE_LENGTH];
      uint32_t verificationData;
  } bl_footer_data_t;

  
/*============================================================================= 
 * Multi-Image and Anti-Rollback Definitions
 ============================================================================= */
  
/* @ingroup mdfu_client_32bit
* @enum bl_image_id_t
* @brief Contains the code corresponding to the various image IDs used in the system.
* @var bl_image_id_t::IMAGE_0
* 0x00 - Execution slot (Secure: 0xC00F000-0xC01FFFF, NSC: 0xC03F000-0xC03F7FF, Non-Secure: 0xC040000-0xC05FFFF)
* @var bl_image_id_t::IMAGE_1
* 0x01 - Staging/Backup slot (Secure: 0xC020000-0xC03EFFF, NSC: 0xC03F800-0xC03FFFF, Non-Secure: 0xC060000-0xC07FFFF)
*/
typedef enum
{
    IMAGE_0 = 0x00, /**< Execution slot */
    IMAGE_1        /**< Staging/Backup slot */
} bl_image_id_t;
/**
 * @ingroup mdfu_client_32bit
 * @def BL_APPLICATION_IMAGE_COUNT
 * @brief Number to represent how many image spaces are configured by the bootloader.
 */
#define BL_APPLICATION_IMAGE_COUNT (2U)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_ANTI_ROLLBACK_ENABLED
 * @brief Defines whether the anti-rollback feature is enabled or not.
 * When enabled, version checking prevents downgrade attacks.
 */
#define BL_ANTI_ROLLBACK_ENABLED (1U)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_RESTORATION_FROM_BACKUP_ENABLED
 * @brief Defines whether the backup image restoration feature is enabled or not.
 * Requires BL_APPLICATION_IMAGE_COUNT > 2 and a backup slot (IMAGE_2).
 * Set to 0 for dual-slot (exec + staging) configurations.
 */
#define BL_RESTORATION_FROM_BACKUP_ENABLED (0U)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_STAGING_IMAGE_ID
 * @brief Image area ID that identifies the download location of the transferred data.
 * For multi-image, staging is IMAGE_1 (the second slot).
 */
#define BL_STAGING_IMAGE_ID (1U)

/**
 * @ingroup mdfu_client_32bit
 * @def APPLICATION_SLOT_ID_DATA_SIZE
 * @brief Size of the application ID data in bytes.
 */
#define APPLICATION_SLOT_ID_DATA_SIZE (4U)
/**
 * @ingroup mdfu_client_32bit
 * @def APPLICATION_VERSION_DATA_SIZE
 * @brief Size of the version data in bytes.
 */
#define APPLICATION_VERSION_DATA_SIZE (4U)
/**
 * @ingroup mdfu_client_32bit
 * @def VERIFY_END_ADDRESS_SIZE
 * @brief Size of the verify end address data in bytes.
 */
#define VERIFY_END_ADDRESS_SIZE (4U)
/**
 * @ingroup mdfu_client_32bit
 * @def VERIFY_START_ADDRESS_SIZE
 * @brief Size of the verify start address data in bytes.
 */
#define VERIFY_START_ADDRESS_SIZE (4U)

/*=============================================================================
 * Memory Region Configuration (User-Modifiable)
 ============================================================================= */
/**
 * @ingroup mdfu_client_32bit
 * @def BL_SECURE_REGION_AVAILABLE
 * @brief Total physical secure memory space available for application images.
 */
#define BL_SECURE_REGION_AVAILABLE      (0x3F000U)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_NSC_REGION_AVAILABLE
 * @brief Total physical NSC memory space available for application images.
 */
#define BL_NSC_REGION_AVAILABLE         (0x1000U)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_NONSECURE_REGION_AVAILABLE
 * @brief Total physical non-secure memory space available for application images.
 */
#define BL_NONSECURE_REGION_AVAILABLE   (0x40000U)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_NSC_SLOT_SIZE
 * @brief NSC slots do not require page-alignment across slots.
 */
#define BL_NSC_SLOT_SIZE                (0x800U)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_IMAGE0_SECURE_START
 * @brief Base address of the secure region for Image 0.
 */
#define BL_IMAGE0_SECURE_START          (0x0C000000U)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_IMAGE0_NSC_START
 * @brief Base address of the NSC region for Image 0.
 */
#define BL_IMAGE0_NSC_START             (0x0C03F000U)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_IMAGE0_NONSECURE_START
 * @brief Base address of the non-secure region for Image 0.
 */
#define BL_IMAGE0_NONSECURE_START       (0x0C040000U)

/*=============================================================================
 * Memory Region Calculated Values 
 ============================================================================= */
/**
 * @ingroup mdfu_client_32bit
 * @def BL_SLOT_ALIGNMENT
 * @brief Minimum alignment for slot sizes to ensure page-aligned slot boundaries.
 */
#define BL_SLOT_ALIGNMENT               (FCW_FLASH_PAGESIZE * BL_APPLICATION_IMAGE_COUNT)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_SECURE_REGION_SIZE
 * @brief Usable secure region size, rounded down to ensure page-aligned slots.
 */
#define BL_SECURE_REGION_SIZE           ((BL_SECURE_REGION_AVAILABLE / BL_SLOT_ALIGNMENT) * BL_SLOT_ALIGNMENT)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_NSC_REGION_SIZE
 * @brief Total NSC region size, derived from user-specified slot size.
 */
#define BL_NSC_REGION_SIZE              (BL_NSC_SLOT_SIZE * BL_APPLICATION_IMAGE_COUNT)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_NONSECURE_REGION_SIZE
 * @brief Usable non-secure region size, rounded down to ensure page-aligned slots.
 */
#define BL_NONSECURE_REGION_SIZE        ((BL_NONSECURE_REGION_AVAILABLE / BL_SLOT_ALIGNMENT) * BL_SLOT_ALIGNMENT)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_SECURE_SLOT_SIZE
 * @brief Size of each secure slot, guaranteed page-aligned.
 */
#define BL_SECURE_SLOT_SIZE             (BL_SECURE_REGION_SIZE / BL_APPLICATION_IMAGE_COUNT)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_NONSECURE_SLOT_SIZE
 * @brief Size of each non-secure slot, guaranteed page-aligned.
 */
#define BL_NONSECURE_SLOT_SIZE          (BL_NONSECURE_REGION_SIZE / BL_APPLICATION_IMAGE_COUNT)
/**
 * @ingroup mdfu_client_32bit
 * @def BL_STAGING_IMAGE_START
 * @brief Start of the staging/download space (IMAGE_1 Secure region).
 */
#define BL_STAGING_IMAGE_START          (BL_IMAGE0_SECURE_START + (BL_STAGING_IMAGE_ID * BL_SECURE_SLOT_SIZE))
/**
 * @ingroup mdfu_client_32bit
 * @def BL_STAGING_IMAGE_END
 * @brief End of the staging/download space (IMAGE_1 Non-Secure region end).
 */
#define BL_STAGING_IMAGE_END            (BL_IMAGE0_NONSECURE_START + ((BL_STAGING_IMAGE_ID + 1U) * BL_NONSECURE_SLOT_SIZE))
/**
* @ingroup mdfu_client_32bit
* @def BL_FOOTER_SIZE
* @brief Size of the application footer structure in bytes.
*/
#define BL_FOOTER_SIZE          (sizeof(bl_footer_data_t))
/**
 * @ingroup mdfu_client_32bit
 * @def BL_IMAGE0_FOOTER_START
 * @brief Base address of the footer for Image 0.
 */
#define BL_IMAGE0_FOOTER_START  (BL_IMAGE0_NONSECURE_START + BL_NONSECURE_SLOT_SIZE - BL_FOOTER_SIZE)

#endif // BL_BOOT_CONFIG_H
