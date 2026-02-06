#include <lvgl.h>
#include "display.h"
#include "esp_bsp.h"
#include "lv_port.h"
#include <vector>
#include <string.h>
#include <esp_log.h>

// If using LVGL v8.x, the QR header is usually here:
#include "extra/libs/qrcode/lv_qrcode.h" 

#define DEMO_PIC 2
#define CURR_DEMO DEMO_PIC 

#if CURR_DEMO == DEMO_PIC
#define DISPLAY_WIDTH 480
#define DISPLAY_HEIGHT 320

static lv_obj_t *qr_obj = NULL;
static lv_obj_t *url_label = NULL;

void show_new_pic()
{
  bsp_display_lock(0);

  // 1. Create the QR code widget (200x200 pixels)
  qr_obj = lv_qrcode_create(lv_scr_act(), 200, lv_color_hex(0x000000), lv_color_hex(0xFFFFFF));

  // 2. Set the PayMongo URL (Much cleaner than base64!)
  const char * data = "https://pm.link/org-64gTGasTDd99u9nRqN8A1soN/test/ApescvH";
  lv_qrcode_update(qr_obj, data, strlen(data));

  // 3. Center it and add a white border for scannability
  lv_obj_center(qr_obj);
  lv_obj_set_style_border_color(qr_obj, lv_color_hex(0xFFFFFF), 0);
  lv_obj_set_style_border_width(qr_obj, 5, 0);

  // 4. Create URL label below the QR code
  url_label = lv_label_create(lv_scr_act());
  lv_label_set_text(url_label, "Scan to Pay via PayMongo");
  // Align 20 pixels below the QR code
  lv_obj_align_to(url_label, qr_obj, LV_ALIGN_OUT_BOTTOM_MID, 0, 20);
  lv_obj_set_width(url_label, DISPLAY_WIDTH);
  lv_obj_set_style_text_align(url_label, LV_TEXT_ALIGN_CENTER, 0);
  
  bsp_display_unlock();
}
#endif

#define LVGL_PORT_ROTATION_DEGREE (90)

void setup();
void loop();

extern "C" void app_main(void)
{
  setup();
  while (1) {
    loop();
  }
}

void setup()
{
  esp_rom_printf("Initialize panel device\n");
  bsp_display_cfg_t cfg = {
      .lvgl_port_cfg = ESP_LVGL_PORT_INIT_CONFIG(),
      .buffer_size = EXAMPLE_LCD_QSPI_H_RES * EXAMPLE_LCD_QSPI_V_RES,
#if LVGL_PORT_ROTATION_DEGREE == 90
      .rotate = LV_DISP_ROT_90,
#elif LVGL_PORT_ROTATION_DEGREE == 270
      .rotate = LV_DISP_ROT_270,
#elif LVGL_PORT_ROTATION_DEGREE == 180
      .rotate = LV_DISP_ROT_180,
#elif LVGL_PORT_ROTATION_DEGREE == 0
      .rotate = LV_DISP_ROT_NONE,
#endif
  };

  bsp_display_start_with_config(&cfg);
  bsp_display_backlight_on();

  // IMPORTANT: Call the function to actually draw the QR code!
#if CURR_DEMO == DEMO_PIC
  show_new_pic();
#endif
}

void loop()
{
  // Allow LVGL to handle tasks
  vTaskDelay(pdMS_TO_TICKS(10)); 
}