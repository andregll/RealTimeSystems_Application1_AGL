/* --------------------------------------------------------------
   Application: 01 - Rev1
   Release Type: Completed
   Class: Real Time Systems - Fa 2025
   AI Use: Commented inline

Context: 
Space Systems: An LED represents a status beacon on a satellite, 
blinking at a precise interval while telemetry data is sent to the console.
You must ensure the beacon blinks reliably while system status messages are logged.


---------------------------------------------------------------*/
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED_PIN GPIO_NUM_2  // Using GPIO2 for the LED
#define SatGood true
#define SatInSpace true



// Status beacon on the satellite blink an LED at 2 Hz (500 ms period: 250 ms ON, 250 ms OFF)
void blink_task(void *pvParameters) {
    bool led_on = false;
    while (SatGood) {
        // TODO: Set LED pin high or low based on led_on flag; right now it's always on... boring; hint in the commented out print statement
        gpio_set_level(LED_PIN, led_on);
        led_on = !led_on;  // toggle state for next time
        //printf("LED %s\n", led_on ? "ON" : "OFF");
        
        vTaskDelay(pdMS_TO_TICKS(250)); // Delay for 250 ms using MS to Ticks Function vs alternative which is MS / ticks per ms
    }
    vTaskDelete(NULL); // We'll never get here; tasks run forever
}


// Status message sent every 10000 ms (10 seconds)
void print_task(void *pvParameters) {
    long packet_id = 0;
    while (1) {
        // Print a simulated telemetry packet confirmation message.
        printf("[T+%lu s] Telemetry Packet #%ld sent. All systems nominal.\n", //AI used for this syntax
               (unsigned long)(xTaskGetTickCount() * portTICK_PERIOD_MS) / 1000, packet_id++);

        // Wait for 10 seconds before sending the next packet.
        //vTaskDelay(pdMS_TO_TICKS(1)); // Delay for 10000 ms
    }
    vTaskDelete(NULL);
}



void app_main() {
    // Initialize LED GPIO     
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    
    // Instantiate/ Create tasks: 
    // . pointer to task function, 
    // . descriptive name, [has a max length; located in the FREERTOS_CONFIG.H]
    // . stack depth, 
    // . parameters [optional] = NULL 
    // . priority [0 = low], v
    // . pointer referencing this created task [optional] = NULL
    // Learn more here https://www.freertos.org/Documentation/02-Kernel/04-API-references/01-Task-creation/01-xTaskCreate
    xTaskCreate(blink_task, "Blink Task", 2048, NULL, 1, NULL);
    xTaskCreate(print_task, "Print Task", 2048, NULL, 1, NULL);
}