#define NOMINMAX // Need this to placed here to overcome microsoft min max intereference with std::min std::max

#include "VW/Editor/Interface/theme.h"
#include <FrameWork/AFW/Interface/IconsFontAwesome.h>

#include <Framework/AFW/Application/global.h> // Must be placed here above all other includes
#include <FrameWork/AFW/Application/afw_app_base.h>

//#include <FrameWork/AFW/Utils/afw_logger.h>


#include <FrameWork/OGLFW/Window/glfw_ogl_window.h>
#include <FrameWork/OGLFW/imGui/oglfw_imgui_glfw.h>

#include "VW/Editor/Main_Window/Panels/log_panel.h"
//#include "Panels/parameter_panel.h"
//#include "Panels/node_editor_panel.h"
//#include "Panels/animation_timeline_panel.h"

class app_test_class : public afw_app_base_class {
public:
    app_test_class() {}
    ~app_test_class() {}

    glfw_openGL_window_class* create_glfw_window() {
        glfw_openGL_window_class* glfw_window = new glfw_openGL_window_class();
        glfw_window->settings.setGLVersion(4, 6);
        glfw_window->create_window("Virtual Worlds", { 200.0f,200.0f }, 1200, 800);
        return glfw_window;
    }

    void  define_logger() {
        logger = new afw_Logger_class("logger.txt");
        globalc::set_current_logger(logger);
    }

