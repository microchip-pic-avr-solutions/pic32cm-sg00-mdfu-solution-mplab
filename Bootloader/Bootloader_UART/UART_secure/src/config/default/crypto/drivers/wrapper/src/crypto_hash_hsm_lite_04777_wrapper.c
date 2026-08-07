/**************************************************************************
  Crypto Framework Library Source

  Company:
    Microchip Technology Inc.

  File Name:
    crypto_hash_hsm_lite_04777_wrapper.c

  Summary:
    Crypto Framework Library wrapper file for hardware SHA.

  Description:
    This source file contains the wrapper interface to access the SHA
    hardware driver for Microchip microcontrollers.
**************************************************************************/

//DOM-IGNORE-BEGIN
/* 
*  � 2026 Microchip Technology Inc. and its subsidiaries.
*
*  Subject to your compliance with these terms, you may use this Microchip software and any
*  derivatives exclusively with Microchip products. You are responsible for complying with
*  third party license terms applicable to your use of third party software (including open
*  source software) that may accompany this Microchip software.
* 
*  SOFTWARE IS “AS IS.” NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO
*  THIS SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY,
*  OR FITNESS FOR A PARTICULAR PURPOSE.
*  
*  IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, INCIDENTAL
*  OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND WHATSOEVER RELATED TO THE
*  SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE
*  DAMAGES ARE FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP’S TOTAL
*  LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT EXCEED AMOUNT OF FEES, IF ANY,
*  YOU PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
*
*  MICROCHIP OFFERS NO SUPPORT FOR THE SOFTWARE. YOU MAY CONTACT MICROCHIP AT
*  https://www.microchip.com/en-us/support-and-training/design-help/client-support-services
*  TO INQUIRE ABOUT SUPPORT SERVICES AND APPLICABLE FEES, IF AVAILABLE.
*/
//DOM-IGNORE-END

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stdint.h>
#include <string.h>
#include "crypto/drivers/wrapper/crypto_hash_hsm_lite_04777_wrapper.h"
#include "crypto/drivers/wrapper/crypto_hsm_lite_04777_wrapper.h"

// *****************************************************************************
// *****************************************************************************
// Section: File scope functions
// *****************************************************************************
// *****************************************************************************

/**
 * @brief Initialize the CAM library's AES interrupt handlers.
 */
static void lDRV_CRYPTO_HASH_InterruptSetup(void)
{
    (void)Crypto_Int_Hw_Register_Handler(CRYPTO_HSM_INT, DRV_CRYPTO_HASH_IsrHelper);
    (void)Crypto_Int_Hw_Enable(CRYPTO_HSM_INT);
}


// *****************************************************************************
// *****************************************************************************
// Section: Hash Algorithms Common Interface Implementation
// *****************************************************************************
// *****************************************************************************

crypto_Hash_Status_E Crypto_Hash_Hw_Sha_GetAlgorithm(crypto_Hash_Algo_E shaAlgorithm, HASHCON_MODE *mode)
{
    crypto_Hash_Status_E status = CRYPTO_HASH_ERROR_FAIL;

    switch(shaAlgorithm)
    {
        case CRYPTO_HASH_SHA1:
            *mode = MODE_SHA1;
            status = CRYPTO_HASH_SUCCESS;
            break;
        case CRYPTO_HASH_SHA2_224:
            *mode = MODE_SHA224;
            status = CRYPTO_HASH_SUCCESS;
            break;
        case CRYPTO_HASH_SHA2_256:
            *mode = MODE_SHA256;
            status = CRYPTO_HASH_SUCCESS;
            break;
        case CRYPTO_HASH_SHA2_384:
            *mode = MODE_SHA384;
            status = CRYPTO_HASH_SUCCESS;
            break;
        case CRYPTO_HASH_SHA2_512:
            *mode = MODE_SHA512;
            status = CRYPTO_HASH_SUCCESS;
            break;
        default:
            status = CRYPTO_HASH_ERROR_ALGO;
            break;
    }

    return status;
}

crypto_Hash_Status_E Crypto_Hash_Hw_Sha_GetDigestLength(crypto_Hash_Algo_E shaAlgorithm, uint32_t *digestLength)
{
    crypto_Hash_Status_E status = CRYPTO_HASH_SUCCESS;

    switch(shaAlgorithm)
    {
        case CRYPTO_HASH_SHA1:
            *digestLength = 20;
            break;
        case CRYPTO_HASH_SHA2_224:
            *digestLength = 28;
            break;
        case CRYPTO_HASH_SHA2_256:
            *digestLength = 32;
            break;
        case CRYPTO_HASH_SHA2_384:
            *digestLength = 48;
            break;
        case CRYPTO_HASH_SHA2_512:
            *digestLength = 64;
            break;
        default:
            *digestLength = 0;
            status = CRYPTO_HASH_ERROR_ALGO;
            break;
    }

    return status;
}

