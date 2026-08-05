#define NOMINMAX // Need this to placed here to overcome microsoft min max intereference with std::min std::max

// ########### CRTICAL : ##############
// ### The following includes need to be present in the
// ### order given or can experience glew gl.h defined 
// ### before glew.h compile errors.

#include "VW/Editor/Interface/theme.h"
#include <FrameWork/AFW/Interface/IconsFontAwesome4.h>

#include <Framework/AFW/Application/afw_global.h>
#include <FrameWork/AFW/Application/afw_app_base.h>

#include <FrameWork/OGLFW/Application_OGLFW/oglfw_global.h>
#include <FrameWork/OGLFW/Window/glfw_ogl_window.h>
#include <FrameWork/OGLFW/imGui/oglfw_imgui_glfw.h>


#include <FrameWork/OGLFW/Render/ogfw_frame_buffer.h>
// -----------------------------------
#include "VW/Editor/Main_Window/Panels/log_panel.h"
#include "VW/Editor/Main_Window/Panels/parameter_panel.h"
#include "VW/Editor/Main_Window/Panels/node_editor_panel.h"
#include "VW/Editor/Main_Window/Panels/animation_timeline_panel.h"

#include "VW/Editor/Main_Window/overlay.h"

#include "thirdparty/ImGUI/ImGuizmo_quat/imGuIZMOquat.h"
#define IMGUIZMO_USE_ONLY_ROT
//---------------------------

#include <FrameWork/OGLFW/Scene/oglfw_scene_entities_manager.h>
#include <FrameWork/OGLFW/Scene/oglfw_scene.h>

#include <Source/VW/Modules/Module_plane/Object/plane_object.h>
#include <Source/VW/Modules/Module_cube/Object/cube_object.h>

//-------------------------------

#include <FrameWork/OGLFW/Scene/oglfw_reference_grid_glsl.h>
#include <FrameWork/OGLFW/Objects/oglfw_reference_grid.h>

