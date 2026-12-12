/** \file indev.h
 *  \brief Implementation file for C++ wrapper for lv_indev_t objects.
 *
 *  Author: Vincent Paeder
 *  License: MIT
 */
#include "indev.h"
#include "group.h"
#include "object.h"

namespace lvgl::core {

    InputDevice::InputDevice() {
        this->lv_obj = LvPointerType(lv_indev_create());
        lv_indev_set_user_data(this->raw_ptr(), static_cast<void*>(this));
        lv_indev_set_read_cb(this->raw_ptr(), [](lv_indev_t * indev, lv_indev_data_t * data) {
            auto obj = reinterpret_cast<InputDevice*>(lv_indev_get_user_data(indev));
            obj->read(data);
        });
    }

    void InputDevice::set_display(lv_display_t * disp) {
        lv_indev_set_display(this->raw_ptr(), disp);
    }

    void InputDevice::set_display(Display & disp) {
        this->set_display(disp.raw_ptr());
    }

    void InputDevice::set_type(lv_indev_type_t type) {
        lv_indev_set_type(this->raw_ptr(), type);
    }

    void InputDevice::enable(bool en) {
        lv_indev_enable(this->raw_ptr(), en);
    }

    lv_indev_type_t InputDevice::get_type() const {
        return lv_indev_get_type(this->raw_ptr());
    }

    void InputDevice::reset(const Object & obj) {
        lv_indev_reset(this->raw_ptr(), const_cast<lv_obj_t*>(obj.raw_ptr()));
    }

    void InputDevice::reset_long_press() {
        lv_indev_reset_long_press(this->raw_ptr());
    }

    lv_dir_t InputDevice::get_gesture_dir() const {
        return lv_indev_get_gesture_dir(this->raw_ptr());
    }

    void InputDevice::wait_release() {
        lv_indev_wait_release(this->raw_ptr());
    }

    void InputDevice::add_event_cb(Event::Cb event_cb, lv_event_code_t filter) {
        lv_indev_add_event_cb(this->raw_ptr(), Event::dispatch, filter, reinterpret_cast<void*>(event_cb));
    }

    void InputDevice::add_event_cb(lv_event_cb_t event_cb, lv_event_code_t filter, void * user_data) {
        lv_indev_add_event_cb(this->raw_ptr(), event_cb, filter, user_data);
    }

    void InputDevice::for_each(const std::function<void(InputDevice &)> & fn) {
        for (auto * indev = lv_indev_get_next(nullptr); indev; indev = lv_indev_get_next(indev)) {
            InputDevice dev(indev, false);
            fn(dev);
        }
    }


    PointerInputDevice::PointerInputDevice() {
        this->set_type(LV_INDEV_TYPE_POINTER);
    }

    void PointerInputDevice::set_cursor(const Object & cursor) {
        lv_indev_set_cursor(this->raw_ptr(), const_cast<lv_obj_t*>(cursor.raw_ptr()));
    }

    lv_point_t PointerInputDevice::get_point() const {
        lv_point_t pt{};
        lv_indev_get_point(this->raw_ptr(), &pt);
        return pt;
    }

    lv_dir_t PointerInputDevice::get_scroll_dir() const {
        return lv_indev_get_scroll_dir(this->raw_ptr());
    }

    Object PointerInputDevice::get_scroll_obj() const {
        return Object(lv_indev_get_scroll_obj(this->raw_ptr()), false);
    }

    lv_point_t PointerInputDevice::get_vect() const {
        lv_point_t pt{};
        lv_indev_get_vect(this->raw_ptr(), &pt);
        return pt;
    }


    ButtonInputDevice::ButtonInputDevice() {
        this->set_type(LV_INDEV_TYPE_BUTTON);
    }

    void ButtonInputDevice::set_button_points(const std::vector<lv_point_t> & points) {
        this->points = std::make_unique<lv_point_t[]>(points.size());
        std::copy(points.begin(), points.end(), this->points.get());
        lv_indev_set_button_points(this->raw_ptr(), this->points.get());
    }


    KeypadInputDevice::KeypadInputDevice() {
        this->set_type(LV_INDEV_TYPE_KEYPAD);
    }

    void KeypadInputDevice::set_group(const Group & group) {
         lv_indev_set_group(this->raw_ptr(), const_cast<lv_group_t*>(group.raw_ptr()));
   }

    uint32_t KeypadInputDevice::get_key() const {
        return lv_indev_get_key(this->raw_ptr());
    }


    EncoderInputDevice::EncoderInputDevice() {
        this->set_type(LV_INDEV_TYPE_ENCODER);
    }

}