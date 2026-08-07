/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    crypto_hash.c

  Summary:
    This file contains the source code for the MPLAB Harmony application.

  Description:
    This file contains the source code for the MPLAB Harmony application.  It
    implements the logic of the application's state machine and it may call
    API routines of other MPLAB Harmony modules in the system, such as drivers,
    system services, and middleware.  However, it does not call any of the
    system interfaces (such as the "Initialize" and "Tasks" functions) of any of
    the modules in the system or make any assumptions about when those functions
    are called.  That is the responsibility of the configuration-specific system
    files.
*******************************************************************************/

/*******************************************************************************
*  © 2026 Microchip Technology Inc. and its subsidiaries.
*
* Subject to your compliance with these terms, you may use Microchip software
* and any derivatives exclusively with Microchip products. It is your
* responsibility to comply with third party license terms applicable to your
* use of third party software (including open source software) that may
* accompany Microchip software.
*
* THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER
* EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
* WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
* PARTICULAR PURPOSE.
*
* IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
* INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
* WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
* BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE
* FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN
* ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY,
* THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
*******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include "sha256.h"
#include "config/default/crypto/common_crypto/crypto_hash.h"
#include "config/default/bootloader/library/core/bl_config.h"

static const char TEST_MESSAGE[] = "Hardware Security Module Lite HASH cryptographic operations";
static const uint32_t TEST_MESSAGE_LEN = (uint32_t)(sizeof(TEST_MESSAGE) - 1U); //Exclude NULL terminator

#define SHA256_DIGEST_SIZE 32U


crypto_Hash_Status_E Get_Crypto_Hash_Sha_Digest(const secure_Crypto_Hash_Sha_Digest_args_t *args)
{
    crypto_Hash_Status_E status = CRYPTO_HASH_ERROR_ARG;

    status = Crypto_Hash_Sha_Digest(
        args->handlerType,
        args->p_data,
        args->dataLen,
        args->p_digest,
        args->algo,
        args->sessionID
    );

    return status;
}


crypto_Hash_Status_E SHA256(uint32_t startAddress, uint32_t endAddress, uint8_t * shaResult){

    if (startAddress >= endAddress)
    {
        return CRYPTO_HASH_ERROR_ARG;
    }

    uint8_t  *data    =  startAddress;
    uint32_t  dataLen = endAddress - startAddress + 1;

    crypto_Hash_Status_E status = Crypto_Hash_Sha_Digest(
        CRYPTO_HANDLER_HW_INTERNAL,
        data,
        dataLen,
        shaResult,
        CRYPTO_HASH_SHA2_256,
        1
    );

    return status;
}

crypto_Hash_Status_E SHA256_Multi_Step(bl_footer_data_t * footer, uint8_t * shaResult){

    crypto_Hash_Status_E status;

    st_Crypto_Hash_Sha_Ctx ctx;

    status = Crypto_Hash_Sha_Init(&ctx, CRYPTO_HASH_SHA2_256, CRYPTO_HANDLER_HW_INTERNAL, 1);

    if (status == CRYPTO_HASH_SUCCESS)
    {
        // Hash Secure region
        uint32_t secureSize = footer->secureEndAddress - footer->secureStartAddress + 1;
        status = Crypto_Hash_Sha_Update(&ctx, (uint8_t*)footer->secureStartAddress, secureSize);
    }

    if (status == CRYPTO_HASH_SUCCESS)
    {
        // Hash NSC region
        uint32_t nscSize = footer->nscEndAddress - footer->nscStartAddress + 1;
        status = Crypto_Hash_Sha_Update(&ctx, (uint8_t*)footer->nscStartAddress, nscSize);
    }

    if (status == CRYPTO_HASH_SUCCESS)
    {
        // Hash Non-Secure region
        uint32_t nonSecureSize = footer->nonsecureEndAddress - footer->nonsecureStartAddress + 1;
        status = Crypto_Hash_Sha_Update(&ctx, (uint8_t*)footer->nonsecureStartAddress, nonSecureSize);
    }

    if (status == CRYPTO_HASH_SUCCESS)
    {
        status = Crypto_Hash_Sha_Final(&ctx, shaResult);
    }

    return status;
}