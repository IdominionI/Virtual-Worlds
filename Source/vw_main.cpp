
//#define IMGUI_DEFINE_MATH_OPERATORS
#include <FrameWork/AFW/Interface/IconsFontAwesome4.h>

#include <FrameWork/AFW/Application/afw_global.h>
#include <FrameWork/VWFW/Application/vwfw_global.h> 
#include <FrameWork/AFW/Application/afw_app_base.h>

#include <FrameWork/OGLFW/Window/glfw_ogl_window.h>
#include <FrameWork/OGLFW/ImGui/oglfw_imgui_glfw.h>

#include <FrameWork/VWFW/Editor/vwfw_log_panel.h>
#include <FrameWork/VWFW/Component/vwfw_generic_components.h>
#include <FrameWork/VWFW/Object/vwfw_generic_objects.h>
#include <FrameWork/VWFW/Scene/vwfw_scene_editor.h>

#include <glm/glm.hpp>

#include "Application/Module_HCP_Voxel/Editor/hcp_voxel_shader_code_editor_widget.h"
#include <FrameWork/VWFW/Editor/vwfw_glsl_editor.h>
#include <FrameWork/VWFW/Editor/vwfw_overlay.h>

#include "ThirdParty/ImGui/ImGuizmo_quat/imGuIZMOquat.h"
#define IMGUIZMO_USE_ONLY_ROT

#include "Application/Module_HCP_Voxel/Editor/hcp_voxel_generation_widget.h"
#include "Application/Module_HCP_Voxel/Object/hcp_voxel_object.h"

//#include <ThirdParty/ImGui/ImAnim/im_anim.h>

#include <FrameWork/VWFW/ImTimeline/TimelineExamples/TimelineExample.h>


class app_main_class : public afw_app_base_class {
public:
    app_main_class() {}
    ~app_main_class() {}

    glfw_openGL_window_class* create_glfw_window() {
        glfw_openGL_window_class* glfw_window = new glfw_openGL_window_class();
        glfw_window->settings.setGLVersion(4, 6);
        if (!glfw_window->create_window("Virtual Worlds", { 200.0f,200.0f }, 1200, 800)) {
            delete glfw_window;
            return nullptr;
        }
        return glfw_window;
    }

    void  define_logger() {
        logger = new afw_Logger_class("logger.txt");
        afw_globalc::set_current_logger(logger);
    }

    void setup() override {
        define_logger();

        glfw_window = create_glfw_window();
        if (!glfw_window) {
            afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "Unable to initialize/create OpenGL GLFW! : Application Aborted\n");
            exit(0);
        }

        //initialise imgui
        oglfw_ImGui.ImGui_init(glfw_window->get_window_ptr());