crypto_Hash_Status_E Crypto_Hash_Hw_Sha_Init(void *shaInitCtx,
        crypto_Hash_Algo_E shaAlgorithm)
{
    /* MISRA C:2012 Rule 11.5 deviation:
    * Reason: Conversion from void* to the HASH context defined by the
    *         CAM Hardware Driver pre-compiled library is required since
    *         the library does not have access to the upper context structures
    *         defined by the Crypto APIs.
    */
    /* cppcheck-suppress misra-c2012-11.5 */
    CRYPTO_HASH_HW_CONTEXT *shaCtx = (CRYPTO_HASH_HW_CONTEXT*) shaInitCtx;
    HASHCON_MODE mode;
    crypto_Hash_Status_E status = CRYPTO_HASH_ERROR_FAIL;
    HASH_ERROR hashStatus = HASH_INITIALIZE_ERROR;

    status = Crypto_Hash_Hw_Sha_GetAlgorithm(shaAlgorithm, &mode);

    if (status == CRYPTO_HASH_SUCCESS)
    {
        shaCtx->algorithm = shaAlgorithm;
        (void)memset(shaCtx->contextData, 0, sizeof(shaCtx->contextData));
        hashStatus = DRV_CRYPTO_HASH_Initialize(shaCtx->contextData, mode);
    }

    if (hashStatus == HASH_NO_ERROR)
    {
        lDRV_CRYPTO_HASH_InterruptSetup();
    }
    else
    {
        status = CRYPTO_HASH_ERROR_FAIL;
    }

    return status;
}

crypto_Hash_Status_E Crypto_Hash_Hw_Sha_Update(void *shaUpdateCtx,
    uint8_t *data, uint32_t dataLen)
{
   /* MISRA C:2012 Rule 11.5 deviation:
    * Reason: Conversion from void* to the HASH context defined by the
    *         CAM Hardware Driver pre-compiled library is required since
    *         the library does not have access to the upper context structures
    *         defined by the Crypto APIs.
    */
    /* cppcheck-suppress misra-c2012-11.5 */
    CRYPTO_HASH_HW_CONTEXT *shaCtx = (CRYPTO_HASH_HW_CONTEXT*) shaUpdateCtx;
    crypto_Hash_Status_E status = CRYPTO_HASH_ERROR_FAIL;
    HASH_ERROR hashStatus;
    HASH_ERROR hashActive;

    hashStatus = DRV_CRYPTO_HASH_IsActive(shaCtx->contextData, &hashActive);
    if ((hashStatus == HASH_NO_ERROR) && (hashActive == HASH_OPERATION_IS_ACTIVE))
    {
        hashStatus = DRV_CRYPTO_HASH_Update(shaCtx->contextData, data, dataLen);

        if (hashStatus == HASH_NO_ERROR)
        {
            status = CRYPTO_HASH_SUCCESS;
        }
    }

    return status;
}

crypto_Hash_Status_E Crypto_Hash_Hw_Sha_Final(void *shaFinalCtx,
    uint8_t *digest)
{
    /* MISRA C:2012 Rule 11.5 deviation:
    * Reason: Conversion from void* to the HASH context defined by the
    *         CAM Hardware Driver pre-compiled library is required since
    *         the library does not have access to the upper context structures
    *         defined by the Crypto APIs.
    */
    /* cppcheck-suppress misra-c2012-11.5 */
    CRYPTO_HASH_HW_CONTEXT *shaCtx = (CRYPTO_HASH_HW_CONTEXT*) shaFinalCtx;
    crypto_Hash_Status_E status = CRYPTO_HASH_ERROR_FAIL;
    HASH_ERROR hashStatus;
    HASH_ERROR hashActive;
    uint32_t digestLength = 0;

    hashStatus = DRV_CRYPTO_HASH_IsActive(shaCtx->contextData, &hashActive);
    if ((hashStatus == HASH_NO_ERROR) && (hashActive == HASH_OPERATION_IS_ACTIVE))
    {
        status = Crypto_Hash_Hw_Sha_GetDigestLength(shaCtx->algorithm, &digestLength);
    }

    if (status == CRYPTO_HASH_SUCCESS)
    {
        hashStatus = DRV_CRYPTO_HASH_Final(shaCtx->contextData, digest, digestLength);
        if (hashStatus != HASH_NO_ERROR)
        {
            status = CRYPTO_HASH_ERROR_FAIL;
        }
    }

    return status;
}

crypto_Hash_Status_E Crypto_Hash_Hw_Sha_Digest(uint8_t *data, uint32_t dataLen,
    uint8_t *digest, crypto_Hash_Algo_E shaAlgorithm_en)
{
    HASHCON_MODE mode;
    crypto_Hash_Status_E status = CRYPTO_HASH_ERROR_FAIL;
    CRYPTO_HASH_HW_DIGEST_CONTEXT shaDigestCtx;

    status = Crypto_Hash_Hw_Sha_GetAlgorithm(shaAlgorithm_en, &mode);

    if (status == CRYPTO_HASH_SUCCESS)
    {
        HASH_ERROR hashStatus = HASH_INITIALIZE_ERROR;
        uint32_t digestLength = 0;

        lDRV_CRYPTO_HASH_InterruptSetup();

        shaDigestCtx.algorithm = shaAlgorithm_en;
        (void)memset(shaDigestCtx.contextData, 0, sizeof(shaDigestCtx.contextData));

        if (CRYPTO_HASH_SUCCESS == Crypto_Hash_Hw_Sha_GetDigestLength(shaDigestCtx.algorithm, &digestLength))
        {
            hashStatus = DRV_CRYPTO_HASH_Digest(shaDigestCtx.contextData, mode, data, dataLen, digest, digestLength);
        }

        if (hashStatus != HASH_NO_ERROR)
        {
            status = CRYPTO_HASH_ERROR_FAIL;
        }
    }

    return status;
}
