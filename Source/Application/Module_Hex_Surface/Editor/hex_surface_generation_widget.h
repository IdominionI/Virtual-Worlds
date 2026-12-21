#pragma once

#include "hex_surface_random_generator_widget.h"
#include "hex_surface_cart_to_hex_generation_widget.h"
#include "hex_surface_compute_shader_generator_widget.h"

//#include "../Functions/hex_surface_basic_functions.h" // Included with hex_surface_ecports.h
#include "../Functions/hex_surface_exports.h"

class hex_surface_generation_widget_class {
public:
    hex_surface_generation_widget_class() {}
    ~hex_surface_generation_widget_class() {}

    std::string object_name = "object";

    bool update_geometry_data = false;
    hex_surface_object_data_class *hex_surface_object_data = nullptr;

    void display_ui() {
        float x_pos = 10.0f, y_pos = 5.0f;

        text("Hex suface Generation", x_pos + 80, y_pos);

        y_pos += 30;
        text("Generation Method", x_pos + 100, y_pos);
        y_pos += 25;
        text("Compute Shader  Random Distribution   Mesh ", x_pos + 20, y_pos);
        y_pos += 25;

        ImGui::SetCursorPosX(x_pos + 60);
        ImGui::SetCursorPosY(y_pos);
        ImGui::RadioButton("###hcpg0", &generation_method, 0);
        ImGui::SetCursorPosX(x_pos + 190);
        ImGui::SetCursorPosY(y_pos);
        ImGui::RadioButton("###hcpg1", &generation_method, 1);
        ImGui::SetCursorPosX(x_pos + 290);
        ImGui::SetCursorPosY(y_pos);
        ImGui::RadioButton("###hcpg2", &generation_method, 2);

        ImGui::Separator();
        y_pos += 40;

        //if (ex_button(ICON_FA_GENDERLESS " Define Surface Points###hvdsp", x_pos + 90, y_pos, 170, 20))//ICON_FA_CIRCLE ICON_FA_CIRCLE_O ICON_FA_CIRCLE_THIN
        //{ define_surface_points(); }

        //ImGui::Separator();
        //y_pos += 30;

        text(ICON_FA_UPLOAD " Export As PLY File", x_pos + 100, y_pos);
        y_pos += 25;

        if (ex_button("Points Surface###hvdeps", x_pos, y_pos, 110, 20)) {
            export_point_surface();
        }

        if (ex_button("Face Surface###hvdefs", x_pos+200, y_pos,100, 20)) {
            export_face_surface();
        }

        ImGui::Separator();
        y_pos += 40;
        switch (generation_method) {
            case 0: { hex_surface_compute_shader_editor.display_ui(update_geometry_data,x_pos,y_pos); break; }
            case 1: { hex_surface_random_generator_widget.display_ui(update_geometry_data,x_pos, y_pos); break; }
            case 2: { cart_to_voxel_widget.display_ui(update_geometry_data,x_pos, y_pos); break; }
        }

    }

    cart_to_hex_surface_widget_class          cart_to_voxel_widget;
    hex_surface_compute_shader_editor_class   hex_surface_compute_shader_editor;
    hex_surface_random_generator_widget_class hex_surface_random_generator_widget;

protected:
    int generation_method = 0;
private:
    voxel_basic_functions_class       hex_surface_basic_functions;
    export_hex_surface_geometry_class export_hex_geometry;

//    void define_surface_points(){
////printf("hex_surface_generation_widget_class : define_surface_points 000 %i\n", update_geometry_data);
//       hex_surface_basic_functions.create_voxel_center_point_data(update_geometry_data,hex_surface_object_data);
////printf("hex_surface_generation_widget_class : define_surface_points 111 %i\n", update_geometry_data);
//    }

    void export_point_surface() {
        export_hex_geometry.export_hex_surface_center_points_ply(hex_surface_object_data, object_name);
    }

    void export_face_surface() {
        export_hex_geometry.export_hex_surface_faces_ply(hex_surface_object_data, object_name);
    }
};

