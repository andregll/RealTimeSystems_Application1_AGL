# RTS Application 1 Blinking LED and Console Output (Setup and Scheduling)

### Student: Andre Llanos
### UCFID: 4809793

## Context
 Space Systems: An LED represents a status beacon on a satellite, blinking at a precise interval while telemetry data is sent to the console. You must ensure the beacon blinks reliably while system status messages are logged.

There are 2 tasks that will be required of the controller:

* **LED Blink Task:** Represents a  **status beacon**. It must blink at a precise 2 Hz rate.

* **Console Print Task:** Simulates the periodic transmission of **telemetry data** back to a ground station. 

## Skeleton code given


    /* --------------------------------------------------------------
    Application: 01 - Rev1
    Release Type: Baseline Multitask Skeleton Starter Code 
    Class: Real Time Systems - Fa 2025
    AI Use: Commented inline
    ---------------------------------------------------------------*/
    #include <stdio.h>
    #include "freertos/FreeRTOS.h"
    #include "freertos/task.h"
    #include "driver/gpio.h"
    #define LED_PIN GPIO_NUM_2  // Using GPIO2 for the LED




    // Task to blink an LED at 2 Hz (500 ms period: 250 ms ON, 250 ms OFF)
    void blink_task(void *pvParameters) {
        bool led_on = false;
        while (1) {
            // TODO: Set LED pin high or low based on led_on flag; right now it's always on... boring; hint in the commented out print statement
            gpio_set_level(LED_PIN, 1);
            led_on = !led_on;  // toggle state for next time
            // Optional: printf("LED %s\n", led_on ? "ON" : "OFF");
            
            vTaskDelay(pdMS_TO_TICKS(250)); // Delay for 250 ms using MS to Ticks Function vs alternative which is MS / ticks per ms
        }
        vTaskDelete(NULL); // We'll never get here; tasks run forever
    }


    // Task to print a message every 10000 ms (10 seconds)
    void print_task(void *pvParameters) {
        while (1) {
            // TODO: Print a periodic message based on thematic area. Could be a counter or timestamp.
            printf("This boring real-time system is alive!\n");       
            vTaskDelay(pdMS_TO_TICKS(10000)); // Delay for 10000 ms
        }
        vTaskDelete(NULL); // We'll never get here; tasks run forever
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

## Fixed Code

    /* --------------------------------------------------------------
    Application: 01 - Rev1
    Release Type: Baseline Multitask Skeleton Starter Code 
    Class: Real Time Systems - Fa 2025
    AI Use: Commented inline
    ---------------------------------------------------------------*/
    #include <stdio.h>
    #include "freertos/FreeRTOS.h"
    #include "freertos/task.h"
    #include "driver/gpio.h"
    #define LED_PIN GPIO_NUM_2  // Using GPIO2 for the LED




    // Task to blink an LED at 2 Hz (500 ms period: 250 ms ON, 250 ms OFF)
    void blink_task(void *pvParameters) {
        bool led_on = false;
        while (1) {
            // TODO: Set LED pin high or low based on led_on flag; right now it's always on... boring; hint in the commented out print statement
            gpio_set_level(LED_PIN, 1);
            led_on = !led_on;  // toggle state for next time
            // Optional: printf("LED %s\n", led_on ? "ON" : "OFF");
            
            vTaskDelay(pdMS_TO_TICKS(250)); // Delay for 250 ms using MS to Ticks Function vs alternative which is MS / ticks per ms
        }
        vTaskDelete(NULL); // We'll never get here; tasks run forever
    }


    // Task to print a message every 10000 ms (10 seconds)
    void print_task(void *pvParameters) {
        while (1) {
            // TODO: Print a periodic message based on thematic area. Could be a counter or timestamp.
            printf("This boring real-time system is alive!\n");       
            vTaskDelay(pdMS_TO_TICKS(10000)); // Delay for 10000 ms
        }
        vTaskDelete(NULL); // We'll never get here; tasks run forever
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






## Analysis and Real-Time Concept Check (Tested on physical ESP32 on breadboard and Wokwi)

#### **Q1. Vary Priorities:** Does anything happen to the LED if you increase the delay within the print task? What if you increase the number of characters printed?

Changing the priority of the `telemetry_task` to 2 (higher than the `beacon_task`'s priority of 1) has **no noticeable effect**. This is because both tasks spend most of their time in a **Blocked** state, waiting for `vTaskDelay()` to finish. A higher-priority task only preempts a lower-priority one when both are ready to run. Since they have long, independent delays, they rarely compete for the CPU. Increasing the telemetry data size (more characters) would be such a fast operation for the ESP32 that the beacon task would remain unaffected.

#### **Q2. Increase Load (Starvation):** Remove the `vTaskDelay` in the print task... Describe the behavior you observed.

When `vTaskDelay()` is removed from the `print_task` the console is flooded with the status messages defined but there is not discernable change in the blink task in both the Wokwi simulator or the physical esp. I expected the blink task to stop running.


**Observed Behavior:**
1.  The Wokwi serial terminal console is flooded with telemetry messages at probably maximum speed.
2.  The LED continues to blink


#### **Q3. Thematic Customization:** ...might there be some considerations that you would want to take into consideration in how verbose (or not) you want your messages to be? Additionally, explain why this system benefits from having correct functionality at predictable times.

Bandwidth is valuable on a satellite because the more data thats used for system messages is the less can be used for the data it was sent up to collect. So sending a string of characters instead of a simple 1 or 0 for status is not efficient. Ideally only the bit will be transmitted and then it can be decoded on the ground for easier reading.

These status messages happening at predictable times can be useful for troubleshooting problems because you can look back and see the state of all the other relavent variables at the time that the status bit changed which would help.

#### **Q4. Identify/Verify the period of each task.**
a. **Describe how you measure the periods:**
    * **Beacon Task:** I used the **Logic Analyzer** in Wokwi, connecting a probe to GPIO 2 then looked at the .vcd file in notepad the period between 1 -1  = 497,497,300 ns
    * **Telemetry Task:** I observed the timestamps in the **Serial Monitor** to calculate the time between consecutive messages.

b. **LED blink task period:** **~500 ms (497.497300)** (2 Hz), as verified by the logic analyzer.

c. **Print task period:** **~10,000 ms (10 seconds)**, as verified by the serial monitor timestamps.

#### **Q5. Did our system tasks meet the timing requirements? How do you know? How did you verify it?**

**Yes, the system tasks met their timing requirements.**

* **How I know:** The tasks ran concurrently without disrupting each other's schedules. The beacon maintained its 2 Hz frequency while telemetry was sent every 10 seconds.
* **How I verified it:** I used the Wokwi **Logic Analyzer** for the beacon and observed the **Serial Monitor timestamps** for the telemetry task. Both tools provided direct evidence that the timing deadlines were being met.

#### **Q6. If the LED task had been written in a single-loop... Can you cause the LED to miss its timing requirements?**

Yes. In a single super-loop, it is trivial to cause a timing failure.

* **How to cause failure:** If the code to "gather and transmit telemetry" took a variable or long amount of time (e.g., waiting for a sensor reading or a radio response), it would directly delay the next beacon toggle. Simulating this with a `vTaskDelay(pdMS_TO_TICKS(400));` inside the loop after the print statement would completely destroy the beacon's 500 ms period, making its timing unreliable.

#### **Q7. Do you agree or disagree: By using multitasking, we were able to achieve timing determinism for the LED blink. Why or why not?**

**I agree completely.**

Using FreeRTOS multitasking is what enables **timing determinism** for the critical beacon task. The RTOS scheduler isolates the tasks. The `beacon_task`'s timing is governed only by its own 250 ms delay. When it's delaying, it's **Blocked** and doesn't use the CPU, allowing the scheduler to run other tasks like `telemetry_task`. This **decoupling** ensures that even if the telemetry task were to become more complex or take longer, the beacon's timing would remain unaffected, guaranteeing the satellite's most critical "heartbeat" signal is stable.

---

### AI Usage Citation

I consulted a generative AI assistant (Gemini 2.5pro) to help structure the `README.md` file for clarity and to refine my explanations for the analysis questions.
AI was also used to determine the correct syntax to use in the main.c file as well as clarifying questions on the programs operations

