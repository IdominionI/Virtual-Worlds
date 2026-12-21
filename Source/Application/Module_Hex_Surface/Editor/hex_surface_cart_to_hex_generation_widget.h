#pragma once
#include <filesystem>

#include <glm/glm.hpp>

#include <FrameWork/AFW/Common/afw_definitions.h>

#include <FrameWork/AFW/ImGUI/ImGuiEx/imgui_widgets.h> // This is needed here or get compilation error with ImGui_Custom.h Input_Filters
													   // static definitions when "../Object/hex_surface_data_storage.h" is included !!!!

#include "../Object/hex_surface_data_storage.h"

//#include <Source/VW/Editor/Main_Window/Panels/log_panel.h>

#include <FrameWork/VWFW/Core/vwfw_import_export.h>

struct cart_to_hex_surface_generator_parameters_struct_type {
	//std::string ply_file_pathname = "";
	std::filesystem::path ply_file_pathname = "";
	std::string ply_file_name = "...";

	int random_type = 0;// ????

	float	 x_start = -1.0f, x_end = 1.0f;
	float	 y_start = -1.0f, y_end = 1.0f;
	//float	 z_start = -1.0f, z_end = 1.0f;

	//int generation_type = 1;// ????

	//int number_of_points = 1000;

	float ctov_scale = 10.0f; // testing only

	float hex_size = 1.0f;

	int min_data_value = 1, max_data_value = 100;
};

//class voxel_hcp_object_class;
class cart_to_hex_surface_widget_class {
public:
	//log_panel_class* log_panel = NULL;

	float voxel_scale_value = 1.0f;

	id_type                 current_selected_entity_id = -1;  // entity id of the selected entity to display/modify

	hex_surface_object_data_class* hex_surface_object_data = nullptr;

	void display_ui(bool &update_geometry_data, float x_pos = 10.0f, float y_pos = 40.0f);
	void define_cartesian_data();
	void import_ply_file_to_cartesian_array();
	void define_default_hex_surface_limits();
	void define_generation_parameters();
	void cartesian_to_hex_surface(bool &update_geometry_data, bool notification = true);
	void execute_hex_surface_function(bool notification = true);

	bool save_cart_to_hex_surface_generation_parameters();
	void export_cart_to_hex_surface_data(std::fstream& stream);
	bool load_cart_to_hex_surface_generation_parameters();
	bool import_cart_to_hex_surface_data(std::vector<std::string>& lines, int& line_number);

	void animation_action(bool& update_geometry_data, int animation_frame, int animation_time);

	cart_to_hex_surface_generator_parameters_struct_type cart_to_hex_surface_generator_parameters;

private:
	float ctov_scale = 10.0f;

	int number_of_points = 1000;

	int random_type = 0;
	int generation_type = 1;

	//struct Funcs { static bool ItemGetter(void* data, int n, const char** out_str) { *out_str = ((const char**)data)[n]; return true; } };

	string_type   ply_file_pathname = "";
	string_type   ply_file_name = "...";

	float min_x = -10.0f, max_x = 10.0f;
	float min_y = -10.0f, max_y = 10.0f;
	float min_z = -10.0f, max_z = 10.0f;

	float voxel_size = 1.0f;
	float min_vscale = 0.001f, max_vscale = 1.000f;

	int min_data_value = 1, max_data_value = 100;

	// #########################################################

	struct cartesian_point_data_struct_type {
		float min_x = 0.0f, max_x = 0.0f;
		float min_y = 0.0f, max_y = 0.0f;
		float min_z = 0.0f, max_z = 0.0f;

		std::vector<glm::vec3> coordinates;

		void add_coordinate(glm::vec3 coordinate) {
			if (coordinate.x < min_x) min_x = coordinate.x;
			if (coordinate.x > max_x) max_x = coordinate.x;
			if (coordinate.y < min_y) min_y = coordinate.y;
			if (coordinate.y > max_y) max_y = coordinate.y;
			if (coordinate.z < min_z) min_z = coordinate.z;
			if (coordinate.z > max_z) max_z = coordinate.z;

			coordinates.push_back(coordinate);
		}

		void reset() {
			coordinates.clear();
			coordinates.shrink_to_fit();
			min_x = 0.0f; max_x = 0.0f;
			min_y = 0.0f; max_y = 0.0f;
			min_z = 0.0f; max_z = 0.0f;
		}
	};

	cartesian_point_data_struct_type cartesian_point_data;

	void get_ply_file();
	bool import_file(const std::string& filepath);
	vwfw_import_export_class vwfw_import_export;
};