#pragma once

#include "hcp_voxel_random_generator_widget.h"
#include "hcp_voxel_cart_to_voxel_generation_widget.h"
#include "hcp_voxel_compute_shader_generator_widget.h"

//#include "../Functions/hcp_voxel_basic_functions.h" // Included with hcp_voxel_ecports.h
#include "../Functions/hcp_voxel_exports.h"

class hcp_voxel_generation_widget_class {
public:
    hcp_voxel_generation_widget_class() {}
    ~hcp_voxel_generation_widget_class() {}

    std::string object_name = "object";

    bool update_geometry_data = false;
    int generation_method = 0;
    bool generation_method_changed = false;
    hcp_voxel_object_data_class *hcp_voxel_object_data = nullptr;

    void display_ui() {
        float x_pos = 10.0f, y_pos = 5.0f;

        text("HCP Voxel Generation", x_pos + 80, y_pos);

        y_pos += 30;
        text("Generation Method", x_pos + 100, y_pos);
        y_pos += 25;
        text("Compute Shader  Random Distribution   Mesh ", x_pos + 20, y_pos);
        y_pos += 25;

        ImGui::SetCursorPosX(x_pos + 60);
        ImGui::SetCursorPosY(y_pos);
        if(ImGui::RadioButton("###hcpg0", &generation_method, 0)){ generation_method_changed = true; }
        ImGui::SetCursorPosX(x_pos + 190);
        ImGui::SetCursorPosY(y_pos);
        if(ImGui::RadioButton("###hcpg1", &generation_method, 1)) { generation_method_changed = true; }
        ImGui::SetCursorPosX(x_pos + 290);
        ImGui::SetCursorPosY(y_pos);
        if(ImGui::RadioButton("###hcpg2", &generation_method, 2)) { generation_method_changed = true; }

        ImGui::Separator();
        y_pos += 40;

        if (ex_button(ICON_FA_GENDERLESS " Define Surface Points###hvdsp", x_pos + 90, y_pos, 170, 20))//ICON_FA_CIRCLE ICON_FA_CIRCLE_O ICON_FA_CIRCLE_THIN
        { define_surface_points(); }

        ImGui::Separator();
        y_pos += 30;

        text(ICON_FA_UPLOAD " Export As PLY File", x_pos + 100, y_pos);
        y_pos += 25;

        if (ex_button("Points Cloud###hvdepc", x_pos, y_pos, 100, 20)){
            export_point_cloud();
        }

        if (ex_button("Points Surface###hvdeps", x_pos+120, y_pos, 110, 20)) {
            export_point_surface();
        }

        if (ex_button("Face Surface###hvdefs", x_pos+250, y_pos,100, 20)) {
            export_face_surface();
        }

        ImGui::Separator();
        y_pos += 40;
        switch (generation_method) {
            case 0: { hcp_voxel_compute_shader_editor.display_ui(update_geometry_data,x_pos,y_pos); break; }
            case 1: { hcp_voxel_random_generator_widget.display_ui(update_geometry_data,x_pos, y_pos); break; }
            case 2: { cart_to_voxel_widget.display_ui(update_geometry_data,x_pos, y_pos);  break; }
        }

    }

    cart_to_voxel_widget_class cart_to_voxel_widget;
    hcp_voxel_compute_shader_editor_class hcp_voxel_compute_shader_editor;
    hcp_voxel_random_generator_widget_class hcp_voxel_random_generator_widget;

private:
    
    voxel_basic_functions_class voxel_basic_functions;
    export_voxel_geometry_class export_voxel_geometry;

    void define_surface_points(){
//printf("hcp_voxel_generation_widget_class : define_surface_points 000 %i\n", update_geometry_data);
        voxel_basic_functions.create_voxel_center_point_data(update_geometry_data,hcp_voxel_object_data);
//printf("hcp_voxel_generation_widget_class : define_surface_points 111 %i\n", update_geometry_data);
    }

    void export_point_cloud() {
        export_voxel_geometry.export_voxel_center_points_ply(hcp_voxel_object_data, object_name);
    }

    void export_point_surface() {
        export_voxel_geometry.export_voxel_point_surface_data(hcp_voxel_object_data, object_name);
    }

    void export_face_surface() {
        export_voxel_geometry.export_voxel_surface_faces_data_ply(hcp_voxel_object_data, object_name);
    }
};

