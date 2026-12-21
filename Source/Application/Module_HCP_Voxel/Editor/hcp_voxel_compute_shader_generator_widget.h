#pragma once

#include <FrameWork/OGLFW/Shader/oglfw_shader_components.h>

#include <FrameWork/VWFW/Editor/vwfw_glsl_editor.h>

#include <FrameWork/VWFW/Core/vwfw_data_types.h>
#include <FrameWork/VWFW/Component/Shader/vwfw_shader_variable_manager.h>
#include <FrameWork/VWFW/Component/Shader/vwfw_shader_format.h>

#include "../DataTypes/hcp_voxel_generator_data_types.h"

#include "../Compute/hcp_voxel_compute_generation.h"

#define COMPUTE_GENERATOR_BLOCK_START "(<"
#define COMPUTE_GENERATOR_BLOCK_END   ">)"

class hcp_voxel_compute_shader_editor_class {
public:
	hcp_voxel_compute_shader_editor_class() {}
	~hcp_voxel_compute_shader_editor_class() {};

	int id = 0;

	hcp_voxel_object_data_class *hcp_voxel_object_data = nullptr;

	shader_category_type_enum shader_category = shader_category_type_enum::compute;
	std::string shader_category_s = "Compute";

	void initialise() {
		shader_category_compute_manager.initialise(shader_category_type_enum::compute);
		hcp_voxel_compute_generator.cloud_data = hcp_voxel_object_data;

		hcp_voxel_compute_generator.voxel_generator_parameters        = hcp_voxel_compute_generator_parameters;
		//hcp_voxel_compute_generator.voxel_generator_parameters        = hcp_voxel_generator_parameters;
		hcp_voxel_compute_generator.vwfw_shader_variable_comp_manager = vwfw_shader_variable_comp_manager;
	}

	bool display_ui(bool &update_geometry_data, float x_pos = 10.0f, float y_pos = 40.0f) {
		ImGui::Spacing();

		ImGui::SetCursorPosX(x_pos);
		ImGui::SetCursorPosY(y_pos);
		ImGui::Text(" HCP Voxel Compute Shader Generator Editor");

		y_pos += 25;

		hcp_voxel_generator_parameters.display_ui(x_pos, y_pos);

		ImGui::SetCursorPosX(x_pos + 75);
		ImGui::SetCursorPosY(y_pos);

		y_pos += 30;
		text("Compute Shader File", x_pos + 100, y_pos);
		y_pos += 15;
		shader_category_compute_manager.display(x_pos, y_pos);

		y_pos += 30;
		text("Compute Shader Variables", x_pos + 50, y_pos);

		vwfw_shader_variable_comp_manager.display_shader_variables();

		y_pos += 330;

		if (ex_button(ICON_FA_STEP_BACKWARD "###vsd", x_pos , y_pos, 50, 20)) {
			perform_decrement_variables(update_geometry_data);
		}
		
		if (ex_button("Execute Function", x_pos + 60, y_pos, 150, 20)) {
			execute_voxel_function(update_geometry_data);
		}


		if (ex_button(ICON_FA_STEP_FORWARD "###vsi", x_pos + 225, y_pos, 50, 20)) {
			perform_increment_variables(update_geometry_data);
		}

		y_pos += 30;

		if (ex_button("Clear Variables###vgc", x_pos + 65, y_pos, 140, 20)) {
			vwfw_shader_variable_comp_manager.delete_all_shader_variables();
		}

		y_pos += 30;

		if (ex_button(ICON_FA_UPLOAD " Save###vss", x_pos + 5, y_pos, 100, 20)) {
			save_shader_parameters();
		}

		if (ex_button(ICON_FA_DOWNLOAD " Load###vsdl", x_pos + 165, y_pos, 100, 20)) {
			load_shader_parameters();
		}


		//if (display_error_log) {
		//	vwfw_text_display.display_text("Compute shader program errors", hcp_voxel_compute_generator.compute_log, display_error_log);
		//}

		return true;
	}

	bool save_shader_parameters() {
		char const* patterns[] = { "*.vgs" };
		char const* file_pathname = vwDialogs::save_file(nullptr, patterns, 1);

		if (file_pathname == nullptr) {
			return false;
		}
		//else
		//	std::cout << "Opened stream to saved HCP shader component data to file " << file_pathname << "\n";

		if (!vwfw_import_export.open_file_stream(file_pathname, OVER_WRITE_FUNCTION_FILE)) {
			vwDialogs::display_error_message("Export File", "ERROR : Could not open stream to save HCP voxel compute shader generation  component data to file " + std::string(file_pathname) + "\n");
			return false;
		}

		export_compute_generator_data(vwfw_import_export.stream);
		vwfw_import_export.close_file_stream();

		return true;
	}

	void export_compute_generator_data(std::fstream& stream) {
		stream << COMPUTE_GENERATOR_BLOCK_START << std::endl;

		hcp_voxel_generator_parameters.export_parameters(stream);
		vwfw_shader_variable_comp_manager.export_shader_variables(stream);

		stream << COMPUTE_GENERATOR_BLOCK_END << std::endl;
	}

