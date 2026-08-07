/**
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
 *
 * @file        bl_app_verify.c
 * @ingroup     mdfu_client_32bit
 *
 * @brief       Contains APIs to support verification of the
 *              application image space.
 */

#include <stdint.h>
#include <stdbool.h>
#include "bl_app_verify.h"
#include "bl_config.h"
#include "bl_result_type.h"
#include "../../../peripheral/fcw/plib_fcw.h"
#include "../../../peripheral/fcr/plib_fcr.h"
#include "../../../../../ecdsa.h"
#include "../../../../../sha256.h"

/**
 * @ingroup mdfu_client_32bit
 * @brief Calculates the CRC32 checksum for a specified memory region.
 *
 * This function computes the CRC32 checksum for given range of memory starting
 * at the given address and spanning the specified length. The result is
 * stored in the provided CRC seed pointer. This function utilized the DSU peripheral.
 *
 * @param [in] startAddress - The starting address of the memory block to calculate the CRC for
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
 * stored CRC value to verify data integrity and then returns a value indicating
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
* @ingroup mdfu_client_8bit_core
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
    bl_result_t result = BL_ERROR_VERIFICATION_FAIL;
    crypto_DigiSign_Status_E status;
    static uint8_t sha256Result[32];
    
    bl_footer_data_t footerData = {
        .applicationId = 0U,
        .applicationVersion = 0U,
        .verificationEndAddress = 0U,
        .verificationStartAddress = 0U,
        .signature = {0U},
        
        /* cppcheck-suppress misra-c2012-9.2; false Positive */
        .verificationData = 0U
    };
    bool isVerified = false;
    
    (void)FCW_Read(&footerData, sizeof(bl_footer_data_t), 0x0C07FFACU);
   
    if ((footerData.verificationStartAddress != EMPTY_ADDRESS) || (footerData.verificationEndAddress != EMPTY_ADDRESS)){
        
        (void)SHA256(footerData.verificationStartAddress, footerData.verificationEndAddress, sha256Result);
        
        status = ecdsa_verify_stored(sha256Result, footerData.signature, KEY_SLOT_TO_USE);
        
        if (status == CRYPTO_DIGISIGN_SUCCESS)
        {
            result = BL_PASS;
        }
        else
        {
            result = BL_ERROR_VERIFICATION_FAIL;
        }
        
    }
    else
    {
        result = BL_ERROR_INVALID_ARGUMENTS;
    }
    
    return result;
}