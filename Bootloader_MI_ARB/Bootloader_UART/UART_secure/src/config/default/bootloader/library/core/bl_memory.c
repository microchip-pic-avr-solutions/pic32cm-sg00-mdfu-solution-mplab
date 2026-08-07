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
 * @file    bl_memory.c
 * @ingroup bl_memory
 * @brief   This file contains implementation for the helper functions used with the NVM peripheral driver
 *
 */

#include "bl_memory.h"
#include "bl_core.h"

/** @brief Static buffer to assist in writing blocks of any length up to 1 page */
/* cppcheck-suppress misra-c2012-8.9 */
static uint32_t writeBuffer[FCW_FLASH_PAGESIZE];

bl_mem_result_t BL_FlashCopy(uint32_t srcAddress, uint32_t destAddress, size_t length, bl_mem_regions_t region)
{
    bl_mem_result_t copy_result = BL_MEM_PASS;

    // Read source data into buffer FIRST
    //Special handling for NSC
    if (region == BL_NSC)
    {
        (void)FCW_Read(&writeBuffer, length, srcAddress);
        while (FCW_IsBusy()) { }

        (void)FCW_Read(&writeBuffer, BL_NSC_SLOT_SIZE, srcAddress);
        while (FCW_IsBusy()) { }
    }
    //Read normally for all other regions
    else
    {
        // Read source data into buffer FIRST (critical for NSC where src/dest share a page)
        (void)FCW_Read(&writeBuffer, length, srcAddress);
        while (FCW_IsBusy()) { }
    }

    //Execute Page_Write
    uint32_t pwp_region;
    (void) FCW_PFM_PageWriteProtectDisable(destAddress, &pwp_region);
    while (FCW_IsBusy()) { }


    bool writeStatus = PageWrite(&writeBuffer[0], destAddress, false);

    // Restore write protection
    (void)FCW_PFM_PageWriteProtectRestore(&pwp_region);
    while (FCW_IsBusy()) { }

    //Confirm  Write was successful
    if(writeStatus)
    {
        copy_result = BL_MEM_PASS;
    }
    else
    {
        copy_result = BL_MEM_FAIL;
    }

    return copy_result;
}