#include "VW/Common/vw_application_parameters.h" // +++++++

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
        afw_globalc::set_current_logger(logger);
    }

    void setup() override {
        define_logger();

        //globalc::get_current_logger()->log(LogLevel::INFO,"logger 1 works");
        //afw_Logger_class *logg = globalc::get_current_logger();
        //logg->log(LogLevel::INFO, "logger 2 works");

        glfw_window = create_glfw_window();
        if (!glfw_window) {
            afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "Unable to initialize/create OpenGL GLFW! : Application Aborted");
            exit(0);
        }

        // If have multiple windows decide on and change window activity here
        glfw_window->active = true;
        active_window = glfw_window;

        //initialise imgui
        oglfw_ImGui.ImGui_init(glfw_window->get_window_ptr());

        log_panel = new log_panel_class();
        if (log_panel == NULL) {
            afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "No Applicaton Logger Defined : Cannot perform application");
            return;
        }

        vw_scene = new vw_scene_class;
        scene_manager = &vw_scene->scene_entities_manager;

        // ---- Define GUI parameter panel interface -------------  
        parameter_panel.log_panel = log_panel;
        parameter_panel.scene_manager = scene_manager;

        // ############### YET TO BE IMPLEMENTED #######################
        parameter_panel.viewport_properties_widget.display_camera_info = &display_info;
        parameter_panel.viewport_properties_widget.display_gimbal      = &display_gimbal;
        parameter_panel.viewport_properties_widget.display_crosshairs  = &display_crosshairs;

        parameter_panel.viewport_properties_widget.xhair_color_viewport = &vw_cross_hair_overlay.cross_hair_color;
        parameter_panel.viewport_properties_widget.background_color = &background_color;

        // ++++++++++++++++++++++++++++++++++
        vw_scene->scene_settings.lighting_dir_vector  = parameter_panel.global_light_parameters_widget.lighting_dir_vector;
        vw_scene->scene_settings.global_ambient_color = parameter_panel.global_light_parameters_widget.light_color;
        vw_scene->scene_settings.intensity            = parameter_panel.global_light_parameters_widget.intensity;

        // ++++++++++++++
        // Define a global pointer to the time line tracks widget whch is part of the timeline widget
        // that can be referenced by any object to perform animations with 
        timeline_class* animation_tracks = dynamic_cast<timeline_class*> (&animation_timeline_panel);
        animation_timeline_tracks_widget = &animation_tracks->timeline_tracks_widget;
        // ++++++++++++++

        scene_node_editor = new scene_node_editor_class;
        node_editor_panel.log_panel = log_panel;
        node_editor_panel.vw_scene = vw_scene; // May need to crete this as a new vw_scene_class

        scene_node_editors.push_back(scene_node_editor);


        // !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
        // default Openframeworks requires at least one light to be defined otherwise app will crash
        // This is fine as need a global light anyway to display image and for shaders to use.
        // Not using Openframeworks so may not need this initialisation

        if (!scene_manager->scene_lights.define_global_light()) {
            // Yet anbother stupid compilor error in getting LogLevel::ERROR from an enum class definition mixed up with 
            // an ERROR definition defined in wingdi.h. Unbelievable.!!!!
            //afw_globalc::get_current_logger()->log(LogLevel::ERROR, "setup here : !scene_lights_manager.define_global_light()");
            afw_globalc::get_current_logger()->log(LogLevel::INFO, "ERROR :: Cannot define an initial global light in the scene");

        }
        //else {
        //    parameter_panel.global_light_parameters_widget.global_light = scene_manager->scene_lights.scene_global_light;
        //}
        // ############################################################
        // ++++++++++++++++++++++++++++++++++++++++++++++++++++

        current_camera = scene_manager->scene_cameras.selected_camera;
        current_camera->initialise();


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

        vw_cross_hair_overlay.define_crosshair_line();
       
        //reference_grid = new oglfw_ref_grid_class;
        //parameter_panel.viewport_properties_widget.reference_grid = reference_grid;
    }

    void run_loop() override {
         glEnable(GL_DEPTH_TEST);

        plane_object.vw_scene = vw_scene;
        if (!plane_object.create_scene_plane_object()) {
            afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "run_loop :Plane object could not be created. !!!!");
           // exit(0);
        } else
             afw_globalc::get_current_logger()->log(LogLevel::INFO, "run_loop :Plane object created. ????? !!!!");

        cube_object.vw_scene = vw_scene;
        if (!cube_object.create_scene_cube_object()) {
            afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "run_loop :Cubee object could not be created. !!!!");
            // exit(0);
        }
        else
            afw_globalc::get_current_logger()->log(LogLevel::INFO, "run_loop :Cubee object created. ????? !!!!");

        reference_grid_glsl.vw_scene = vw_scene;
        if (!reference_grid_glsl.create_scene_ref_grid_object()) {
            afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "run_loop :Reference grid object could not be created. !!!!");
            // exit(0);
        }
        else {
            afw_globalc::get_current_logger()->log(LogLevel::INFO, "run_loop :Reference grid object created. ????? !!!!");
            parameter_panel.viewport_properties_widget.reference_grid = reference_grid_glsl.ref_grid;
        }

        //following for testing 
        current_camera->setPosition({0.0f,0.0f,10.0f});
        current_camera->set_movement_rate(0.1f);
        current_camera->set_rotation_rate(1.0f);
        current_camera->setRotationSensitivity(0.15f, 0.15f, 0.15f);
       //current_camera->orbital_rotation  = false;
        glm::quat q = current_camera->getGlobalOrientation();
        qRot = { q.x,q.y,q.z,q.w };

        double t0 = glfwGetTime();