        log_panel = new log_panel_class();
        if (log_panel == NULL) {
            afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "No Applicaton Logger Defined : Cannot perform application\n");
            return;
        }
        vwfw_globalc::set_app_logger(log_panel);// ++++
        

        vwfw_scene_editor.display_crosshairs   = &display_crosshairs;
        vwfw_scene_editor.display_camera_info  = &display_info;
        vwfw_scene_editor.display_gimbal       = &display_gimbal;
        vwfw_scene_editor.xhair_color_viewport = &vw_cross_hair_overlay.cross_hair_color;
        vwfw_scene_editor.background_color     = &background_color;

        // This causes render problems and need to be left commented out until debuged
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

        // =========== TEST CODE OF SCENE DATA STORAGE TECHNIQUE ==============


        hcp_voxel_object.initialise_object();
        current_camera = &vwfw_scene_editor.vwfw_scene_manager.scene_camera;

        // ======== END TEST CODE OF SCENE DATA STORAGE TECHNIQUE ==============
    }



    void run_loop() override {
        glEnable(GL_DEPTH_TEST);

        glfw_window->inititialise_window_frame_buffer();

        gflw_event.glfw_key_event = glfw_window->glfw_key_event;
        gflw_event.glfw_mouse_event = glfw_window->glfw_mouse_event;

        gflw_event.glfw_cursor_event = glfw_window->glfw_cursor_event;

        while (!glfwWindowShouldClose(glfw_window->get_window_ptr()))
        {

//printf("Main Run Loop 000\n");
            // IO
            glfw_window->poll_events();

            if (glfwWindowShouldClose(glfw_window->get_window_ptr())) {
                afw_globalc::get_current_logger()->log(LogLevel::INFO, "EXITED APPLICATION WITHOUT SAVING CHANGES!!!!\n");
//wsm_application.exit_WSM();// If want to save before exiting application.
            }

            ///Process user input, in this case if the user presses the 'esc' key
            ///to close the application
            gflw_event.glfw_key_event = glfw_window->glfw_key_event;
            gflw_event.glfw_mouse_event = glfw_window->glfw_mouse_event;
            gflw_event.glfw_cursor_event = glfw_window->glfw_cursor_event;
            vwfw_scene_editor.vwfw_scene_manager.scene_camera.processInput(glfw_window->get_window_ptr(), gflw_event);

            // Update any changes to the window framebuffer to be used in rendering the scene
            // Code here in its raw form rather than as a function in class glfw_ogl_window so as to compare
            // with any opengl or glfw code that may be referenced as an example or modification
            glfwGetFramebufferSize(glfw_window->get_window_ptr(), &glfw_window->window_w, &glfw_window->window_h);
            glViewport(0, 0, glfw_window->window_w, glfw_window->window_h);

            // +++++++
            vwfw_scene_editor.vwfw_scene_manager.scene_camera.set_glfw_Window(glfw_window);
            vwfw_scene_editor.vwfw_scene_manager.scene_camera.view_port.width = glfw_window->window_w;
            vwfw_scene_editor.vwfw_scene_manager.scene_camera.view_port.height = glfw_window->window_h;
            vwfw_scene_editor.vwfw_scene_manager.scene_camera.view_port.x_pos = 0;
            vwfw_scene_editor.vwfw_scene_manager.scene_camera.view_port.y_pos = 0;


            //glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClearColor(background_color.r, background_color.g, background_color.b, background_color.a);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


            // !!!!!!!!!!!!!!! Window callback actions must be performed before ImGui rendering !!!!!!!!!!!!!

            //if (entered_window(glfw_window)) {
            //    printf("run loop entered_window\n");
            //    glfw_window->window_entered = true;
            //    glfw_window->glfw_cursor_event->reset_cursor_enter_event();
            //} else
            //    glfw_window->window_entered = false;

            //if (glfw_window->is_window_hovered()) {
            //    glm::vec2 window_pos = get_cursor_position(glfw_window);
            //    printf("cursor position callback x : %f :: y : %f\n", window_pos.x, window_pos.y);
            //}


            //if (window_is_resized(active_window)) {
            //    active_window->perform_window_resize_action();
            //}

            //if (window_is_moved(active_window)) {
            //    active_window->perform_window_move_action();
            //}

            //if (window_focused(glfw_window)) {
            //    //printf("run loop window_focused\n");
            //    //active_window = glfw_window;
            //    glfw_window->window_active = true;
            //} else
            //    glfw_window->window_active = false;

            //if (window_maximized(glfw_window)) {
            //    printf("run loop window_maximized %i\n",glfw_window->glfw_window_event->window_maximized);
            //}
//printf("Main Run Loop ZZZZ\n");


//printf("before02\n");
            oglfw_ImGui.ImGui_pre_render();

            display_crosshair_overlay();
            display_camera_info_overlay(&display_info);
            display_gimbal_overlay();


//printf("After02\n");
            draw_UI();// This must be placed before glfwSwapBuffers
//printf("After03\n");        
            oglfw_ImGui.ImGui_post_render(glfw_window);
//printf("After04\n");

            glfwSwapBuffers(glfw_window->get_window_ptr());// THis must be presentc
        }
    }

    void draw_UI() {
        // Define interface style parameters each render pass so as
        // to be able to change interface style or style components
        //tron_style();

        //// Log panel to display application logging messages and shader code compile error messages
        log_panel->display_application_log();// +++++
        log_panel->display_code_log(); // +++++

//printf("Main : draw_UI() 000\n");
        vwfw_scene_editor.display_editor();

        //vwfw_animation_widget.display_ui();
        //vwfw_group_animation_widget.display_ui();
        //vwfw_animation_group_windows_widget.display_ui();

        //ImTimeline::ShowDemoWindow();

//printf("Main : draw_UI() 111\n");
        // Following uncommented when investigating ImGui widget examples

        //ImGui::Begin;
        //bool show_demo_window = true;
        //ImGui::ShowDemoWindow(&show_demo_window);
        //ImGui::End;

        //ImAnimDemoWindow();
        //ImAnimDocWindow();
        //ImAnimUsecaseWindow();
        
        //ImTimeline::ShowDemoWindow();
        // ----------------------------------
        ImGui::Render();

//printf("Main : draw_UI() ZZZ\n");
    }

    void display_camera_info_overlay(bool* display_info) {
        if (*display_info) {
            static int location = 0;
            ImGuiIO& io = ImGui::GetIO();
            ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;
            if (location >= 0)
            {
                const float PAD = 10.0f;
                const ImGuiViewport* viewport = ImGui::GetMainViewport();
                ImVec2 work_pos = viewport->WorkPos; // Use work area to avoid menu-bar/task-bar, if any!
                ImVec2 work_size = viewport->WorkSize;
                ImVec2 window_pos, window_pos_pivot;
                window_pos.x = (location & 1) ? (work_pos.x + work_size.x - PAD) : (work_pos.x + PAD);
                window_pos.y = (location & 2) ? (work_pos.y + work_size.y - PAD) : (work_pos.y + PAD);
                window_pos_pivot.x = (location & 1) ? 1.0f : 0.0f;
                window_pos_pivot.y = (location & 2) ? 1.0f : 0.0f;
                ImGui::SetNextWindowPos(window_pos, ImGuiCond_Always, window_pos_pivot);
                ImGui::SetNextWindowViewport(viewport->ID);
                window_flags |= ImGuiWindowFlags_NoMove;
            }
            else if (location == -2)
            {
// Center window
                ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
                window_flags |= ImGuiWindowFlags_NoMove;
            }

            ImGui::SetNextWindowBgAlpha(0.35f); // Transparent background
            if (ImGui::Begin("Example: Simple overlay", display_info, window_flags))
            {
                ImGui::Text("Camera Info");
                ImGui::Separator();

                ImGui::Text("X    : %3.3f", current_camera->getPosition().x);
                ImGui::Text("Y    : %3.3f", current_camera->getPosition().y);
                ImGui::Text("Z    : %3.3f", current_camera->getPosition().z);
                ImGui::Text("Pitch: %3.3f", current_camera->getPitchDeg());
                ImGui::Text("Yaw  : %3.3f", current_camera->getHeadingDeg());
                ImGui::Text("Roll : %3.3f", current_camera->getRollDeg());

                if (ImGui::BeginPopupContextWindow())
                {
                    if (ImGui::MenuItem("Custom", NULL, location == -1)) location = -1;
                    if (ImGui::MenuItem("Center", NULL, location == -2)) location = -2;
                    if (ImGui::MenuItem("Top-left", NULL, location == 0)) location = 0;
                    if (ImGui::MenuItem("Top-right", NULL, location == 1)) location = 1;
                    if (ImGui::MenuItem("Bottom-left", NULL, location == 2)) location = 2;
                    if (ImGui::MenuItem("Bottom-right", NULL, location == 3)) location = 3;
                    if (display_info && ImGui::MenuItem("Close")) *display_info = false;
                    ImGui::EndPopup();
                }
            }
            ImGui::End();
        }
    }

    void display_crosshair_overlay() {
//printf("display_viewport_crosshairs 0000\n");
        if (display_crosshairs) {// Draw crosshairs at center of viewport

            // Center window
            ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
            ImGui::SetNextWindowSize({ vw_cross_hair_overlay.view_dim.x,vw_cross_hair_overlay.view_dim.y });

            if (ImGui::Begin("###ch", &display_crosshairs, vw_cross_hair_overlay.window_flags)) {
//printf("display_viewport_crosshairs 3333 %f  : %f \n",p1.x,p2.x);
                ImDrawList* draw_list = ImGui::GetWindowDrawList();

// afw_globalc::set_current_ImGui_DrawList(draw_list);

                ImVec2 p = ImGui::GetWindowPos();

                vw_cross_hair_overlay.define_crosshair_line();

                ImVec2 p1 = { p.x + vw_cross_hair_overlay.p1.x,p.y + vw_cross_hair_overlay.p1.y };
                ImVec2 p2 = { p.x + vw_cross_hair_overlay.p2.x,p.y + vw_cross_hair_overlay.p2.y };
                ImVec2 p3 = { p.x + vw_cross_hair_overlay.p3.x,p.y + vw_cross_hair_overlay.p3.y };
                ImVec2 p4 = { p.x + vw_cross_hair_overlay.p4.x,p.y + vw_cross_hair_overlay.p4.y };

                draw_list->AddLine(p1, p2, vw_cross_hair_overlay.cross_hair_color, 1.0f);
                draw_list->AddLine(p3, p4, vw_cross_hair_overlay.cross_hair_color, 1.0f);

                ImGui::End();
            }
        }
    }

    void display_gimbal_overlay() {
        if (display_gimbal) {// Draw crosshairs at center of viewport
            const ImGuiViewport* viewport = ImGui::GetMainViewport();
            ImVec2 work_pos = viewport->WorkPos; // Use work area to avoid menu-bar/task-bar, if any!
            ImVec2 work_size = viewport->WorkSize;
            ImVec2 window_pos, window_pos_pivot;
            window_pos.x = work_pos.x + work_size.x / 2.0f + 95.0f;
            window_pos.y = work_pos.y + work_size.y - 25.0f;
            window_pos_pivot.x = 1.0f;
            window_pos_pivot.y = 1.0f;
            ImGui::SetNextWindowPos(window_pos, ImGuiCond_Always, window_pos_pivot);
            ImGui::SetNextWindowSize({ 180.0f,195.0f });

            ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoSavedSettings
                | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove;

            // To get the orientation of a directional axis displayed pointing in the direction of the world axis using
            // imGuIZMOquat need to take the negative qanternion x y z values of the camera orientation. Because imGuIZMOquat
            // some strange reason gets the forward direction of the subject object such as a camera from the quaternion of 
            // it using foward qanternion = (w,x,y,z), need to also mimic this in defining the qanternion to pass to ImGui::gizmo3D
            glm::quat cquat = current_camera->getOrientationQuat();
            qRot = quat(cquat.w, -cquat.x, -cquat.y, -cquat.z);

            ImGui::SetNextWindowBgAlpha(0.0f); // Transparent background ImGui::gizmo3D overrides this and edited line 576 of imGuIZMOquat.cpp to get rid of it
            if (ImGui::Begin("###gimbal", &display_gimbal, window_flags)) {
                ImGui::gizmo3D("##gizmo1", qRot, IMGUIZMO_DEF_SIZE * 2.0f, imguiGizmo::mode3Axes | imguiGizmo::cubeAtOrigin | imguiGizmo::modeFullAxes);
                ImGui::End();
            }
        }
    }

    void close() override {
        oglfw_ImGui.ImGui_end();

        if (glfw_window) glfw_window->close();
        glfwTerminate();
    }


    gflw_event_struct_type gflw_event;

    glm::vec4 background_color = { 0.0f,0.0f,0.0f,1.0f };

    bool display_grid        = true;
    bool display_info        = true;
    bool display_gimbal      = true;
    bool display_crosshairs  = true;

protected:
    vw_cross_hair_overlay_struct vw_cross_hair_overlay;
    oglfw_camera_base_class      *current_camera = nullptr;
    // For imGuIZMO, declare static or global variable or member class quaternion
    quat qRot = quat(1.f, 0.f, 0.f, 0.f);

private:
    glfw_openGL_window_class* glfw_window = nullptr;

    oglFW_ImGui_GLFW_class oglfw_ImGui;

    afw_Logger_class* logger = nullptr;

    // UI components
    log_panel_class* log_panel = nullptr;

    vwfw_scene_editor_class vwfw_scene_editor;


    vwfw_glsl_editor_class vwfw_glsl_editor;
    hcp_voxel_shader_code_editor_widget_class vwfw_shader_code_editor;

    vwfw_int_shader_variable *int_shader_var_test = nullptr;

    hcp_voxel_generation_widget_class hcp_voxel_generation_widget;

    hcp_voxel_object_class hcp_voxel_object;
};

int main() {
    app_main_class* app = new app_main_class;

    app->run();

    exit(0);

}