	bool load_shader_parameters() {
		//std::cout <<"load button clicked\n");// replace with clear variables
		char const* patterns[] = { "*.vgs" };
		char const* file_pathname = vwDialogs::open_file(nullptr, patterns, 1);

		if (file_pathname == nullptr) {
			vwDialogs::display_error_message("Import File", "ERROR : No file defined to import HCP voxel compute shader generator data from\n");
			return false;
		}

		if (!vwfw_import_export.import_file(file_pathname)) {
			vwDialogs::display_error_message("Import File", "ERROR : Could not define buffer to import HCP voxel compute shader generator data\n");
			return false;
		}

		int line_number = 0;
		std::vector<std::string> lines = vwfw_import_export.lines;

		return import_compute_shader_generator_data(lines, line_number);
	}

	bool import_compute_shader_generator_data(std::vector<std::string>& lines, int& line_number) {
		std::string line;

		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
//std::cout << "voxel_function_import_export_class: read_expression_into_voxel_generator_parameters 1111 : " << line_number << ":" << lines[line_number] << std::endl;
		if (!FW::stringtools::contains(lines[line_number], COMPUTE_GENERATOR_BLOCK_START)) { // The first line must be the compute generator  block start flag
			vwDialogs::display_error_message("Read HCP voxel shader component parameters", "ERROR :\n Could not find compute generator start data block flag at line " + std::to_string(line_number) + "\n");
			return false;
		}

		if (!hcp_voxel_generator_parameters.import_parameters(lines, line_number)) { return false; }
		line_number++;
		if(!vwfw_shader_variable_comp_manager.import_shader_variables(lines, line_number)){ return false;}

		line_number++;
		if (!FW::stringtools::contains(lines[line_number], COMPUTE_GENERATOR_BLOCK_END)) { // This line must be the compute generator  block end flag
			vwDialogs::display_error_message("Read HCP voxel shader component parameters", "ERROR :\n Could not find compute generator end data block flag at line " + std::to_string(line_number) + "\n");
			return false;
		}

		return true;
	}

	void perform_decrement_variables(bool& update_geometry_data) {
//printf("perform_decrement_variables button clicked\n");
		for (vwfw_shader_variable_comp_base_class *shader_variable :vwfw_shader_variable_comp_manager.shader_variables) {
			if (shader_variable->active_variable && shader_variable->active_variable_step) {
				shader_variable->perform_shader_variable_decrement_step();
			}
		}

		execute_voxel_function(update_geometry_data);
	}

	void perform_increment_variables(bool& update_geometry_data) {
//printf("perform_increment_variables button clicked\n");
		for (vwfw_shader_variable_comp_base_class* shader_variable : vwfw_shader_variable_comp_manager.shader_variables) {
			if (shader_variable->active_variable && shader_variable->active_variable_step) {
				shader_variable->perform_shader_variable_increment_step();
			}
		}

		execute_voxel_function(update_geometry_data);
	}


	bool execute_voxel_function(bool &update_geometry_data) {
//printf("hcp_voxel_compute_shader_editor_class : execute_voxel_function 000\n");

		if (hcp_voxel_object_data == NULL) {
//printf("hcp_voxel_compute_shader_editor_class :: execute_voxel_function :: voxel_hcp_object_to_execute == NULL #####\n");
			vwDialogs::display_error_message("ERROR Execute Voxel function", "Execute voxel function object data is not defined .\n");
			return false;
		}

		hcp_voxel_object_data->voxel_size = hcp_voxel_generator_parameters.resolution_step;
//printf("voxel_hcp_generation_widget_class :: execute_voxel_function 1111\n");
		hcp_voxel_generator_parameters.define_invocation_parameter(); // Only need to define invocation values


		//hcp_voxel_compute_generator.voxel_generator_parameters        = hcp_voxel_generator_parameters; 
		// This causes undefined behavior if used to generate voxel point cloud data in the compute generator class even though
		// it was thought that a copy of this structure was created by the compilor and was indepenent of the rest of the application.
		// Even though only the data was used and no reference was made to the functions in the structure by the compute shader class,
		// it seems that the compilor somehow created a program that was accessing memory after exiting the hcp_voxel_compute_generator.generate_voxel_function()
		// of the hcp_voxel_compute_generator.voxel_generator_parameters when requesting to use the functions and data of the hcp_voxel_generator_parameters structure.
		// This is counter intuitive to how it was thought compilors should work and is dangerous !!!!!

		// After wasting several hours solution was to pass a copy of the hcp_voxel_generator_parameters parameter data to the compute shader that is not used or accessed else where

		define_hcp_voxel_compute_generator_parameters();
		hcp_voxel_compute_generator.voxel_generator_parameters        = hcp_voxel_compute_generator_parameters;
		hcp_voxel_compute_generator.vwfw_shader_variable_comp_manager = vwfw_shader_variable_comp_manager;
		hcp_voxel_compute_generator.cloud_data                        = hcp_voxel_object_data;

//printf("voxel_hcp_generation_widget_class :: execute_voxel_function %s 2222\n", hcp_voxel_generator_parameters.expression_file_pathname.string().c_str());

		if (!hcp_voxel_compute_generator.generate_voxel_function()) {
			vwDialogs::display_error_message("Create Voxel function", "Create Voxel function of file \n" + hcp_voxel_generator_parameters.expression_file_pathname.string() + "\nfailed.\n");

			afw_globalc::get_current_logger()->log(LogLevel::INFO, "HCP Voxel compute shader program could not be created. It has compiltion errors. Compilation log can be viewed in the code log panel.\n");
			vwfw_globalc::get_app_logger()->application_log.AddLog("ERROR : HCP Voxel compute shader program could not be crearted. It has compiltion errors. Compilation log can be viewed in the code log panel.\n");
			vwfw_globalc::get_app_logger()->code_log.Clear();
			vwfw_globalc::get_app_logger()->display_code_log_code(hcp_voxel_compute_generator.compute_log);

			//display_error_log = true;
			
			return false;
		}

//printf("voxel_hcp_generation_widget_class :: execute_voxel_function %s 3333\n", hcp_voxel_generator_parameters.expression_file_pathname.string().c_str());

//if (log_panel != NULL) log_panel->application_log.AddLog("INFO : After  voxel_generator.generate_voxel_function() ::: %i \n", voxel_hcp_object_to_execute->voxel_object_data.voxel_matrix_data.size());

		// need to define values for min/max voxel value range or have incorrect to misleading display
		hcp_voxel_object_data->min_voxel_value = hcp_voxel_generator_parameters.min_surface_value;
		hcp_voxel_object_data->max_voxel_value = hcp_voxel_generator_parameters.max_surface_value;
		update_geometry_data = true;

//printf("voxel_hcp_generation_widget_class :: execute_voxel_function 4444\n");
		return true;
	}

