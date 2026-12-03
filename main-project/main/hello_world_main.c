/*
 * SPDX-FileCopyrightText: 2010-2026 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "esp_app_desc.h"
#include "esp_secure_boot.h"

#include "esp_chip_info.h"
#include "esp_system.h"
#include "esp_secure_boot.h"
#include "esp_flash_encrypt.h"


void app_main(void)
{
    // Pointer to get the app descritption (read-only), firmware metadata (firmware version) 
    const esp_app_desc_t * app_desc = esp_app_get_description();

    // ESP32 Chip information 
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);

    // SHA-256, 64-character hash to identify the ELF used to create the application.

    printf("\n------------------------------------------\n");
    printf("ESP32 FIRMWARE SECURITY ROLLBACK EXPERIMENTATION \n");
    printf("Firmware version: %s\n", app_desc -> version);

    printf("Chip model enum: %d\n", chip_info.model);
    printf("Chip revision: %d\n", chip_info.revision);

    printf("ELF SHA-256: ");

    for (size_t i = 0; i < sizeof(app_desc->app_elf_sha256); i++) {
        printf("%02x", app_desc->app_elf_sha256[i]);
    }

    printf("\n");

    printf("Secure Boot Enabled: %s\n", esp_secure_boot_enabled() ? "yes" : "no");
    printf("Flash Encryption currently: %s\n", esp_flash_encryption_enabled() ? "enabled" : "disabled");
      
    printf("------------------------------------------\n");


    while(1){

        printf("Firmware is running normally.\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
        
    }

}
