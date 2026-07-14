/*******************************************************************************
  MPLAB Harmony Application Header File

  Company:
    Microchip Technology Inc.

  File Name:
    crypto_hash.h

  Summary:
    This header file provides prototypes and definitions for the application.

  Description:
    This header file provides function prototypes and data type definitions for
    the application.  Some of these are required by the system (such as the
    "APP_Initialize" and "APP_Tasks" prototypes) and some of them are only used
    internally by the application (such as the "APP_STATES" definition).  Both
    are defined here for convenience.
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

#ifndef SHA256_H
#define SHA256_H

#include <stdint.h>
#include <stdbool.h>
#include "config/default/crypto/common_crypto/crypto_hash.h"
#include "config/default/bootloader/library/core/bl_image_manager.h"

typedef struct
{
    uint8_t *p_data;
    uint32_t dataLen;
    uint8_t *p_digest;
    uint32_t digestLen;
    uint32_t handlerType;    // crypto_HandlerType_E
    uint32_t algo;           // crypto_Hash_Algo_E
    uint32_t sessionID;
} secure_Crypto_Hash_Sha_Digest_args_t;

crypto_Hash_Status_E Get_Crypto_Hash_Sha_Digest(const secure_Crypto_Hash_Sha_Digest_args_t *args);
crypto_Hash_Status_E SHA256 (uint32_t startAddress, uint32_t endAddress, uint8_t * shaResult);
crypto_Hash_Status_E SHA256_Multi_Step(bl_footer_data_t * footer, uint8_t * shaResult);

#endif