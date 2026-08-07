/*
 * © 2025 Microchip Technology Inc. and its subsidiaries.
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
 * @file        bl_app_verify.c
 * @ingroup     mdfu_client_32bit
 *
 * @brief       Contains APIs to support verification of the
 *              application image space.
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "bl_app_verify.h"
#include "bl_config.h"
#include "bl_result_type.h"
#include "bl_memory.h"
#include "bl_image_manager.h"
#include "../../../peripheral/fcw/plib_fcw.h"
#include "../../../peripheral/fcr/plib_fcr.h"
#include "../../../../../ecdsa.h"
#include "../../../../../sha256.h"

/**
 * @ingroup mdfu_client_32bit
 * @brief Calculates the CRC32 checksum for a specified memory region.
 *
 * This function computes the CRC32 checksum for a given range of memory starting
 * at the given address and spanning the specified length. The result is
 * stored in the provided CRC seed pointer. This function utilizes the DSU peripheral.
 *
 * @param [in] startAddress - Starting address of the memory block over which the CRC is calculated
 * @param [in] length - The length of the memory block in bytes
 * @param [in,out] crc - Pointer to a variable where the calculated CRC32 checksum will be stored. This variable must
 * be passed to the function with the CRC seed value set at the pointer.
 * @return None
 */
static void CRC32_Calculate(uint32_t startAddress, uint32_t length, uint32_t *crc);
/**
 * @ingroup mdfu_client_32bit
 * @brief Validates the CRC32 checksum for a specified memory region.
 *
 * This function checks the CRC32 checksum of a memory block against a
 * stored CRC value to verify data integrity, returning a value indicating
 * whether the validation was successful or not.
 *
 * @param [in] startAddress - The starting address of the memory block to validate
 * @param [in] length - The length of the memory block in bytes
 * @param [in] crcAddress - The address where the expected CRC32 checksum is stored
 * @return @ref BL_PASS - Bootloader verified the application image with no errors \n
 * @return @ref BL_FAIL - Bootloader encountered an error and failed unexpectedly \n
 * @return @ref BL_ERROR_VERIFICATION_FAIL - Bootloader image verification failed \n
 */
static bl_result_t CRC32_Validate(uint32_t startAddress, uint32_t length, uint32_t crcAddress);
/**
 * @ingroup mdfu_client_32bit
 * @def KEY_SLOT_TO_USE
 * @brief The key slot number to use in secure element for ECDSA verification.
 */
#define KEY_SLOT_TO_USE (13U)

#define EMPTY_ADDRESS (0xFFFFFFFFU)

static void CRC32_Calculate(uint32_t startAddress, uint32_t length, uint32_t *crc)
{
    // Set the CRC seed from the given pointer
    uint32_t workCrc = *crc;

    (void) FCR_CRCCalculate(startAddress, length, workCrc, &workCrc);

    // Set the CRC value in the given output pointer
    *crc = workCrc;
}


static bl_result_t CRC32_Validate(uint32_t startAddress, uint32_t length, uint32_t refAddress)
{
    bl_result_t result = BL_FAIL;
    uint32_t crc = 0xFFFFFFFFU;
    uint32_t refCRC = 0U;

    CRC32_Calculate(startAddress, length, &crc);
    bool status = FCW_Read(&refCRC, 4U, refAddress);
    
    if (status == true)
    {
       if (refCRC != crc)
        {
            result = BL_ERROR_VERIFICATION_FAIL;
        }
        else
        {
            result = BL_PASS;
        }
    }
    else
    {
        result = BL_FAIL;
    }

    return result;
}

bl_result_t BL_ImageVerify(void)
{
    // The staging area must always be validated when the FTP is connected to the core.
    // Verify the staging area
    bl_result_t verificationStatus = BL_ImageVerifyById((uint8_t)BL_STAGING_IMAGE_ID);

    // The protocol calls for having Anti-Rollback notify the host of the failure in versions at the time of the update
#if (BL_ANTI_ROLLBACK_ENABLED == 1)
    if (BL_PASS == verificationStatus)
    {
        // Perform rollback check on the data held at the staging area
        if (true == BL_ApplicationRollbackCheck((uint8_t)BL_STAGING_IMAGE_ID))
        {
            verificationStatus = BL_PASS;
        }
        else
        {
            verificationStatus = BL_ERROR_ROLLBACK_FAILURE;
        }
    }
#endif
    return verificationStatus;
}

/**
* @brief Translates footer addresses from execution slot to staging slot.
* @param [in,out] footer - Pointer to footer data (modified in place).
* @return None
*/
static void TranslateFooterToStaging(bl_footer_data_t *footer)
{
    footer->secureStartAddress    += BL_SECURE_SLOT_SIZE;
    footer->secureEndAddress      += BL_SECURE_SLOT_SIZE;
    footer->nscStartAddress       += BL_NSC_SLOT_SIZE;
    footer->nscEndAddress         += BL_NSC_SLOT_SIZE;
    footer->nonsecureStartAddress += BL_NONSECURE_SLOT_SIZE;
    footer->nonsecureEndAddress   += BL_NONSECURE_SLOT_SIZE;
}

bl_result_t BL_ImageVerifyById(uint8_t installLocationId)
{
    bl_result_t result = BL_ERROR_VERIFICATION_FAIL;
    crypto_Hash_Status_E status;
    static uint8_t sha256Result[32];

    bl_footer_data_t footerData;
    footerData.applicationId = 0U;
    footerData.applicationVersion = 0U;
    footerData.secureStartAddress = 0U;
    footerData.secureEndAddress = 0U;
    footerData.nscStartAddress = 0U;
    footerData.nscEndAddress = 0U;
    footerData.nonsecureStartAddress = 0U;
    footerData.nonsecureEndAddress = 0U;
    footerData.verificationData = 0U;
    (void)memset(footerData.signature, 0, sizeof(footerData.signature));

    (void)BL_ApplicationFooterRead(installLocationId, &footerData);

    // Footer contains exec slot addresses - translate if verifying staging area
    if (installLocationId == (uint8_t)BL_STAGING_IMAGE_ID)
    {
        TranslateFooterToStaging(&footerData);
    }

    if ((footerData.secureStartAddress >= (uint32_t)BL_APPLICATION_START_ADDRESS) && (footerData.secureStartAddress != EMPTY_ADDRESS))
    {
        status = SHA256_Multi_Step(&footerData, sha256Result);

        if (status == CRYPTO_HASH_SUCCESS)
        {
            // Verify signature over combined hash
            crypto_DigiSign_Status_E sigStatus = ecdsa_verify_stored(
                sha256Result,
                footerData.signature,
                KEY_SLOT_TO_USE
            );

            if (sigStatus == CRYPTO_DIGISIGN_SUCCESS)
            {
                result = BL_PASS;
            }
        }
    }
    else
    {
        result = BL_ERROR_INVALID_ARGUMENTS;
    }

    return result;
}