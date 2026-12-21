#pragma once

#include <FrameWork/VWFW/Component/vwfw_component.h>
#include "../Editor/hcp_voxel_shader_code_editor_widget.h"

#define COMPONENT_DATA_TYPE_ID_HCP_VOXEL_SHADER 520
#define COMPONENT_ENTITY_TYPE_ID_HCP_VOXEL_SHADER 1020

//#define DEFAULT_POINT_VERTEX_SHADER_FILE_PATHNAME "VWAssets/data/Assets/Shaders/Default/Voxel/default_gen_TRD_VS.glsl"
//#define DEFAULT_POINT_PIXEL_SHADER_FILE_PATHNAME "VWAssets/data/Assets/Shaders/Default/Voxel/default_gen_TRD_FS.glsl"
//
//#define DEFAULT_GEOMETRY_VERTEX_SHADER_FILE_PATHNAME "VWAssets/data/Assets/Shaders/Default/Voxel/default_gen_TRD_VS.glsl"
//#define DEFAULT_GEOMETRY_GEOMETRY_SHADER_FILE_PATHNAME "VWAssets/data/Assets/Shaders/Default/Voxel/default_gen_TRD_GS.glsl"
//#define DEFAULT_GEOMETRY_PIXEL_SHADER_FILE_PATHNAME "VWAssets/data/Assets/Shaders/Default/Voxel/default_gen_TRD_FS.glsl"

#define DEFAULT_POINT_VERTEX_SHADER_FILE_PATHNAME      "VWAssets/Examples/Shader/HCP_Voxel/hcp_voxel_point_TRD_VS.glsl"
#define DEFAULT_POINT_PIXEL_SHADER_FILE_PATHNAME       "VWAssets/Examples/Shader/HCP_Voxel/hcp_voxel_TRD_FS.glsl"

#define DEFAULT_GEOMETRY_VERTEX_SHADER_FILE_PATHNAME   "VWAssets/Examples/Shader/HCP_Voxel/hcp_voxel_TRD_VS.glsl"
#define DEFAULT_GEOMETRY_GEOMETRY_SHADER_FILE_PATHNAME "VWAssets/Examples/Shader/HCP_Voxel/hcp_voxel_TRD_GS_02.glsl"
#define DEFAULT_GEOMETRY_PIXEL_SHADER_FILE_PATHNAME    "VWAssets/Examples/Shader/HCP_Voxel/hcp_voxel_TRD_FS.glsl"

class hcp_voxel_shader_component_class :  public  hcp_voxel_shader_code_editor_widget_class {
public:
	hcp_voxel_shader_component_class() {}
	~hcp_voxel_shader_component_class() {}

	bool initialise_hcp_voxel_shader_component(hcp_voxel_object_data_class *_hcp_voxel_object_data) {
		if (!_hcp_voxel_object_data) {

			return false;
		}

		point_shader = new oglfw_shader_class;

		if (!point_shader) {

			return false;
		}

		geometry_shader = new oglfw_shader_class;

		if (!geometry_shader) {

			return false;
		}

		hcp_voxel_object_data = _hcp_voxel_object_data;

		return initialise_component();
	}

	bool initialise_component() override {
		component_data_type_id = COMPONENT_DATA_TYPE_ID_HCP_VOXEL_SHADER;
		component_entity_type  = COMPONENT_ENTITY_TYPE_ID_HCP_VOXEL_SHADER;

		name = "HCP Voxel Shader";
		description = "HCP Voxel Shader";

		shader_category = shader_category_type_enum::point_cloud;
		initialise();

		// Load default shader code files for point cloud rendering
		shader_category_manager_points.define_shader_file(shader_file_type_enum::vertex_shader, DEFAULT_POINT_VERTEX_SHADER_FILE_PATHNAME);
		shader_category_manager_points.define_shader_file(shader_file_type_enum::pixel_shader, DEFAULT_POINT_PIXEL_SHADER_FILE_PATHNAME);
		
		// Load default shader code files for geometry rendering
		shader_category_manager_geometry.define_shader_file(shader_file_type_enum::vertex_shader, DEFAULT_GEOMETRY_VERTEX_SHADER_FILE_PATHNAME);
		shader_category_manager_geometry.define_shader_file(shader_file_type_enum::geometry_shader, DEFAULT_GEOMETRY_GEOMETRY_SHADER_FILE_PATHNAME);
		shader_category_manager_geometry.define_shader_file(shader_file_type_enum::pixel_shader, DEFAULT_GEOMETRY_PIXEL_SHADER_FILE_PATHNAME);

		return true; 
	}

	bool display_component_ui() override {
		if (ImGui::CollapsingHeader(name.c_str())) {
			ImGui::BeginChild("hcpsch");
			display_ui();
			ImGui::EndChild();
		}
		return true;
	}

	void animation_action() override {
		perform_animation_action(animation_frame, animation_time);
	}

private:
};