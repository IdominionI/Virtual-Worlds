#pragma once

#include <string>
#include <vector>
#include <filesystem>

//#include "imgui.h"
#include <FrameWork/AFW/ImGUI/ImGuiEx/imgui_widgets.h>
#include <FrameWork/VWFW/Editor/vwfw_glsl_editor.h> // +++++

#define COMPUTE_GENERATOR_PARAMETERS_BLOCK_START "%<"
#define COMPUTE_GENERATOR_PARAMETERS_BLOCK_END   ">%"

/*
	Structures and definitions that define the parameters
	and variables used to generate a HCP voxel volume data
	and export/import the generation parameter data.
*/

struct hcp_voxel_generator_display_struct_type {
	float voxel_scale = 1000.0;
	float min_scale_value = 1.0, max_scale_value = 1000.0;
};

struct hcp_voxel_compute_generator_parameters_struct_type {
	std::filesystem::path  expression_file_pathname = "";
	std::string            expression_file_name = "...";

	float	 x_start = -1.0f, x_end = 1.0f;
	float	 y_start = -1.0f, y_end = 1.0f;
	float	 z_start = -1.0f, z_end = 1.0f;
	float	 resolution_step = 1.0f;
	float	 generation_threshold = 0.1f;
	float    time = 0.0f;// , c_time = 0.0f;
	int      frame = 0;

	int      invocation = 256;// this value may need to be changed to a maximum value

	//voxel_data_type 
	int	max_surface_value = 255, min_surface_value = 1;
};

struct hcp_voxel_generator_parameters_struct_type{
	hcp_voxel_generator_parameters_struct_type() {
		vwfw_glsl_editor = new vwfw_glsl_editor_class;
	}
	~hcp_voxel_generator_parameters_struct_type() {
		delete vwfw_glsl_editor;
	}

	std::filesystem::path  expression_file_pathname = "";
	std::string            expression_file_name = "...";

	float	 x_start = -1.0f, x_end = 1.0f;
	float	 y_start = -1.0f, y_end = 1.0f;
	float	 z_start = -1.0f, z_end = 1.0f;
	float	 resolution_step = 1.0f;
	float	 generation_threshold = 0.1f;
	float    time = 0.0f;// , c_time = 0.0f;
	int      frame = 0;

	int      invocation = 256;// this value may need to be changed to a maximum value

	//voxel_data_type 
	int	max_surface_value = 255, min_surface_value = 1;

