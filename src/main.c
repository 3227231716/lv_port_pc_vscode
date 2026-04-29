/**
 * @file main.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#ifndef _DEFAULT_SOURCE
  #define _DEFAULT_SOURCE /* needed for usleep() */
#endif

#include <stdlib.h>
#include <stdio.h>
#ifdef _MSC_VER
  #include <Windows.h>
#else
  #include <unistd.h>
  #include <pthread.h>
#endif
#include "lvgl/lvgl.h"
#include "lvgl/examples/lv_examples.h"
#include "lvgl/demos/lv_demos.h"
#include <SDL.h>

#include "hal/hal.h"

/*********************
 *      DEFINES
 *********************/

#define APP_WIN_WIDTH 720
#define APP_WIN_HEIGHT 880

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static const char * get_background_image_path(void);
static void setup_background(lv_obj_t * parent);

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

#if LV_USE_OS != LV_OS_FREERTOS

int main(int argc, char **argv)
{
  (void)argc; /*Unused*/
  (void)argv; /*Unused*/

  /*Initialize LVGL*/
  lv_init();

  /*Initialize the HAL (display, input devices, tick) for LVGL*/
  sdl_hal_init(APP_WIN_WIDTH, APP_WIN_HEIGHT);

  /* Run the default demo */
  /* To try a different demo or example, replace this with one of: */
  /* - lv_demo_benchmark(); */
  /* - lv_demo_stress(); */
  /* - lv_example_label_1(); */
  /* - etc. */
  lv_demo_widgets();
  setup_background(lv_scr_act());

  lv_obj_t * label = lv_label_create(lv_scr_act());
  //lv_label_set_text(label, "Hello uzi! LVGL is running.");
  lv_obj_set_style_text_color(label, lv_color_white(), 0);
  lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_set_width(label, lv_pct(90));
  lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

  while(1) {
    /* Periodically call the lv_task handler.
     * It could be done in a timer interrupt or an OS task too.*/
    uint32_t sleep_time_ms = lv_timer_handler();
    if(sleep_time_ms == LV_NO_TIMER_READY){
	sleep_time_ms =  LV_DEF_REFR_PERIOD;
    }
#ifdef _MSC_VER
    Sleep(sleep_time_ms);
#else
    usleep(sleep_time_ms * 1000);
#endif
  }

  return 0;
}


#endif

/**********************
 *   STATIC FUNCTIONS
 **********************/

static const char * get_background_image_path(void)
{
  static const char * candidates[] = {
      "A:assets/attachment.png",
      "A:assets/attachment.jpg",
      "A:assets/attachment.jpeg",
      "A:assets/attachment.bmp",
      "A:assets/attachment.webp",
      "A:lvgl/docs/src/_static/images/home_1.png",
      NULL,
  };

  for(uint32_t i = 0; candidates[i] != NULL; i++) {
    lv_fs_file_t f;
    if(lv_fs_open(&f, candidates[i], LV_FS_MODE_RD) == LV_FS_RES_OK) {
      lv_fs_close(&f);
      return candidates[i];
    }
  }

  return NULL;
}

static void setup_background(lv_obj_t * parent)
{
  const char * bg_path = get_background_image_path();

  lv_obj_set_style_bg_color(parent, lv_color_hex(0x202020), 0);
  lv_obj_set_style_bg_opa(parent, LV_OPA_COVER, 0);

  if(bg_path == NULL) {
    return;
  }

  lv_obj_t * bg = lv_image_create(parent);
  lv_image_set_src(bg, bg_path);
  lv_obj_center(bg);
  lv_obj_move_to_index(bg, 0);

  lv_image_header_t header;
  if(lv_image_decoder_get_info(bg_path, &header) != LV_RESULT_OK || header.w == 0 || header.h == 0) {
    return;
  }

  lv_display_t * disp = lv_display_get_default();
  int32_t sw = lv_display_get_horizontal_resolution(disp);
  int32_t sh = lv_display_get_vertical_resolution(disp);

  int32_t scale_x = (sw * 256) / (int32_t)header.w;
  int32_t scale_y = (sh * 256) / (int32_t)header.h;
  int32_t scale = LV_MAX(scale_x, scale_y);
  if(scale < 256) scale = 256;

  lv_image_set_scale(bg, scale);
  lv_obj_center(bg);
}