	void define_hcp_voxel_compute_generator_parameters () {
		hcp_voxel_compute_generator_parameters.expression_file_pathname = hcp_voxel_generator_parameters.expression_file_pathname;
		hcp_voxel_compute_generator_parameters.expression_file_name     = hcp_voxel_generator_parameters.expression_file_name;
		hcp_voxel_compute_generator_parameters.x_start = hcp_voxel_generator_parameters.x_start;
		hcp_voxel_compute_generator_parameters.y_start = hcp_voxel_generator_parameters.y_start;
		hcp_voxel_compute_generator_parameters.z_start = hcp_voxel_generator_parameters.z_start;
		hcp_voxel_compute_generator_parameters.x_end = hcp_voxel_generator_parameters.x_end;
		hcp_voxel_compute_generator_parameters.y_end = hcp_voxel_generator_parameters.y_end;
		hcp_voxel_compute_generator_parameters.z_end = hcp_voxel_generator_parameters.z_end;
		hcp_voxel_compute_generator_parameters.resolution_step = hcp_voxel_generator_parameters.resolution_step;
		hcp_voxel_compute_generator_parameters.generation_threshold = hcp_voxel_generator_parameters.generation_threshold;
		hcp_voxel_compute_generator_parameters.time = hcp_voxel_generator_parameters.time;
		hcp_voxel_compute_generator_parameters.frame = hcp_voxel_generator_parameters.frame;
		hcp_voxel_compute_generator_parameters.invocation = hcp_voxel_generator_parameters.invocation;
		hcp_voxel_compute_generator_parameters.max_surface_value = hcp_voxel_generator_parameters.max_surface_value;
		hcp_voxel_compute_generator_parameters.min_surface_value = hcp_voxel_generator_parameters.min_surface_value;

	}


	void animation_action(bool &update_geometry_data, int animation_frame,float animation_time) {
printf("hcp_voxel_compute_shader_editor_class : animation_action 000 %i : %f \n", animation_frame, animation_time);

		for (vwfw_shader_variable_comp_base_class *shader_variable : vwfw_shader_variable_comp_manager.shader_variables) {
			if (shader_variable->active_variable && shader_variable->active_variable_step) {				
				if (prev_frame < animation_frame) {
					shader_variable->perform_shader_variable_increment_step();
				} else {
					if (prev_frame > animation_frame) {
						shader_variable->perform_shader_variable_decrement_step();
					}
				}
			} 
		}

		hcp_voxel_generator_parameters.frame = animation_frame;
		hcp_voxel_generator_parameters.time  = animation_time;

		execute_voxel_function(update_geometry_data);
		prev_frame = animation_frame;
	}

	vwfw_shader_variable_comp_manager_class vwfw_shader_variable_comp_manager;
	hcp_voxel_compute_generator_class       hcp_voxel_compute_generator;

protected:

private:
	//bool display_error_log = false;

	int   prev_frame  = 0;

	vwfw_text_display_class vwfw_text_display;
	vwfw_import_export_class vwfw_import_export;
	shader_category_manager_class shader_category_compute_manager;
	hcp_voxel_generator_parameters_struct_type         hcp_voxel_generator_parameters;
	hcp_voxel_compute_generator_parameters_struct_type hcp_voxel_compute_generator_parameters;
};