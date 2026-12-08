/** \file win.cpp
 *  \brief Implementation file for C++ wrapper for lv_win_t objects.
 *
 *  Author: Vincent Paeder
 *  License: MIT
 */
#include "win.h"
#if LV_USE_WIN

#include "../../draw/image.h"

// lv_win is deprecated in LVGL, but still wrapped here
LV_DEPRECATIONS_IGNORE_BEGIN
namespace lvgl::widgets {

    Window::Window() {
        this->initialize();
    }

    Window::Window(Object & parent) {
        this->initialize(parent);
    }

    void Window::initialize() {
        this->lv_obj = LvPointer<lv_obj_t, lv_obj_del>(lv_win_create(nullptr));
    }
    void Window::initialize(Object & parent) {
        this->lv_obj = LvPointer<lv_obj_t, lv_obj_del>(lv_win_create(parent.raw_ptr()));
    }

    Object Window::add_title(const std::string & txt) {
        return Object(lv_win_add_title(this->raw_ptr(), txt.c_str()));
    }

    Object Window::add_btn(const ImageDescriptor & icon, lv_coord_t btn_w) {
        return Object(lv_win_add_button(this->raw_ptr(), icon.raw_ptr(), btn_w));
    }

    Object Window::add_btn(const std::string & icon, lv_coord_t btn_w) {
        return Object(lv_win_add_button(this->raw_ptr(), icon.c_str(), btn_w));
    }

    Object Window::get_header() const {
        return Object(lv_win_get_header(const_cast<lv_cls_ptr>(this->raw_ptr())));
    }

    Object Window::get_content() const {
        return Object(lv_win_get_content(const_cast<lv_cls_ptr>(this->raw_ptr())));
    }

}
LV_DEPRECATIONS_IGNORE_END
#endif // LV_USE_WIN