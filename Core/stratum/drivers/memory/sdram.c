/**
 * @file sdram_test.c
 *
 * @date Mar 6, 2026
 * @author mdev 
 */


#include "sdram.h"
#include "main.h"


#define SDRAM_BASE								0xC0000000

#define SDRAM_REFRESH_COUNT						((uint32_t)0x0603)
#define SDRAM_TIMEOUT							((uint32_t)0xFFFF)


/**
* @brief  FMC SDRAM Mode definition register defines
*/
#define SDRAM_MODEREG_BURST_LENGTH_1             ((uint32_t)0x0000)
#define SDRAM_MODEREG_BURST_LENGTH_2             ((uint32_t)0x0001)
#define SDRAM_MODEREG_BURST_LENGTH_4             ((uint32_t)0x0002)
#define SDRAM_MODEREG_BURST_LENGTH_8             ((uint32_t)0x0004)
#define SDRAM_MODEREG_BURST_TYPE_SEQUENTIAL      ((uint32_t)0x0000)
#define SDRAM_MODEREG_BURST_TYPE_INTERLEAVED     ((uint32_t)0x0008)
#define SDRAM_MODEREG_CAS_LATENCY_2              ((uint32_t)0x0020)
#define SDRAM_MODEREG_CAS_LATENCY_3              ((uint32_t)0x0030)
#define SDRAM_MODEREG_OPERATING_MODE_STANDARD    ((uint32_t)0x0000)
#define SDRAM_MODEREG_WRITEBURST_MODE_PROGRAMMED ((uint32_t)0x0000)
#define SDRAM_MODEREG_WRITEBURST_MODE_SINGLE     ((uint32_t)0x0200)

#define SDRAM_HANDLE hsdram1
extern SDRAM_HandleTypeDef 	SDRAM_HANDLE;


void sdram_init(void) {
	FMC_SDRAM_CommandTypeDef Command;
	volatile uint32_t mode = 0;

	// Configure a clock configuration enable command
	Command.CommandMode            = FMC_SDRAM_CMD_CLK_ENABLE;
	Command.CommandTarget          = FMC_SDRAM_CMD_TARGET_BANK1;
	Command.AutoRefreshNumber      = 1;
	Command.ModeRegisterDefinition = 0;

	// Send the command
	HAL_SDRAM_SendCommand(&SDRAM_HANDLE, &Command, SDRAM_TIMEOUT);

	// Insert 100 us minimum delay
	// Inserted delay is equal to 1 ms due to systick time base unit (ms)
	HAL_Delay(1);

	// Configure a PALL (precharge all) command
	Command.CommandMode            = FMC_SDRAM_CMD_PALL;
	Command.CommandTarget          = FMC_SDRAM_CMD_TARGET_BANK1;
	Command.AutoRefreshNumber      = 1;
	Command.ModeRegisterDefinition = 0;

	// Send the command
	HAL_SDRAM_SendCommand(&SDRAM_HANDLE, &Command, SDRAM_TIMEOUT);

	// Configure an Auto Refresh command
	Command.CommandMode            = FMC_SDRAM_CMD_AUTOREFRESH_MODE;
	Command.CommandTarget          = FMC_SDRAM_CMD_TARGET_BANK1;
	Command.AutoRefreshNumber      = 8;
	Command.ModeRegisterDefinition = 0;

	// Send the command
	HAL_SDRAM_SendCommand(&SDRAM_HANDLE, &Command, SDRAM_TIMEOUT);

	// Program the external memory mode register
	mode = (uint32_t)SDRAM_MODEREG_BURST_LENGTH_1          |\
					 SDRAM_MODEREG_BURST_TYPE_SEQUENTIAL   |\
					 SDRAM_MODEREG_CAS_LATENCY_3           |\
					 SDRAM_MODEREG_OPERATING_MODE_STANDARD |\
					 SDRAM_MODEREG_WRITEBURST_MODE_SINGLE;

	Command.CommandMode            = FMC_SDRAM_CMD_LOAD_MODE;
	Command.CommandTarget          = FMC_SDRAM_CMD_TARGET_BANK1;
	Command.AutoRefreshNumber      = 1;
	Command.ModeRegisterDefinition = mode;

	// Send the command
	HAL_SDRAM_SendCommand(&SDRAM_HANDLE, &Command, SDRAM_TIMEOUT);

	// Set the refresh rate counter
	// Set the device refresh rate
	HAL_SDRAM_ProgramRefreshRate(&SDRAM_HANDLE, SDRAM_REFRESH_COUNT);
}
