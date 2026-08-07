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
*  � 2026 Microchip Technology Inc. and its subsidiaries.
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
#include "ecdsa.h"
#include "config/default/crypto/common_crypto/crypto_digsign.h"

#define P256_SIG_LEN        (64U)
#define PREVIEW_LEN         (16U)
#define SESSION_ID          (1U)
#define SHA256_HASH_LEN     (32U)

crypto_DigiSign_Status_E ecdsa_verify_stored(uint8_t * sha256Result, uint8_t * signature, uint8_t key_slot){
    
    /* Insert public key byte array here */
    static const uint8_t publicKey[] = {
    (uint8_t)0x04,  // Uncompressed point prefix

    };
    
    crypto_DigiSign_Status_E signStatus;
    crypto_DigiSign_Status_E verifyStatus;
    int8_t verifyStat = 0;
    
    secure_Crypto_DigiSign_EcdsaVerify_args_t verifyArgs =
        {
            .handlerType     = CRYPTO_HANDLER_HW_INTERNAL,
            .p_inputHash     = (uint8_t *)sha256Result,      /* MISRA Rule 11.8 [PENDING APPROVAL] */
            .hashLen         = (uint32_t)SHA256_HASH_LEN,
            .p_inputSig      = signature,
            .sigLen          = (uint32_t)P256_SIG_LEN,
            .p_pubKey        = (uint8_t *)publicKey, /* MISRA Rule 11.8 [PENDING APPROVAL] */
            .pubKeyLen       = (uint32_t)sizeof(publicKey),
            .p_sigVerifyStat = &verifyStat,
            .eccCurveType    = CRYPTO_ECC_CURVE_P256,
            .sessionID       = SESSION_ID,
        };
    
        
        verifyStatus = Crypto_DigiSign_Ecdsa_Verify(verifyArgs.handlerType,
                                              verifyArgs.p_inputHash,
                                              verifyArgs.hashLen,
                                              verifyArgs.p_inputSig,
                                              verifyArgs.sigLen,
                                              verifyArgs.p_pubKey,
                                              verifyArgs.pubKeyLen,
                                              verifyArgs.p_sigVerifyStat,
                                              verifyArgs.eccCurveType,
                                              verifyArgs.sessionID);

        return verifyStatus;
}