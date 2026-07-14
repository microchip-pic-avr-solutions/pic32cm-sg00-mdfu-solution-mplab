/*
 * © 2026 Microchip Technology Inc. and its subsidiaries.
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
 * @file        bl_image_manager.c
 * @ingroup     bl_image_manager
 *
 * @brief       This file contains APIs to support application
 *              footer data operations and validation operations for the
 *              32-bit MDFU Client library.
 *
 * @see @ref    mdfu_client_32bit
 */

 /**@misradeviation{@required, 7.2} The MACRO is used in the bl_interrupt file as an argument for
 * assembly instructions, which requires the value to be a pure hexadecimal number without the appended
 * U or u.
 */
 
#include <string.h>
#include "bl_image_manager.h"
#include "bl_config.h"

uint32_t BL_ApplicationStartAddressGet(uint8_t imageId, bl_mem_regions_t
region)
{
    uint32_t imageStartAddress = 0x00U;

    if (imageId < (uint8_t)BL_APPLICATION_IMAGE_COUNT)
    {
        switch (region)
        {
            case BL_SECURE:
                imageStartAddress = BL_IMAGE0_SECURE_START + ((uint32_t)imageId * BL_SECURE_SLOT_SIZE);
                break;
            case BL_NSC:
                imageStartAddress = BL_IMAGE0_NSC_START + ((uint32_t)imageId * BL_NSC_SLOT_SIZE);
                break;
            case BL_NONSECURE:
                imageStartAddress = BL_IMAGE0_NONSECURE_START + ((uint32_t)imageId * BL_NONSECURE_SLOT_SIZE);
                break;
            default:
                /* No action required */
                break;
        }
    }

    return imageStartAddress;
}

uint32_t BL_ApplicationEndAddressGet(uint8_t imageId, bl_mem_regions_t region)
{
    uint32_t imageEndAddress = 0x00U;
    uint32_t slotSize = 0x00U;

    if (imageId < (uint8_t)BL_APPLICATION_IMAGE_COUNT)
    {
        switch (region)
        {
            case BL_SECURE:
                slotSize = BL_SECURE_SLOT_SIZE;
                break;
            case BL_NSC:
                slotSize = BL_NSC_SLOT_SIZE;
                break;
            case BL_NONSECURE:
                slotSize = BL_NONSECURE_SLOT_SIZE;
                break;
            default:
                /* No action required - slotSize remains 0 */
                break;
        }

        if (slotSize != 0U)
        {
            imageEndAddress = BL_ApplicationStartAddressGet(imageId, region) + slotSize - 1U;
        }
    }

    return imageEndAddress;
}
/* cppcheck-suppress misra-c2012-8.7; For a driver API that is made available to users through external linkage, users have the option to add this API to the application. */
uint32_t BL_ApplicationFooterStartAddressGet(uint8_t imageId)
{
    uint32_t footerAddress = 0x00U;

    if (imageId < (uint8_t)BL_APPLICATION_IMAGE_COUNT)
    {
        footerAddress = BL_IMAGE0_FOOTER_START + ((uint32_t)imageId * BL_NONSECURE_SLOT_SIZE);
    }

    return footerAddress;
}

uint32_t BL_ApplicationVersionGet(uint8_t imageId)
{
    bl_footer_data_t footerData;
    (void)memset(&footerData, 0, sizeof(bl_footer_data_t));

    (void)BL_ApplicationFooterRead(imageId, &footerData);

    return footerData.applicationVersion;
}

uint8_t BL_ApplicationDownloadIdGet(uint8_t imageId)
{
    bl_footer_data_t footerData;
    (void)memset(&footerData, 0, sizeof(bl_footer_data_t));

    (void)BL_ApplicationFooterRead(imageId, &footerData);

    // Lower 8 bits of applicationId = target slot
    return (uint8_t)(footerData.applicationId & 0xFFU);
}

bool BL_ApplicationIsVersionValid(uint32_t imageVersion)
{
    return ((imageVersion != 0xFFFFFFFFU) && (imageVersion != 0x00000000U));
}

bl_mem_result_t BL_ApplicationFooterRead(uint8_t imageId, bl_footer_data_t *footerData)
{
    uint32_t footerAddressStart = BL_ApplicationFooterStartAddressGet(imageId);
    bl_mem_result_t readResult = BL_MEM_FAIL;

    bl_footer_data_t workFooterData;
    (void)memset(&workFooterData, 0, sizeof(bl_footer_data_t));

    bool fcwReadResult = FCW_Read(&workFooterData, sizeof(bl_footer_data_t), footerAddressStart);

    if(fcwReadResult == true)
    {
        readResult = BL_MEM_PASS;
    }
    else
    {
        readResult = BL_MEM_FAIL;
    }

    if (readResult == BL_MEM_PASS)
    {
        footerData->applicationId = workFooterData.applicationId;
        footerData->applicationVersion = workFooterData.applicationVersion;
        footerData->secureStartAddress = workFooterData.secureStartAddress;
        footerData->secureEndAddress = workFooterData.secureEndAddress;
        footerData->nscStartAddress = workFooterData.nscStartAddress;
        footerData->nscEndAddress = workFooterData.nscEndAddress;
        footerData->nonsecureStartAddress = workFooterData.nonsecureStartAddress;
        footerData->nonsecureEndAddress = workFooterData.nonsecureEndAddress;
        footerData->verificationData = workFooterData.verificationData;
        (void)memcpy(footerData->signature, workFooterData.signature, SIGNATURE_LENGTH);
    }

    return readResult;
}


bool BL_ApplicationRollbackCheck(uint8_t imageId)
{
    bool isTargetVersionNewer = false;

    // Get target slot from the staged image's footer
    uint8_t targetImageId = BL_ApplicationDownloadIdGet(imageId);

    if (targetImageId != imageId)
    {
        uint32_t newVersion = BL_ApplicationVersionGet(imageId);         // Backup slot
        uint32_t oldVersion = BL_ApplicationVersionGet(targetImageId);   // Execution slot
                
        bool oldVersionIsValid = BL_ApplicationIsVersionValid(oldVersion);
        bool newVersionIsValid = BL_ApplicationIsVersionValid(newVersion);

        if ((true == oldVersionIsValid) && (true == newVersionIsValid))
        {
            // Both valid: new must be strictly greater
            isTargetVersionNewer = (newVersion > oldVersion);
        }
        else if ((false == oldVersionIsValid) && (true == newVersionIsValid))
        {
            // Old invalid, new valid: allow (recovery scenario)
            isTargetVersionNewer = true;
        }
        else
        {
            // New invalid: reject
            isTargetVersionNewer = false;
        }
    }

    return isTargetVersionNewer;
}