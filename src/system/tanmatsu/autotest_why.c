// Hardware self-test for the WHY2025 port, built only with TIC80_AUTOTEST=1 in
// the environment: types into the console through the BSP's input queue as if
// someone pressed the keys, and the console's own output lands on the log.
#include "bsp/input.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "tic80.h"
#include <stdio.h>
#include <string.h>

// A screenshot on the log: the colours the frame uses, then run-length coded
// indices into them, as hex. scratchpad tools turn it back into a PNG.
static volatile const char* shot_name = NULL;

static void shot(const char* name, int wait_ms)
{
    shot_name = name;
    while(shot_name)
        vTaskDelay(pdMS_TO_TICKS(20));
    vTaskDelay(pdMS_TO_TICKS(wait_ms));
}

void autotest_why_frame(const uint32_t* screen)
{
    const char* name = (const char*)shot_name;
    if(!name || !screen)
        return;
    uint32_t colours[256];
    int count = 0;
    printf("\nSHOT %s %d %d\n", name, TIC80_FULLWIDTH, TIC80_FULLHEIGHT);
    static uint8_t idx[TIC80_FULLWIDTH * TIC80_FULLHEIGHT];
    for(int i = 0; i < TIC80_FULLWIDTH * TIC80_FULLHEIGHT; i++)
    {
        uint32_t c = screen[i] & 0xFFFFFF;
        int k = 0;
        while(k < count && colours[k] != c)
            k++;
        if(k == count && count < 256)
            colours[count++] = c;
        idx[i] = (uint8_t)k;
    }
    printf("PAL");
    for(int k = 0; k < count; k++)
        printf(" %06lx", (unsigned long)colours[k]);
    printf("\n");
    int col = 0;
    for(int i = 0; i < TIC80_FULLWIDTH * TIC80_FULLHEIGHT;)
    {
        int run = 1;
        while(i + run < TIC80_FULLWIDTH * TIC80_FULLHEIGHT && idx[i + run] == idx[i] && run < 255)
            run++;
        printf("%02x%02x", run, idx[i]);
        i += run;
        if(++col == 40)
        {
            printf("\n");
            col = 0;
        }
    }
    printf("\nEND\n");
    fflush(stdout);
    shot_name = NULL;
}

static void sc(bsp_input_scancode_t code, int wait_ms)
{
    QueueHandle_t q = NULL;
    bsp_input_get_queue(&q);
    bsp_input_event_t e = {.type = INPUT_EVENT_TYPE_SCANCODE, .args_scancode = {.scancode = code}};
    xQueueSend(q, &e, portMAX_DELAY);
    vTaskDelay(pdMS_TO_TICKS(150));
    e.args_scancode.scancode = code | BSP_INPUT_SCANCODE_RELEASE_MODIFIER;
    xQueueSend(q, &e, portMAX_DELAY);
    vTaskDelay(pdMS_TO_TICKS(wait_ms));
}

static void type(const char* s, int wait_ms)
{
    QueueHandle_t q = NULL;
    bsp_input_get_queue(&q);
    for(; *s; s++)
    {
        bsp_input_event_t e = {.type = INPUT_EVENT_TYPE_KEYBOARD, .args_keyboard = {.ascii = *s}};
        e.args_keyboard.utf8[0] = *s;
        xQueueSend(q, &e, portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(80));
    }
    vTaskDelay(pdMS_TO_TICKS(400));
    sc(BSP_INPUT_SCANCODE_ENTER, wait_ms);
}

// The console's unsaved-changes check (the cart hash is cached, studio.c):
// a fresh cart loads without a question, an edited one asks first.
static void autotest_task(void* arg)
{
    vTaskDelay(pdMS_TO_TICKS(9000));
    type("demo", 4000);
    ESP_LOGI("autotest", "load fire");
    type("load fire.tic", 4000);
    ESP_LOGI("autotest", "new lua, nothing changed so no question");
    type("new lua", 3000);
    shot("new", 300);
    ESP_LOGI("autotest", "load fire again, edit the code");
    type("load fire.tic", 3000);
    sc(BSP_INPUT_SCANCODE_F1, 2000);
    type("-- edited", 1500);
    shot("edited", 300);
    sc(BSP_INPUT_SCANCODE_ESC, 2000);
    shot("console", 300);
    ESP_LOGI("autotest", "load tetris: must warn");
    type("load tetris.tic", 3000);
    shot("warn", 300);
    ESP_LOGI("autotest", "done");
    vTaskDelete(NULL);
}

void autotest_why_start(void)
{
    xTaskCreatePinnedToCore(autotest_task, "autotest", 4096, NULL, 3, NULL, 1);
}
