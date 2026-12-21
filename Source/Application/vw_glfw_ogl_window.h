#pragma once

#include <FrameWork/OGLFW/Window/glfw_ogl_window.h>
#include <FrameWork/VXR/Core/vxr_object.h>


// Need to create this to satisfy vxr refptr class
class vw_glfw_ogl_window_class : public glfw_openGL_window_class , public vxr::Object{
public:
    using ClassName = vw_glfw_ogl_window_class;
    using BaseClassName = Object;
    virtual std::string type() const override { return "vw_glfw_ogl_window_class"; }
    virtual std::string base_type() const override { return "Object"; }


};