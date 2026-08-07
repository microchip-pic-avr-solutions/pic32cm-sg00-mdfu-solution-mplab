/**************************************************************************
  Crypto Framework Library Source

  Company:
    Microchip Technology Inc.

  File Name:
    crypto_hash_hsm_lite_04777_wrapper.h

  Summary:
    Crypto Framework Library wrapper file for HSM_LITE/CAM hardware hash algorithms.

  Description:
    This header file contains the wrapper interface to access the Hash
    algorithms in the HSM_LITE/CAM AES hardware driver for Microchip microcontrollers.
**************************************************************************/

//DOM-IGNORE-BEGIN
/* 
*  © 2026  Microchip Technology Inc. and its subsidiaries.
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

#ifndef CRYPTO_HASH_HSM_LITE_04777_WRAPPER_H
#define CRYPTO_HASH_HSM_LITE_04777_WRAPPER_H

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stdint.h>
#include "crypto/common_crypto/crypto_common.h"
#include "crypto/common_crypto/crypto_hash.h"
#include "crypto/drivers/library/cam_hash.h"

// DOM-IGNORE-BEGIN
#ifdef __cplusplus  // Provide C++ Compatibility

    extern "C" {

#endif
// DOM-IGNORE-END

// *****************************************************************************
// *****************************************************************************
// Section: Data Types
// *****************************************************************************
// *****************************************************************************

/**
 * @ingroup crypto_hash_hsm_lite_04777_wrapper
 * @def MINIMUM_HASH_CONTEXT_DATA_SIZE
 * @brief Minimum size in bytes for the HSM_LITE/CAM library HASH context data block.
 * @details This size is required for multi-step hash operations (init, update, final).
 */

#define MINIMUM_HASH_CONTEXT_DATA_SIZE        (584UL)

/**
 * @ingroup crypto_hash_hsm_lite_04777_wrapper
 * @def MINIMUM_HASH_DIGEST_CONTEXT_DATA_SIZE
 * @brief Minimum size in bytes for the HSM_LITE/CAM library HASH single-step digest context.
 * @details This smaller context is for single-call digest operations.
 */

#define MINIMUM_HASH_DIGEST_CONTEXT_DATA_SIZE (220UL)

/**
 * @ingroup crypto_hash_hsm_lite_04777_wrapper
 * @struct CRYPTO_HASH_HW_CONTEXT
 * @brief Hardware HASH context structure for multi-step operations.
 * @var CRYPTO_HASH_HW_CONTEXT::algorithm
 * The hash algorithm being used (see @ref crypto_Hash_Algo_E).
 * @var CRYPTO_HASH_HW_CONTEXT::contextData
 * Buffer to store the HSM_LITE/CAM library's internal context data.
 * Must be 4-byte aligned.
 */

typedef struct
{
  crypto_Hash_Algo_E algorithm;

  // This is used to store the HSM_LITE/CAM library context data.
  uint8_t contextData[MINIMUM_HASH_CONTEXT_DATA_SIZE] __attribute__((aligned(4)));

} CRYPTO_HASH_HW_CONTEXT;

/**
 * @ingroup crypto_hash_hsm_lite_04777_wrapper
 * @struct CRYPTO_HASH_HW_DIGEST_CONTEXT
 * @brief Hardware HASH context structure for single-step digest operations.
 * @var CRYPTO_HASH_HW_DIGEST_CONTEXT::algorithm
 * The hash algorithm being used (see @ref crypto_Hash_Algo_E).
 * @var CRYPTO_HASH_HW_DIGEST_CONTEXT::contextData
 * Buffer to store the HSM_LITE/CAM library's internal context data for digest operations.
 * Must be 4-byte aligned.
 */

typedef struct
{
  crypto_Hash_Algo_E algorithm;

  // This is used to store the HSM_LITE/CAM library context data.
  uint8_t contextData[MINIMUM_HASH_DIGEST_CONTEXT_DATA_SIZE] __attribute__((aligned(4)));

} CRYPTO_HASH_HW_DIGEST_CONTEXT;

// *****************************************************************************
// *****************************************************************************
// Section: Hash Algorithms Common Interface
// *****************************************************************************
// *****************************************************************************

/**
 * @ingroup crypto_hash_hsm_lite_04777_wrapper
 * @brief Gets the internal HASH algorithm mode corresponding to the selected SHA algorithm.
 * @param [in] shaAlgorithm The SHA algorithm to use (see @ref crypto_Hash_Algo_E).
 * @param [out] mode Pointer to a variable to receive the internal mode (see @ref HASHCON_MODE).
 * @return @ref crypto_Hash_Status_E indicating operation result.
 * @retval CRYPTO_HASH_SUCCESS Success.
 * @retval CRYPTO_HASH_ERROR_ALGO Invalid algorithm.
 * @retval CRYPTO_HASH_ERROR_FAIL General failure.
 */
