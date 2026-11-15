#ifndef CURRENCY_TILE_LVGL
#define CURRENCY_TILE_LVGL
#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif
#include <lvgl.h>
class CurrencyTileLvgl
{
private:
    lv_obj_t *container;
    lv_obj_t *cc;
    lv_obj_t *label;
    lv_obj_t *rate;

public:
    void begin(lv_obj_t *parent);
    lv_obj_t *getContainer();
    void setCode(const char *cc);
    void setLabel(const char *label);
    void setRate(float rate);
};
#endif