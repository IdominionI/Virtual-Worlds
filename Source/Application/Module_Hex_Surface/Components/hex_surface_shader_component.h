#pragma once

#include <FrameWork/VWFW/Component/vwfw_component.h>
#include "../Editor/hex_surface_shader_code_editor_widget.h"

#define COMPONENT_DATA_TYPE_ID_HEX_SURFACE_SHADER 521
#define COMPONENT_ENTITY_TYPE_ID_HEX_SURFACE_SHADER 1021

//#define DEFAULT_POINT_VERTEX_SHADER_FILE_PATHNAME "VWAssets/data/Assets/Shaders/Default/Voxel/default_gen_TRD_VS.glsl"
//#define DEFAULT_POINT_PIXEL_SHADER_FILE_PATHNAME "VWAssets/data/Assets/Shaders/Default/Voxel/default_gen_TRD_FS.glsl"
//
//#define DEFAULT_GEOMETRY_VERTEX_SHADER_FILE_PATHNAME "VWAssets/data/Assets/Shaders/Default/Voxel/default_gen_TRD_VS.glsl"
//#define DEFAULT_GEOMETRY_GEOMETRY_SHADER_FILE_PATHNAME "VWAssets/data/Assets/Shaders/Default/Voxel/default_gen_TRD_GS.glsl"
//#define DEFAULT_GEOMETRY_PIXEL_SHADER_FILE_PATHNAME "VWAssets/data/Assets/Shaders/Default/Voxel/default_gen_TRD_FS.glsl"

#define DEFAULT_HEX_POINT_VERTEX_SHADER_FILE_PATHNAME      "VWAssets/Examples/Shader/Hex_Surface/hex_surface_HS_VS.glsl"
#define DEFAULT_HEX_POINT_PIXEL_SHADER_FILE_PATHNAME       "VWAssets/Examples/Shader/Hex_Surface/hex_surface_HS_FS.glsl"

#define DEFAULT_HEX_GEOMETRY_VERTEX_SHADER_FILE_PATHNAME   "VWAssets/Examples/Shader/Hex_Surface/hex_surface_geo_HS_VS.glsl"
#define DEFAULT_HEX_GEOMETRY_GEOMETRY_SHADER_FILE_PATHNAME "VWAssets/Examples/Shader/Hex_Surface/hex_surface_geo_HS_GS.glsl"
#define DEFAULT_HEX_GEOMETRY_PIXEL_SHADER_FILE_PATHNAME    "VWAssets/Examples/Shader/Hex_Surface/hex_surface_geo_HS_FS.glsl"

class hex_surface_shader_component_class :  public  hex_surface_shader_code_editor_widget_class {
public:
	hex_surface_shader_component_class() {}
	~hex_surface_shader_component_class() {}

	bool initialise_hex_surface_shader_component(hex_surface_object_data_class *_hex_surface_object_data) {
		if (!_hex_surface_object_data) {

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

		hex_surface_object_data = _hex_surface_object_data;

		return initialise_component();
	}

	bool initialise_component() override {
		component_data_type_id = COMPONENT_DATA_TYPE_ID_HEX_SURFACE_SHADER;
		component_entity_type  = COMPONENT_ENTITY_TYPE_ID_HEX_SURFACE_SHADER;

		name		= "Hex Surface Shader";
		description = "Hex Surface Shader";

		shader_category = shader_category_type_enum::point_cloud;
		initialise();

		// Load default shader code files for point cloud rendering
		shader_category_manager_points.define_shader_file(shader_file_type_enum::vertex_shader, DEFAULT_HEX_POINT_VERTEX_SHADER_FILE_PATHNAME);
		shader_category_manager_points.define_shader_file(shader_file_type_enum::pixel_shader,  DEFAULT_HEX_POINT_PIXEL_SHADER_FILE_PATHNAME);
		
		// Load default shader code files for geometry rendering
		shader_category_manager_geometry.define_shader_file(shader_file_type_enum::vertex_shader,   DEFAULT_HEX_GEOMETRY_VERTEX_SHADER_FILE_PATHNAME);
		shader_category_manager_geometry.define_shader_file(shader_file_type_enum::geometry_shader, DEFAULT_HEX_GEOMETRY_GEOMETRY_SHADER_FILE_PATHNAME);
		shader_category_manager_geometry.define_shader_file(shader_file_type_enum::pixel_shader,    DEFAULT_HEX_GEOMETRY_PIXEL_SHADER_FILE_PATHNAME);

		return true; 
	}

	bool display_component_ui() override {
		if (ImGui::CollapsingHeader(name.c_str())) {
			ImGui::BeginChild("hexsch");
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