//printf("run_loop() program %i", shader.mProgram);

        glfw_window->inititialise_window_frame_buffer();

        gflw_event.glfw_key_event    = glfw_window->glfw_key_event;
        gflw_event.glfw_mouse_event  = glfw_window->glfw_mouse_event;
        //gflw_event.glfw_mouse_event->enable_mouse_button_repeat(glfw_window->get_window_ptr());

        gflw_event.glfw_cursor_event = glfw_window->glfw_cursor_event;

        while (!glfwWindowShouldClose(glfw_window->get_window_ptr()))
        {
//printf("here\n");

            // IO
            glfw_window->poll_events();

            ///Process user input, in this case if the user presses the 'esc' key
            ///to close the application
            gflw_event.glfw_key_event    = glfw_window->glfw_key_event;
            gflw_event.glfw_mouse_event  = glfw_window->glfw_mouse_event;
            gflw_event.glfw_cursor_event = glfw_window->glfw_cursor_event;
            current_camera->processInput(glfw_window->get_window_ptr(), gflw_event);
            //current_camera->processInput(glfw_window->get_window_ptr(), gflw_event);
           
            oglfw_globalc::set_current_selected_camera(current_camera);
            //globalc::set_current_mouseXY({ mouseX,mouseY }); // ++++++++

            ++frame;
            double t1 = glfwGetTime();
            //const double dt = t1 - t0;
            dt = t1 - t0;
            t0 = t1;

            // Update any changes to the window framebuffer to be used in rendering the scene
            // Code here in its raw form rather than as a function in class glfw_ogl_window so as to compare
            // with any opengl or glfw code that may be referenced as an example or modification
            glfwGetFramebufferSize(glfw_window->get_window_ptr(), &glfw_window->window_w, &glfw_window->window_h);
            glViewport(0, 0, glfw_window->window_w, glfw_window->window_h);

            // +++++++
            //current_camera->set_glfw_Window(glfw_window->get_window_ptr());
            current_camera->set_glfw_Window(glfw_window);
            current_camera->view_port.width  = glfw_window->window_w;
            current_camera->view_port.height = glfw_window->window_h;
            current_camera->view_port.x_pos  = 0;
            current_camera->view_port.y_pos  = 0;


            // +++++++

           // glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClearColor(background_color.r, background_color.g, background_color.b, background_color.a );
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


            if (window_is_resized(active_window)) {
                active_window->perform_window_resize_action();
            }

            if (window_is_moved(active_window)) {
                active_window->perform_window_move_action();
            }

            if (window_focused(glfw_window)) {
                //printf("run loop window_focused\n");
                //active_window = glfw_window;
                glfw_window->window_active = true;
            } else
                glfw_window->window_active = false;

            //if (window_maximized(glfw_window)) {
            //    printf("run loop window_maximized %i\n",glfw_window->glfw_window_event->window_maximized);
            //}

            oglfw_ImGui.ImGui_pre_render();

            // Define a child window of current main render window to display 3D graphics that modules and
            // functions can reference to draw ImGui drawing and text to. This window must be at all times
            // within the main render window or window draw list will not be defined to draw graphics and 
            // text to. It is the small blank ImGui window with no title or display.
            // Need to define an ImGui begin("###unique id") end otherwise will not work
            bool draw_winbdow_displayed = true;
            // alternate following comment out to enable/disable movement of drawing window 
            //ImGui::Begin("###sdl", &draw_winbdow_displayed, ImGuiWindowFlags_NoDecoration);
            ImGui::Begin("###sdl", &draw_winbdow_displayed, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove);
            afw_globalc::set_current_ImGui_DrawList(ImGui::GetWindowDrawList());// +++++++
            ImGui::End();

            display_crosshair_overlay();
            display_camera_info_overlay(&display_info);
            display_gimbal_overlay();

            //++++ Needed for voxel editing +++++
            ImVec2 mouse_pos = ImGui::GetMousePos();
            oglfw_globalc::set_current_mouseXY({mouse_pos.x,mouse_pos.y});
            //++++

            //reference_grid->camera_loc = current_camera->getPosition();
            //reference_grid->display_grid();

            draw_UI();// This must be placed before glfwSwapBuffers
            
            //oglfw_frame_buffer.bind_framebuffer();
            render_scene();
            //oglfw_frame_buffer.unbind_framebuffer();

            oglfw_ImGui.ImGui_post_render(glfw_window);

            glfwSwapBuffers(glfw_window->get_window_ptr());// THis must be presentc
        }

     }

     void render_scene() {
        vw_scene->scene_settings.lighting_dir_vector  = parameter_panel.global_light_parameters_widget.lighting_dir_vector;
        vw_scene->scene_settings.global_ambient_color = parameter_panel.global_light_parameters_widget.light_color;
        vw_scene->scene_settings.intensity            = parameter_panel.global_light_parameters_widget.intensity;

        vw_scene->render_scene();

     }

    void draw_UI() {
        // Define interface style parameters each render pass so as
        // to be able to change interface style or style components
        tron_style();

        
        ImGui::Begin("Statistics");// A ImGui main UI containner window to hold all other UI panels 
        // This code left in as a temp unitil no longer needed
        if (ImGui::BeginTable("##statistics_table", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
            ImGui::TableNextColumn();
            ImGui::Text("Frame");
            ImGui::TableNextColumn();
            //ImGui::Text("%" PRIu64, frame);
            ImGui::Text("%i", frame);

            ImGui::TableNextColumn();
            ImGui::Text("Delta Time");
            ImGui::TableNextColumn();
            ImGui::Text("%.8lf sec", dt);

            ImGui::EndTable();
        }
        ImGui::End();

        //// Log panel to display application logging messages and shader code compile error messages
        log_panel->display_application_log();
        log_panel->display_code_log();

        parameter_panel.camera_poperties_widget.camera = current_camera;// move to update

//std::cout << "before parameter_panel.show();" << std::endl;
        parameter_panel.show();
//std::cout << "before  node_editor_panel.show();" << std::endl;
        node_editor_panel.show();// +++++++
//std::cout << "before  animation_timeline_panel.show()" << std::endl;
        animation_timeline_panel.show();
//std::cout << "after  animation_timeline_panel.show()" << std::endl;

        // Following uncommented when investigating ImGui widget examples
        ImGui::Begin;
        bool show_demo_window = true;
        ImGui::ShowDemoWindow(&show_demo_window);
        ImGui::End;
        // ----------------------------------
        ImGui::Render();

    }

    //#####################################

    void DrawEditor() {

    }

    void display_camera_info_overlay(bool * display_info){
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
             window_pos.x = work_pos.x + work_size.x/2.0f+95.0f;
             window_pos.y = work_pos.y + work_size.y - 25.0f;
             window_pos_pivot.x = 1.0f ;
             window_pos_pivot.y = 1.0f ;
             ImGui::SetNextWindowPos(window_pos, ImGuiCond_Always, window_pos_pivot);
             ImGui::SetNextWindowSize({ 180.0f,195.0f });

             ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoSavedSettings
                                             | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove;

             // To get the orientation of a directional axis displayed pointing in the direction of the world axis using
             // imGuIZMOquat need to take the negative qanternion x y z values of the camera orientation. Because imGuIZMOquat
             // some strange reason gets the forward direction of the subject object such as a camera from the quaternion of 
             // it using foward qanternion = (w,x,y,z), need to also mimic this in defining the qanternion to pass to ImGui::gizmo3D
             glm::quat cquat = current_camera->getOrientationQuat();
             qRot = quat(cquat.w,-cquat.x, -cquat.y, -cquat.z);

             ImGui::SetNextWindowBgAlpha(0.0f); // Transparent background ImGui::gizmo3D overrides this and edited line 576 of imGuIZMOquat.cpp to get rid of it
             if (ImGui::Begin("###gimbal", &display_gimbal, window_flags)) {
                 ImGui::gizmo3D("##gizmo1", qRot , IMGUIZMO_DEF_SIZE * 2.0f, imguiGizmo::mode3Axes | imguiGizmo::cubeAtOrigin | imguiGizmo::modeFullAxes);
                 ImGui::End();
             }
         }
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
    bool window_is_moved(glfw_window_base_class* glfw_window) {
        return glfw_window->is_window_moved();
    }

    bool window_is_resized(glfw_window_base_class* glfw_window) {
        return glfw_window->is_window_resized();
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

        oglfw_ImGui.ImGui_end();

        if (glfw_window) glfw_window->close();
        glfwTerminate();


    }

protected:
    glfw_openGL_window_class *glfw_window   = nullptr;
    glfw_openGL_window_class *active_window = nullptr;

    vw_cross_hair_overlay_struct vw_cross_hair_overlay;

    // For imGuIZMO, declare static or global variable or member class quaternion
    quat qRot = quat(1.f, 0.f, 0.f, 0.f);

    gflw_event_struct_type gflw_event;

    std::uint64_t frame = 0;
    double dt = 0.0f;

    bool display_grid        = true;
    bool display_info        = true;
    bool display_gimbal      = true;
    bool display_crosshairs  = true;

    glm::vec4 background_color = { 0.0f,0.0f,0.0f,1.0f };

private:
    afw_Logger_class *logger = nullptr;

    oglFW_ImGui_GLFW_class oglfw_ImGui;

    oglfw_frame_buffer_class oglfw_frame_buffer;

    // scene components vvvvvvvvvv
    vw_scene_class               *vw_scene       = nullptr;
    scene_entities_manager_class *scene_manager  = nullptr;
    oglfw_camera_base_class      *current_camera = nullptr;

    plane_object_class plane_object;
    cube_object_class  cube_object;

    reference_grid_glsl_class reference_grid_glsl;
    // ^^^^^^^^^^^^^^^^^^ 
    // UI components
    log_panel_class                  *log_panel = nullptr;
    parameter_panel_class             parameter_panel;
    node_editor_panel_class         node_editor_panel;
    animation_timeline_panel_class  animation_timeline_panel;
    scene_node_editor_class        *scene_node_editor;


};