    void setup() override {
        define_logger();

        //globalc::get_current_logger()->log(LogLevel::INFO,"logger 1 works");
        //afw_Logger_class *logg = globalc::get_current_logger();
        //logg->log(LogLevel::INFO, "logger 2 works");

        glfw_window = create_glfw_window();
        if (!glfw_window) {
            globalc::get_current_logger()->log(LogLevel::CRITICAL, "Unable to initialize/create OpenGL GLFW! : Application Aborted");
            exit(0);
        }

        // If have multiple windows decide on and change window activity here
        glfw_window->active = true;
        active_window = glfw_window;

        //initialise imgui
        oglfw_ImGui.ImGui_init(glfw_window->get_window_ptr());

        log_panel = new log_panel_class();
        if (log_panel == NULL) {
            globalc::get_current_logger()->log(LogLevel::CRITICAL, "No Applicaton Logger Defined : Cannot perform application");
            return;
        }


        //initialise ImGui for vulkan Cannot be done before vulkan is initialised !!!!!
        // ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
        // Set up the fonts file to use to display text 
        // and the awesome icon font file to display icons since ImGui is not designed
        // to have icon images imported and displayed as part of the GUI !!!!!!!
        ImFontConfig cfg;
        cfg.OversampleH = 3;
        cfg.OversampleV = 1;
        cfg.PixelSnapH = true;
        //cfg.GlyphExtraSpacing.x = 0.0f;// Depreciated
        //cfg.GlyphExtraSpacing.y = 0.0f;// Depreciated
        cfg.GlyphExtraAdvanceX = 0.0f; // New to ImGui to replace GlyphExtraSpacing
        cfg.RasterizerMultiply = 1.25f;

        ImGuiIO& io = ImGui::GetIO();

        io.Fonts->Clear();
        ImFont* mainFont = io.Fonts->AddFontFromFileTTF("Fonts/Cousine-Regular.ttf", 13.0f, &cfg);

        static const ImWchar icons_ranges[] = { ICON_MIN_FA, ICON_MAX_FA, 0 };

        ImFontConfig icons_config;
        icons_config.MergeMode = true;
        icons_config.GlyphOffset = ImVec2(0, 1);

        ImFont* iconFont = io.Fonts->AddFontFromFileTTF("Fonts/fontawesome_6_solid.otf", 13.0f + 1.0, &icons_config, icons_ranges);
        // ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    }

    void run_loop() override {
        while (!glfwWindowShouldClose(glfw_window->get_window_ptr()))
        {
            //printf("here\n");

            // I-O
            glfwSwapBuffers(glfw_window->get_window_ptr());// THis must be present
            glfw_window->poll_events();





            //log(LogLevel::INFO, "test logger\n");

            //if (key_pressed(glfw_window) && active_key(glfw_window) == GLFW_KEY_A) {
            //    printf("run loop key pressed GLFW_KEY_A\n");
            //    glfw_window->glfw_key_event->reset_key_event();
            //}

            //if (mouse_button_pressed(glfw_window) && active_mouse_button(glfw_window) == GLFW_MOUSE_BUTTON_LEFT) {
            //    printf("run loop key pressed GLFW_MOUSE_BUTTON_LEFT\n");

            //    glfw_window->glfw_mouse_event->reset_button_event();
            //}

            //if (mouse_scroll_active(glfw_window)) {
            //    printf("run loop mouse_scroll_active\n");
            //    glfw_window->glfw_mouse_event->reset_scroll_event();
            //}

            //if (entered_window(glfw_window)) {
            //    printf("run loop entered_window\n");
            //    glfw_window->glfw_cursor_event->reset_cursor_enter_event();
            //}

            //if (glfw_window->is_window_hovered()) {
            //    glm::vec2 window_pos = get_cursor_position(glfw_window);
            //    //printf("cursor position callback x : %f :: y : %f\n", window_pos.x, window_pos.y);
            //}

            //if (window_resized(glfw_window)) {
            //    glm::vec2 window_size = window_resize(glfw_window);
            //    printf("window resize callback x : %f :: y : %f\n", window_size.x, window_size.y);
            //    glfw_window->glfw_window_event->end_window_resized();
            //}

            //if (window_focused(glfw_window)) {
            //    //printf("run loop window_focused\n");
            //    active_window = glfw_window;
            //}

            //if (window_maximized(glfw_window)) {
            //    printf("run loop window_maximized %i\n",glfw_window->glfw_window_event->window_maximized);
            //}

            draw_frame();
        }


    }

    void draw_frame() {
        //const ImGuiIO& io = ImGui::GetIO();// This crashes app and causes problems if it a is private variable

        glfwMakeContextCurrent(glfw_window->get_window_ptr());
        oglfw_ImGui.ImGui_pre_render();

        // Define interface style parameters each render pass so as
        // to be able to change interface style or style components
        tron_style();

        //// Log panel to display application logging messages and shader code compile error messages
        log_panel->display_application_log();
        log_panel->display_code_log();

        // Following uncommented when investigating ImGui widget examples
        ImGui::Begin;
        bool show_demo_window = true;
        ImGui::ShowDemoWindow(&show_demo_window);
        ImGui::End;
        // ----------------------------------




        oglfw_ImGui.ImGui_post_render(glfw_window);
    }

    //#####################################

    void DrawEditor() {

    }


    // =============== keyboard interactions ==============

    bool key_pressed(glfw_window_base_class* glfw_window) {
        return(glfw_window->key_pressed());
    }

    int active_key(glfw_window_base_class* glfw_window) {
        return(glfw_window->active_key());
    }

    // =========== Mouse interactions ===================
    bool mouse_button_pressed(glfw_window_base_class* glfw_window) {
        return(glfw_window->mouse_button_pressed());
    }

    int active_mouse_button(glfw_window_base_class* glfw_window) {
        return(glfw_window->active_mouse_button());
    }

    bool mouse_scroll_active(glfw_window_base_class* glfw_window) {
        return(glfw_window->mouse_scroll_active());
    }
    // =========== Cursor interactions ===================
    bool entered_window(glfw_window_base_class* glfw_window) {
        return(glfw_window->entered_window());
    }

    glm::vec2 get_cursor_position(glfw_window_base_class* glfw_window) {
        return glfw_window->cursor_position();
    }

    // ============= Window interactions ====================
    bool window_resized(glfw_window_base_class* glfw_window) {
        return glfw_window->window_resized();
    }

    glm::ivec2 window_resize(glfw_window_base_class* glfw_window) {
        return glfw_window->window_resize();
    }

    bool window_focused(glfw_window_base_class* glfw_window) {
        return glfw_window->window_focused();
    }

    bool window_maximized(glfw_window_base_class* glfw_window) {
        return glfw_window->window_maximised();
    }
    // =================================================

    void close() override {
        delete log_panel;

        delete logger;

        if (glfw_window) glfw_window->close();
        glfwTerminate();


    }

protected:
    glfw_openGL_window_class* glfw_window;
    glfw_openGL_window_class* active_window = nullptr;



private:
    afw_Logger_class* logger;

    oglFW_ImGui_GLFW_class oglfw_ImGui;

    // UI components
    log_panel_class* log_panel;
    //parameter_panel_class           parameter_panel;
    //node_editor_panel_class         node_editor_panel;
    //animation_timeline_panel_class  animation_timeline_panel;
    //scene_node_editor_class        *scene_node_editor;

    //#######################
    bool viewportHovered = false;
    bool fullscreen = false;
    glm::ivec2 viewportSize = { 64, 48 };
    glm::ivec2 newViewportSize = viewportSize;

};


int main() {
    app_test_class* app = new app_test_class;


    app->run();

    exit(0);
}

