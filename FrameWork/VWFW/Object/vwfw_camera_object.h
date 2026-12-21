#pragma once

#include "vwfw_object.h"

//#include <FrameWork/AFW/Window/glfw_window_base.h>
//#include <FrameWork/AFW/Objects/afw_camera_ui_base.h>
//#include <FrameWork/AFW/ImGUI/ImGuiEx/imgui_widgets.h>

#include <FrameWork/OGLFW/Shader/oglfw_shader.h>

#include "Widgets/vwfw_camera_widget.h"

#define CAMERA_ENTITY_OBJECT_DATA_TYPE_ID 10

class vwfw_camera_object_class : public vwfw_object_base_class , public oglfw_camera_base_class {
public:
	vwfw_camera_object_class() {}
	~vwfw_camera_object_class() {}

	bool initialise_object() override {
		OBJECT_ENTITY_ID_DATA_TYPE object_data_type			= CAMERA_ENTITY_OBJECT_DATA_TYPE_ID;
		OBJECT_ENTITY_ID_DATA_TYPE object_category_type		= CATEGORY_TYPE_ID_SCENE_MANDATORY_OBJECT;
		OBJECT_ENTITY_ID_DATA_TYPE object_sub_category_type = INVALID_ID;

		mandatory_scene_object = true;
        display_object = false;
        
        initialise();
		// Components needed here
		// translation component
		// shader component

		return true;
	}

	bool copy_object(vwfw_object_base_class* object_to_copy) override {

		return true;
	}

	bool display_object_ui() override {
        camera_poperties_widget.display(this, name);

		//for (vwfw_component_base_class* component : components) {
		//}

		return true;
	};

    bool update_object_shader_data(int shader_id) override {
        if (shader_id < 0) {
            std::cout << "oglfw_camera_base_class::update_shader_uniforms : shader_id < 0 " << shader_id << std::endl;
            return false;
        }

        update_shader_uniforms(shader_id);
        
        return true; 
    }

    // have processInput be a virtual function to be defined in a derived class
    //This is the callback function for input data, keyboard, mouse etc
    void processInput(GLFWwindow* window, gflw_event_struct_type& glfw_event) override
    {
        if (glfw_event.glfw_key_event->key_pressed || glfw_event.glfw_key_event->key_repeat) {
            //printf("processInput key pressed\n");
            key_pressed(*glfw_event.glfw_key_event);
            glfw_event.glfw_key_event->reset_key_event();
        }

        if (glfw_event.glfw_key_event->key_released) {
            // printf("processInput key pressed\n");
            key_released(*glfw_event.glfw_key_event);
            glfw_event.glfw_key_event->reset_key_event();
        }

        if (glfw_event.glfw_mouse_event->button_pressed) {
            perform_mouse_pressed_action(window, *glfw_event.glfw_mouse_event, *glfw_event.glfw_cursor_event, 0);
            glfw_event.glfw_mouse_event->reset_button_event();
        }

        if (glfw_event.glfw_mouse_event->button_released) {
            mouse_button_released(window, *glfw_event.glfw_mouse_event, *glfw_event.glfw_cursor_event);
            glfw_event.glfw_mouse_event->reset_button_event();
        }

        if (glfw_event.glfw_mouse_event->mouse_scroll_active) {
            mouse_scrolled(*glfw_event.glfw_mouse_event, *glfw_event.glfw_cursor_event);
            glfw_event.glfw_mouse_event->reset_scroll_event();
        }

        /*
///If the 'esc' key was pressed
                if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
                {
    ///Close the window
                    glfwSetWindowShouldClose(window, true);
                }

///\/////////////////////////CAMERA CONTROLS////////////////////////////////////

    ///\//////////////////
    ///CAMERA POSITION////
    ///\//////////////////

    ///Move front and back
                if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
                {
                    MoveCamera(camera_movement_enum::FORWARD);
                }
                if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
                {
                    MoveCamera(camera_movement_enum::BACKWARD);
                }

///Move left and right
                if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
                {
                    MoveCamera(camera_movement_enum::LEFT);
                }
                if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
                {
                    MoveCamera(camera_movement_enum::RIGHT);
                }

///Move Up and Down
                if (glfwGetKey(window, GLFW_KEY_PAGE_UP) == GLFW_PRESS)
                {
                    MoveCamera(camera_movement_enum::UP);
                }
                if (glfwGetKey(window, GLFW_KEY_PAGE_DOWN) == GLFW_PRESS)
                {
                    MoveCamera(camera_movement_enum::DOWN);
                }

///\////////////////////////////////////////////////////////////////////////////

    ///\/////////////////
    ///CAMERA ROTATION///
    ///\/////////////////

    ///Update new Yaw angle
                if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
                {
                    MoveCamera(camera_movement_enum::RIGHT_SPIN);
                }

                if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
                {
                    MoveCamera(camera_movement_enum::LEFT_SPIN);
                }

///Update new Pitch angle
                if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
                {
                    MoveCamera(camera_movement_enum::UP_SPIN);
                }

                if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
                {
                    MoveCamera(camera_movement_enum::DOWN_SPIN);
                }

                if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
                {
                    MoveCamera(camera_movement_enum::ROLL_RIGHT);
                }

                if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
                {
                    MoveCamera(camera_movement_enum::ROLL_LEFT);
                }
        */
    }


    // !!!!!!!!!!!!!!!!! WILL THESE BE NEEDED !!!!!!!!!!!!
    void set_glfw_Window(glfw_window_base_class* cwindow) {
        glfw_window = cwindow;
    }

    GLFWwindow* get_glfw_Window_ptr() {
        //return window;
        glfw_window->get_window_ptr();
    }

    glfw_window_base_class* get_glfw_Window() {
        //return window;
        return(glfw_window);
    }
    // !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

protected:
    GLFWwindow* window = nullptr;
    glfw_window_base_class* glfw_window = nullptr;
private:
    camera_poperties_widget_class camera_poperties_widget;

};