	void display_ui(float &x_pos ,float &y_pos){
		const char* invocation_items[] = { "1", "32", "64", "128", "256", "512", "1024" };// This cannot be defined outside this function	

		text("Expression : ", x_pos, y_pos);
		if (ex_button(expression_file_name.c_str(), x_pos + 120, y_pos, 150, 20)) {
//printf("hcp_voxel_generator_parameters_struct_type : Expression button\n");// +++++
			display_shader_code_edit_dialogue = true;// +++++
			//get_expression_file();
		}

		y_pos += 25;
		text("Start             End", x_pos + 80, y_pos);

		x_pos = 20; y_pos += 20;

		text("X-axis", x_pos, y_pos);
		float_input("###gxstart", x_start, x_pos + 60, y_pos, 75.0f);
		float_input("###gxend", x_end, x_pos + 190.0f, y_pos, 75.0f);

		y_pos += 20;
		text("Y-axis", x_pos, y_pos);
		float_input("###gystart", y_start, x_pos + 60, y_pos, 75.0f);
		float_input("###gyend", y_end, x_pos + 190.0f, y_pos, 75.0f);

		y_pos += 20;
		text("Z-axis", x_pos, y_pos);
		float_input("###gzstart", z_start, x_pos + 60, y_pos, 75.0f);
		float_input("###gzend", z_end, x_pos + 190.0f, y_pos, 75.0f);

		y_pos += 30;
		text("Compute Invocation :", x_pos, y_pos);

		ImGui::SetCursorPosX(x_pos + 170);
		ImGui::SetCursorPosY(y_pos);
		ImGui::SetNextItemWidth(75);
		if (ImGui::Combo("###invocation", &invocation_item_id,  invocation_items, IM_ARRAYSIZE(invocation_items), IM_ARRAYSIZE(invocation_items))) {
			define_invocation_parameter();
		}

		y_pos += 30;
		text("Min\nSurface\nValue", x_pos, y_pos);
		integer_input("###gminsv", min_surface_value, x_pos + 80, y_pos + 15, 50.0f);

		text("Max\nSurface\nValue", x_pos + 150, y_pos);
		integer_input("###gmaxsv", max_surface_value, x_pos + 220, y_pos + 15, 50.0f);

		y_pos += 60;
		text("Resolution Step", x_pos + 30, y_pos);
		float_input("###gresstep", resolution_step, x_pos + 160, y_pos, 75.0f);

		y_pos += 25;
		text("Threshold", x_pos + 30, y_pos);
		float_input("###gthres", generation_threshold, x_pos + 160, y_pos, 75.0f);

		if (display_shader_code_edit_dialogue) { display_ui_shader_code_edit_dialogue(); }// +++++
//printf("hcp_voxel_generator_parameters_struct_type : display_ui 8888\n");
		if (display_shader_code_editor) { if (!vwfw_glsl_editor->display_glsl_editor()) { display_shader_code_editor = false; } }// +++++
//printf("hcp_voxel_generator_parameters_struct_type : display_ui 9999\n");
	}


// +++++++++++++++
	bool display_ui_shader_code_edit_dialogue() {
//printf("hcp_voxel_generator_parameters_struct_type : display_ui_shader_code_edit_dialogue000\n");
		if (display_shader_code_edit_dialogue) {
			ImGui::OpenPopup("Shader Code");

			if (ImGui::BeginPopup("Shader Code"))
			{
				if (ImGui::MenuItem("Edit Shader File")) {
//printf("hcp_voxel_generator_parameters_struct_type: display_ui_shader_code_edit_dialogue :Edit Shader File %s\n", expression_file_pathname.string().c_str());
printf("hcp_voxel_generator_parameters_struct_type: display_ui_shader_code_edit_dialogue : 0000\n");
					if (vwfw_glsl_editor->load_file(expression_file_pathname)) {
printf("hcp_voxel_generator_parameters_struct_type : display_ui_shader_code_edit_dialogue 1111\n");
						vwfw_glsl_editor->initialise(shader_file_type_enum::compute_shader, expression_file_pathname.filename().string());
printf("hcp_voxel_generator_parameters_struct_type : display_ui_shader_code_edit_dialogue 2222\n");
						display_shader_code_editor = true;
printf("hcp_voxel_generator_parameters_struct_type : display_ui_shader_code_edit_dialogue 3333\n");
					}
					else {
//printf("hcp_voxel_generator_parameters_struct_type: display_ui_shader_code_edit_dialogue : Could not load file %s to Edit Shader File\n", glsl_shader_file_pathname.string().c_str());
					}
					display_shader_code_edit_dialogue = false;
				}

				if (ImGui::MenuItem("New Shader")) {
//printf("hcp_voxel_generator_parameters_struct_type: display_ui_shader_code_edit_dialogue :New Shader\n");
					if (display_shader_code_editor) {
						vwfw_glsl_editor->new_file();
					} else{
						vwfw_glsl_editor->initialise(shader_file_type_enum::compute_shader);
						display_shader_code_editor = true;
					}
				}

				if (ImGui::MenuItem("Import a Shader File")) {
//printf("hcp_voxel_generator_parameters_struct_type: display_ui_shader_code_edit_dialogue :Import a Shader File\n");
					get_expression_file();
					display_shader_code_edit_dialogue = false;
				}

				if (ImGui::MenuItem("Ignore")) {
//printf("hcp_voxel_generator_parameters_struct_type: display_ui_shader_code_edit_dialogue :Ignore\n");
					display_shader_code_edit_dialogue = false;
				}

				ImGui::EndPopup();
			}
		}

		return true;
	}
// +++++++++++++++

	bool get_expression_file() {
//printf("Expression file button clicked");// replace with get file pathname tool
		char const* patterns[] = { "*_EXPR.txt" };
		char const* file_pathname = vwDialogs::open_file(nullptr, patterns, 1);

		if (file_pathname == nullptr) {
//			vwDialogs::display_error_message("Get compute shader file", "ERROR :\n Could not open compute shader file\n" + std::string(file_pathname) + "\n");
			return false;
		}
//else
//	printf("expression_file_pathname != NULL %s \n", file_pathname);

		std::filesystem::path file_path = file_pathname;

		//std::string new_filename = vwDialogs::get_filename(file_pathname, "\\");
		std::string new_filename = file_path.stem().string();// File name without file extension

printf("hcp_voxel_generator_parameters_struct_type :: get_expression_file : %s \n", new_filename.c_str());

		if (new_filename.empty()) {
			return false;
		}

		//expression_file_name = vwDialogs::get_filename(file_pathname, "\\");
		expression_file_name = new_filename;


		std::filesystem::path relative_file_pathname = std::filesystem::relative(file_pathname);

		expression_file_pathname = relative_file_pathname.string();

		return true;
	}

