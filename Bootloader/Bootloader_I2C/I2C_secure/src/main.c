/*******************************************************************************
  Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This file contains the "main" function for a project.

  Description:
    This file contains the "main" function for a project.  The
    "main" function calls the "SYS_Initialize" function to initialize the state
    machines of all modules in the system
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "definitions.h"                // SYS function prototypes
#include "config/default/bootloader/library/core/ftp/bl_ftp.h"
#include "config/default/bootloader/library/core/bl_core.h"
#include "config/default/bootloader/library/core/bl_app_verify.h"

/* typedef for non-secure callback functions */
typedef void (*funcptr_void) (void) __attribute__((cmse_nonsecure_call));

// *****************************************************************************
// *****************************************************************************
// Section: Main Entry Point
// *****************************************************************************
// *****************************************************************************

void SYS_DeInitialize( void *data )
{
    // De-Initialize Assigned UART, I2C and Boot Pins.
   PORT_REGS->GROUP[0].PORT_OUT = 0x0U;
   PORT_REGS->GROUP[0].PORT_PINCFG[0] = 0x0U;
   PORT_REGS->GROUP[0].PORT_PMUX[0] = 0x0U;
   
   PORT_REGS->GROUP[2].PORT_PINCFG[0] = 0x0U;
   PORT_REGS->GROUP[2].PORT_PINCFG[1] = 0x0U;
   PORT_REGS->GROUP[2].PORT_PMUX[0] = 0x0U;   
   
   PORT_REGS->GROUP[3].PORT_PINCFG[0] = 0x0U;
   PORT_REGS->GROUP[3].PORT_PINCFG[1] = 0x0U;
   PORT_REGS->GROUP[3].PORT_PMUX[0] = 0x0U;
}

int main ( void )
{
    uint32_t msp_ns = *((uint32_t *)(TZ_START_NS));
    volatile funcptr_void NonSecure_ResetHandler;

    /* Initialize all modules */
    SYS_Initialize ( NULL );
    SYSTICK_TimerStart();
    
//    if (BL_CheckForcedEntry() == false && BL_ImageVerify() == BL_PASS)
    if (BL_ImageVerify() == BL_PASS)
    {
        BL_INDICATOR_Set();
        BL_ApplicationStart();
    }
    
    FTP_Initialize();
    BL_INDICATOR_Clear();
    while (true)
    {
        FTP_Task();
    }
    
    /* Execution should not come here during normal operation */
    return ( EXIT_FAILURE );
}


/*******************************************************************************
 End of File
*/

