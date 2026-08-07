/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    app.c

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

// DOM-IGNORE-BEGIN
/*******************************************************************************
* Copyright (C) 2022 Microchip Technology Inc. and its subsidiaries.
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
// DOM-IGNORE-END

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include "app.h"
#include "config/default/definitions.h"
#include "trustZone/nonsecure_entry.h"
#include "../../UART_secure/src/config/default/peripheral/port/plib_port.h"
#include "config/default/peripheral/port/plib_port.h"

// *****************************************************************************
// *****************************************************************************
// Section: Global Data Definitions
// *****************************************************************************
// *****************************************************************************
#define SWITCH_PRESSED   0
#define SWITCH_RELEASED  1

/* Application Footer Data

  Description:
    Holds application footer data

  Remarks:
    This structure reserves the lower 100 bytes of the application image
    and is populated by the post-Build signing script
*/
#define APP_LED_COUNTER          500 /* systick int : 50ms */

#define EXECUTION_IMAGE_ID 0x00000000U

volatile const APP_FOOTER
applicationFooter __attribute__((address(0xC05FF9C))) = {

    ._reserved              = 0,
    .slotId                 = EXECUTION_IMAGE_ID,
    .applicationVersion     = 0x0000001U,
    .secureStartAddress     = 0xC000000U,
    .secureEndAddress       = 0xC01EFFFU,
    .nscStartAddress        = 0xC03F000U,
    .nscEndAddress          = 0xC03F7FFU,
    .nonSecureStartAddress  = 0xC040000U,
    .nonSecureEndAddress    = 0xC05FF9BU,
    .footerSignature        = {
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0
    },
    .applicationHash        = 0xFFFFFFFFU,
};
// *****************************************************************************
/* Application Data

  Description:
    This structure holds the application's data.

  Remarks:
    This structure should be initialized by the APP_Initialize function.

    Application strings and buffers are be defined outside this structure.
*/

APP_DATA appData;

/* Application Data

  Description:
    This section defines the bootloader trigger pattern and the RAM address it
    it should be stored at

  Remarks:
    The Bootloader Trigger pattern is 16 bytes long and stored at the end of 
    non-secure RAM
*/

#define BTL_TRIGGER_RAM_START (0x20000000U + (0x00020000U - 16U))
#define BTL_TRIGGER_PATTERN (0x5048434DUL)

uint32_t __attribute((address(BTL_TRIGGER_RAM_START))) ramarray[4];
static uint32_t *ramStart = (uint32_t *)ramarray;

// *****************************************************************************
// *****************************************************************************
// Section: Application Callback Functions
// *****************************************************************************
// *****************************************************************************

void APP_Systick_Callback(uintptr_t context)
{
    if (appData.counterLedBlink-- == 0)
    {
        APP_LED_Toggle();
        appData.counterLedBlink = APP_LED_COUNTER;
        
        secure_print(appData.state);
    }
}


// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

/*******************************************************************************
  Function:
    void APP_Initialize ( void )

  Remarks:
    See prototype in app.h.
 */

void APP_Initialize ( void )
{
    appData.state = APP_STATE_INIT;
    appData.counterLedBlink = APP_LED_COUNTER;

    SYSTICK_TimerStart();
    
    secure_print(appData.state);
}

/******************************************************************************
  Function:
    void APP_Tasks ( void )

  Remarks:
    See prototype in app.h.
 */


void APP_Tasks ( void )
{ 
    
    /* Check the application's current state. */
    switch ( appData.state )
    {
        /* Application's initial state. */
        case APP_STATE_INIT:
        {
            
            SYSTICK_TimerCallbackSet(APP_Systick_Callback, (uintptr_t) NULL);
            SYSTICK_TimerStart();
            
            appData.state = APP_STATE_SWITCH_PRESS_WAIT;
            
            
            break;
        }

        case APP_STATE_SWITCH_PRESS_WAIT:
        {
            
            if (BL_ENTRY_Get() == SWITCH_PRESSED)
            {
                appData.state = APP_STATE_TRIGGER_BOOTLOADER;
                
                secure_print(appData.state);
            }
            
            break;
        }

        case APP_STATE_TRIGGER_BOOTLOADER:
        {
            
            ramStart[0] = BTL_TRIGGER_PATTERN;
            ramStart[1] = BTL_TRIGGER_PATTERN;
            ramStart[2] = BTL_TRIGGER_PATTERN;
            ramStart[3] = BTL_TRIGGER_PATTERN;
            secure_system_reset();
        }

        default:
        {
            /* Define application error handling */
            break;
        }
    }
}


/*******************************************************************************
 End of File
 */