	void define_hcp_voxel_data_storage_values(hcp_voxel_object_data_class &hcp_voxel_object_data) {
		hcp_voxel_object_data.x_start = x_start;
		hcp_voxel_object_data.y_start = y_start;
		hcp_voxel_object_data.z_start = z_start;

		hcp_voxel_object_data.x_end = x_end;
		hcp_voxel_object_data.y_end = y_end;
		hcp_voxel_object_data.z_end = z_end;

		hcp_voxel_object_data.min_voxel_value = min_surface_value;
		hcp_voxel_object_data.max_voxel_value = max_surface_value;
	}

	bool export_parameters(std::fstream& stream) {
		stream << COMPUTE_GENERATOR_PARAMETERS_BLOCK_START << std::endl;
		stream << expression_file_pathname.string() << std::endl;
		stream << expression_file_name     << std::endl;

		stream << x_start << std::endl;
		stream << x_end   << std::endl;
		stream << y_start << std::endl;
		stream << y_end   << std::endl;
		stream << z_start << std::endl;
		stream << z_end   << std::endl;

		stream << invocation_item_id << std::endl;

		stream << resolution_step      << std::endl;
		stream << generation_threshold << std::endl;

		stream << min_surface_value << std::endl;
		stream << max_surface_value << std::endl;
		stream << COMPUTE_GENERATOR_PARAMETERS_BLOCK_END << std::endl;

		return false;
	}

	bool import_parameters(std::vector<std::string>& lines, int& line_number) {
		std::string line;

		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
//std::cout << "voxel_function_import_export_class: read_expression_into_voxel_generator_parameters 1111 : " << line_number << ":" << lines[line_number] << std::endl;
		if (!FW::stringtools::contains(lines[line_number], COMPUTE_GENERATOR_PARAMETERS_BLOCK_START)) { // The first line must be the compute generator  block start flag
			vwDialogs::display_error_message("Read HCP voxel shader component parameters", "ERROR :\n Could not find compute generator paramters start data block flag at line " + std::to_string(line_number) + "\n");
			return false;
		}

		// next thirteen lines read in order and of datatype of values that was exported
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		// Need this to deal with file paths created in the windows file system
		FW::filetools::define_prefered_file_pathname(line);
		expression_file_pathname = line;
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		expression_file_name = line;

		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		x_start = stof(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		x_end = stof(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		y_start = stof(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		y_end = stof(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		z_start = stof(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		z_end = stof(line);

		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		invocation_item_id = stoi(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		resolution_step = stof(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		generation_threshold = stof(line);

		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		min_surface_value = stoi(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		max_surface_value = stoi(line);
		
		line_number++;
		if (!FW::stringtools::contains(lines[line_number], COMPUTE_GENERATOR_PARAMETERS_BLOCK_END)) { // This line must be the compute generator  block end flag
			vwDialogs::display_error_message("Read HCP voxel shader component parameters", "ERROR :\n Could not find compute generator parameters end data block flag at line " + std::to_string(line_number) + "\n");
			return false;
		}

		return true;
	}

	void define_invocation_parameter() {
		switch (invocation_item_id) {
		case 0: invocation = 1;    break;
		case 1: invocation = 32;   break;
		case 2: invocation = 64;   break;
		case 3: invocation = 128;  break;
		case 4: invocation = 256;  break;
		case 5: invocation = 512;  break;
		case 6: invocation = 1024; break;
		default:invocation = 256;  break;
		}
	}

	vwfw_glsl_editor_class* vwfw_glsl_editor = nullptr;// +++++ // If this is not a pointer then get cannot access,  this is a delete function compile error 
private:
	//struct Funcs { static bool ItemGetter(void* data, int n, const char** out_str) { *out_str = ((const char**)data)[n]; return true; } };
	// same functions as above needed for integer variables

	int invocation_item_id = 4;

	bool display_shader_code_edit_dialogue = false;// +++++
	bool display_shader_code_editor = false;// +++++
	//vwfw_glsl_editor_class *vwfw_glsl_editor = nullptr;// +++++ // If this is not a pointer then get cannot access,  this is a delete function compile error 
};