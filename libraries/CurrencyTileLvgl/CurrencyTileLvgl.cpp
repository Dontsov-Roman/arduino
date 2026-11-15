#include "CurrencyTileLvgl.h"

void CurrencyTileLvgl::begin(lv_obj_t *parent)
{
    this->container = lv_obj_create(parent);
    this->label = lv_label_create(this->container);
    this->rate = lv_label_create(this->container);
    this->cc = lv_label_create(this->container);

    lv_obj_set_size(this->container, lv_pct(15), LV_SIZE_CONTENT);
    lv_obj_set_height(this->cc, LV_SIZE_CONTENT);
    lv_obj_set_height(this->label, LV_SIZE_CONTENT);
    lv_obj_set_height(this->rate, LV_SIZE_CONTENT);

    lv_obj_align_to(this->rate, this->label, LV_ALIGN_LEFT_MID, 0, 20);
    lv_obj_align_to(this->cc, this->rate, LV_ALIGN_LEFT_MID, 0, 20);
}
lv_obj_t *CurrencyTileLvgl::getContainer()
{
    return this->container;
}
void CurrencyTileLvgl::setLabel(const char *label)
{
    lv_label_set_text(this->label, label);
}

void CurrencyTileLvgl::setCode(const char *code)
{
    lv_label_set_text(this->cc, code);
}

void CurrencyTileLvgl::setRate(float rate)
{
    char buf[32];
    snprintf(buf, sizeof(buf), "%.2f", rate);
    lv_label_set_text(this->rate, buf);
}