int main() {
    app_test_class* app = new app_test_class;


    app->run();

    exit(0);
}


//ImGuiWindowFlags_None                   = 0,
//ImGuiWindowFlags_NoTitleBar             = 1 << 0,   // Disable title-bar
//ImGuiWindowFlags_NoResize               = 1 << 1,   // Disable user resizing with the lower-right grip
//ImGuiWindowFlags_NoMove                 = 1 << 2,   // Disable user moving the window
//ImGuiWindowFlags_NoScrollbar            = 1 << 3,   // Disable scrollbars (window can still scroll with mouse or programmatically)
//ImGuiWindowFlags_NoScrollWithMouse      = 1 << 4,   // Disable user vertically scrolling with mouse wheel. On child window, mouse wheel will be forwarded to the parent unless NoScrollbar is also set.
//ImGuiWindowFlags_NoCollapse             = 1 << 5,   // Disable user collapsing window by double-clicking on it. Also referred to as Window Menu Button (e.g. within a docking node).
//ImGuiWindowFlags_AlwaysAutoResize       = 1 << 6,   // Resize every window to its content every frame
//ImGuiWindowFlags_NoBackground           = 1 << 7,   // Disable drawing background color (WindowBg, etc.) and outside border. Similar as using SetNextWindowBgAlpha(0.0f).
//ImGuiWindowFlags_NoSavedSettings        = 1 << 8,   // Never load/save settings in .ini file
//ImGuiWindowFlags_NoMouseInputs          = 1 << 9,   // Disable catching mouse, hovering test with pass through.
//ImGuiWindowFlags_MenuBar                = 1 << 10,  // Has a menu-bar
//ImGuiWindowFlags_HorizontalScrollbar    = 1 << 11,  // Allow horizontal scrollbar to appear (off by default). You may use SetNextWindowContentSize(ImVec2(width,0.0f)); prior to calling Begin() to specify width. Read code in imgui_demo in the "Horizontal Scrolling" section.
//ImGuiWindowFlags_NoFocusOnAppearing     = 1 << 12,  // Disable taking focus when transitioning from hidden to visible state
//ImGuiWindowFlags_NoBringToFrontOnFocus  = 1 << 13,  // Disable bringing window to front when taking focus (e.g. clicking on it or programmatically giving it focus)
//ImGuiWindowFlags_AlwaysVerticalScrollbar= 1 << 14,  // Always show vertical scrollbar (even if ContentSize.y < Size.y)
//ImGuiWindowFlags_AlwaysHorizontalScrollbar=1<< 15,  // Always show horizontal scrollbar (even if ContentSize.x < Size.x)
//ImGuiWindowFlags_NoNavInputs            = 1 << 16,  // No keyboard/gamepad navigation within the window
//ImGuiWindowFlags_NoNavFocus             = 1 << 17,  // No focusing toward this window with keyboard/gamepad navigation (e.g. skipped by CTRL+TAB)
//ImGuiWindowFlags_UnsavedDocument        = 1 << 18,  // Display a dot next to the title. When used in a tab/docking context, tab is selected when clicking the X + closure is not assumed (will wait for user to stop submitting the tab). Otherwise closure is assumed when pressing the X, so if you keep submitting the tab may reappear at end of tab bar.
//ImGuiWindowFlags_NoDocking              = 1 << 19,  // Disable docking of this window
//ImGuiWindowFlags_NoNav                  = ImGuiWindowFlags_NoNavInputs | ImGuiWindowFlags_NoNavFocus,
//ImGuiWindowFlags_NoDecoration           = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse,
//ImGuiWindowFlags_NoInputs               = ImGuiWindowFlags_NoMouseInputs | ImGuiWindowFlags_NoNavInputs | ImGuiWindowFlags_NoNavFocus,