crypto_Hash_Status_E Crypto_Hash_Hw_Sha_GetAlgorithm(crypto_Hash_Algo_E shaAlgorithm, HASHCON_MODE *mode);

/**
 * @ingroup crypto_hash_hsm_lite_04777_wrapper
 * @brief Gets the output digest length (in bytes) for the given SHA algorithm.
 * @param [in] shaAlgorithm The SHA algorithm to use (see @ref crypto_Hash_Algo_E).
 * @param [out] digestLength Pointer to a variable to receive the digest length in bytes.
 * @return @ref crypto_Hash_Status_E indicating operation result.
 * @retval CRYPTO_HASH_SUCCESS Success.
 * @retval CRYPTO_HASH_ERROR_ALGO Invalid algorithm.
 * @retval CRYPTO_HASH_ERROR_FAIL General failure.
 */
crypto_Hash_Status_E Crypto_Hash_Hw_Sha_GetDigestLength(crypto_Hash_Algo_E shaAlgorithm, uint32_t *digestLength);

/**
 * @ingroup crypto_hash_hsm_lite_04777_wrapper
 * @brief Computes a SHA digest in a single operation using hardware.
 * @param [in] data Pointer to the input data to be hashed.
 * @param [in] dataLen Length of the input data in bytes.
 * @param [out] digest Pointer to the buffer where the computed digest will be stored.
 * @param [in] shaAlgorithm_en The SHA algorithm to use (see @ref crypto_Hash_Algo_E).
 * @return @ref crypto_Hash_Status_E indicating operation result.
 * @retval CRYPTO_HASH_SUCCESS Success.
 * @retval CRYPTO_HASH_ERROR_ALGO Invalid algorithm.
 * @retval CRYPTO_HASH_ERROR_FAIL General failure.
 */

crypto_Hash_Status_E Crypto_Hash_Hw_Sha_Digest(uint8_t *data, uint32_t dataLen,
    uint8_t *digest, crypto_Hash_Algo_E shaAlgorithm_en);

/**
 * @ingroup crypto_hash_hsm_lite_04777_wrapper
 * @brief Initializes a multi-step SHA hash operation using hardware.
 * @param [in,out] shaInitCtx Pointer to the hardware HASH context (@ref CRYPTO_HASH_HW_CONTEXT).
 * This context will be initialized.
 * @param [in] shaAlgorithm_en The SHA algorithm to use (see @ref crypto_Hash_Algo_E).
 * @return @ref crypto_Hash_Status_E indicating operation result.
 * @retval CRYPTO_HASH_SUCCESS Success.
 * @retval CRYPTO_HASH_ERROR_ALGO Invalid algorithm.
 * @retval CRYPTO_HASH_ERROR_FAIL General failure.
 */

crypto_Hash_Status_E Crypto_Hash_Hw_Sha_Init(void *shaInitCtx,
    crypto_Hash_Algo_E shaAlgorithm_en);

/**
 * @ingroup crypto_hash_hsm_lite_04777_wrapper
 * @brief Updates a multi-step SHA hash operation with more data using hardware.
 * @param [in,out] shaUpdateCtx Pointer to the hardware HASH context (@ref CRYPTO_HASH_HW_CONTEXT).
 * @param [in] data Pointer to the additional input data.
 * @param [in] dataLen Length of the additional input data in bytes.
 * @return @ref crypto_Hash_Status_E indicating operation result.
 * @retval CRYPTO_HASH_SUCCESS Success.
 * @retval CRYPTO_HASH_ERROR_FAIL General failure (e.g., context not active).
 */

crypto_Hash_Status_E Crypto_Hash_Hw_Sha_Update(void *shaUpdateCtx,
    uint8_t *data, uint32_t dataLen);

/**
 * @ingroup crypto_hash_hsm_lite_04777_wrapper
 * @brief Finalizes a multi-step SHA hash operation and retrieves the digest using hardware.
 * @param [in,out] shaFinalCtx Pointer to the hardware HASH context (@ref CRYPTO_HASH_HW_CONTEXT).
 * @param [out] digest Pointer to the buffer where the computed digest will be stored.
 * @return @ref crypto_Hash_Status_E indicating operation result.
 * @retval CRYPTO_HASH_SUCCESS Success.
 * @retval CRYPTO_HASH_ERROR_FAIL General failure (e.g., context not active or digest length error).
 */
 
crypto_Hash_Status_E Crypto_Hash_Hw_Sha_Final(void *shaFinalCtx,
    uint8_t *digest);

// DOM-IGNORE-BEGIN
#ifdef __cplusplus  // Provide C++ Compatibility

    }

#endif
// DOM-IGNORE-END

#endif /* CRYPTO_HASH_HSM_LITE_04777_WRAPPER_H */
