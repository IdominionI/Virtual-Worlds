#pragma once

#include <FrameWork/AFW/ImGUI/ImGuiEx/imgui_widgets.h>
#include <FrameWork/AFW/Tools/afw_dialogs.h>

#include <FrameWork/OGLFW/Shader/oglfw_shader_components.h>

#include <FrameWork/VWFW/Editor/vwfw_glsl_editor.h>

#include <FrameWork/VWFW/Core/vwfw_data_types.h>
#include <FrameWork/VWFW/Component/Shader/vwfw_shader_variable_manager.h>
#include <FrameWork/VWFW/Component/Shader/vwfw_shader_format.h>

#include <FrameWork/VWFW/Core/vwfw_import_export.h>

#define SHADER_FILES_BLOCK_START "<<"
#define SHADER_FILES_BLOCK_END   ">>"

#define SHADER_FILE_BLOCK_START "<"
#define SHADER_FILE_BLOCK_END   ">"

class hex_surface_shader_code_editor_widget_class : public vwfw_component_base_class {
public:
	hex_surface_shader_code_editor_widget_class() {}
	~hex_surface_shader_code_editor_widget_class() {};

	int shader_code_editor_id = 0;

	shader_category_type_enum shader_category = shader_category_type_enum::undefined;
	std::string shader_category_s = "undefined";

	hex_surface_object_data_class *hex_surface_object_data = nullptr;

	bool display_as_points = true;
	shader_category_type_enum current_shader_program_in_use = shader_category_type_enum::undefined;

	//float hex_size = 1.0f;
	float hex_scale_value = 1.0f;
	float min_vscale = 0.001f, max_vscale = 1.000f;

	oglfw_shader_class *get_shader(){ 
		if(shader_program_category_type_to_display == shader_type_rb_point_id) {
			return point_shader;
		} else {
			return geometry_shader;
		}
	}

	//GLuint get_shader_program() { return shader_program; }

	void initialise() {
		switch (shader_category) {
			case shader_category_type_enum::point_cloud: { shader_category_s = "Point"; break; }
			case shader_category_type_enum::geometry:    { shader_category_s = "Geometry"; break; }
			case shader_category_type_enum::mesh:        { shader_category_s = "Mesh"; break; }
			case shader_category_type_enum::compute:     { shader_category_s = "Compute"; break; }
		}

		shader_category_manager_points.initialise(shader_category_type_enum::point_cloud);
		shader_category_manager_geometry.initialise(shader_category_type_enum::geometry);
	}

	bool display_ui() {
		float x_pos = 10.0f, y_pos = 40.0f;

		ImGui::Spacing();

		ImVec2 editorSize = ImGui::GetContentRegionAvail();

		title(shader_category_s + " Shader Editor");

		ImGui::SetCursorPosX(x_pos + 50);
		switch (current_shader_program_in_use) {
			case shader_category_type_enum::undefined: { ImGui::Text("Current Shader in use is undefined"); break; }
			case shader_category_type_enum::point_cloud: { ImGui::Text("Current Shader in use is Point Cloud"); break; }
			case shader_category_type_enum::geometry: { ImGui::Text("Current Shader in use is geometry"); break; }
		}

		y_pos += 10;
		text("Min hex Value  Max hex Value", x_pos + 50, y_pos);
		y_pos += 15;
		if (hex_surface_object_data) {
			float_input("###gminvv", hex_surface_object_data->min_hex_value, x_pos + 65, y_pos, 75.0f);
			float_input("###gmaxvv", hex_surface_object_data->max_hex_value, x_pos + 185, y_pos, 75.0f);
		}

		y_pos += 30;
		text("Shader Category Type to Compile", x_pos + 50, y_pos);
		y_pos += 25;
		text("Point             Geometry", x_pos + 70, y_pos);
		y_pos += 15;

		ImGui::SetCursorPosX(x_pos + 80);
		ImGui::SetCursorPosY(y_pos);
		ImGui::RadioButton("###scc0", &shader_program_category_type_to_compile, shader_type_rb_point_id);
		ImGui::SetCursorPosX(x_pos + 210);
		ImGui::SetCursorPosY(y_pos);
		ImGui::RadioButton("###scc1", &shader_program_category_type_to_compile, shader_type_rb_geomerty_id);

		y_pos += 30;
		text("Shader Program Category Type defined", x_pos + 20, y_pos);
		y_pos += 15;
		if (shader_program_category_type_point_defined) {
			text("Point shader Program Defined", x_pos + 50, y_pos);
		}
		else {
			text("Point shader Program Undefined", x_pos + 50, y_pos);
		}
		y_pos += 15;
		text("Geometry", x_pos + 50, y_pos);
		if (shader_program_category_type_geometry_defined) {
			text("Geometry shader Program Defined", x_pos + 50, y_pos);
		}
		else {
			text("Geometry shader Program Undefined", x_pos + 50, y_pos);
		}

		y_pos += 30;
		text("Shader Category Type To Use And Display", x_pos + 20, y_pos);
		y_pos += 25;
		text("Point             Geometry", x_pos + 70, y_pos);
		y_pos += 15;

		ImGui::SetCursorPosX(x_pos + 80);
		ImGui::SetCursorPosY(y_pos);
		ImGui::RadioButton("###scd0", &shader_program_category_type_to_display, shader_type_rb_point_id);
		ImGui::SetCursorPosX(x_pos + 210);
		ImGui::SetCursorPosY(y_pos);
		ImGui::RadioButton("###scd1", &shader_program_category_type_to_display, shader_type_rb_geomerty_id);

		if (shader_program_category_type_to_display == shader_type_rb_geomerty_id) {
			y_pos += 25;
			text("Hex Scale", x_pos + 130, y_pos);

			y_pos += 20;
			if (float_min_max_slider("v", x_pos, y_pos, 200.0f, min_vscale, max_vscale, hex_scale_value, 50.0f)) {
				update_hex_size();
			}
		}

		if (shader_program_category_type_to_compile == shader_type_rb_point_id) {
			y_pos += 30;
			text("Shader Files", x_pos + 100, y_pos);
			shader_category_manager_points.display(x_pos, y_pos += 30);
		}

		if (shader_program_category_type_to_compile == shader_type_rb_geomerty_id) {
			y_pos += 30;
			text("Shader Files", x_pos + 100, y_pos);
			shader_category_manager_geometry.display(x_pos, y_pos += 30);
		}

		if (shader_program_category_type_to_display == shader_type_rb_point_id) {
			if (shader_program_category_type_to_compile == shader_type_rb_geomerty_id)
			{ y_pos += 30;}
			y_pos += 60;
			text("Point Shader Variables", x_pos + 80, y_pos);
			point_shader_variable_comp_manager.display_shader_variables();
		}
		else {
			y_pos += 90;
			text("Geometry Shader Variables", x_pos + 80, y_pos);
			geometry_shader_variable_comp_manager.display_shader_variables();
		}
		y_pos += 330;

		if (ex_button(ICON_FA_STEP_BACKWARD "###vsd", x_pos + 50, y_pos, 50, 20)) {
			perform_decrement_variables();
		}

		if (ex_button(ICON_FA_EJECT "###vgu", x_pos + 110, y_pos, 80, 20)) {
			update_hex_shaders();
		}


		if (ex_button(ICON_FA_STEP_FORWARD "###vsi", x_pos + 200, y_pos, 50, 20)) {
			perform_increment_variables();
		}

		y_pos += 30;

		if (ex_button("Clear Variables###vgc", x_pos + 85, y_pos, 140, 20)) {
			clear_variables();
		}

		y_pos += 30;

		if (ex_button(ICON_FA_UPLOAD " Save###vss", x_pos + 35, y_pos, 100, 20)) {
			save_shader_parameters();
		}

		if (ex_button(ICON_FA_DOWNLOAD " Load" "###vsdl", x_pos + 165, y_pos, 100, 20)) {
			load_shader_parameters();
		}

		return true;
	}

		void perform_animation_action(int animation_frame,float animation_time) {
//printf("hex_surface_shader_code_editor_widget_class : perform_animation_action 000 %i : %f \n", animation_frame, animation_time);

		if (shader_program_category_type_to_compile == shader_type_rb_point_id) {
//if(!point_shader){ printf("hex_surface_shader_code_editor_widget_class : perform_animation_action 111A !point_shader\n"); }
//if (point_shader != nullptr) { printf("hex_surface_shader_code_editor_widget_class : perform_animation_action 111A point_shader != nullptr\n"); }
//printf("hex_surface_shader_code_editor_widget_class : perform_animation_action 111B : %i \n",point_shader_program);
			if (point_shader != nullptr && point_shader_program > -1) {
//printf("hex_surface_shader_code_editor_widget_class : perform_animation_action CCCCC %i : %f \n", animation_frame, animation_time);
				point_shader->set_i1(point_shader_program, animation_frame, "frame");
				point_shader->set_f1(point_shader_program, animation_time, "time");
			} else {
				afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not perform shader animation action for hex surface point shader.\n Hex Surface point shader program not defined");
				return;
			}
		} else {// shader_program_category_type_to_compile == shader_type_rb_geometry_id
//if(!geometry_shader){ printf("hex_surface_shader_code_editor_widget_class : perform_animation_action 222A !geometry_shader\n"); }
//printf("hex_surface_shader_code_editor_widget_class : perform_animation_action 222B : %i \n", geometry_shader_program);
			if (geometry_shader != nullptr && geometry_shader_program > -1) {
				geometry_shader->set_i1(geometry_shader_program, animation_frame, "frame");
				geometry_shader->set_f1(geometry_shader_program, animation_time, "time");
			} else {
				afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not perform shader animation action for hex surface geometry shader.\n Hex surface geometry shader program not defined");
				return;
			}
		}

		if (animation_frame > prev_frame) {
			perform_increment_variables();
		} else{
			perform_decrement_variables();
		}

		prev_frame = animation_frame;
	}

	void perform_decrement_variables() {
		if (shader_program_category_type_to_display == shader_type_rb_point_id) {
			point_shader_variable_comp_manager.perform_shader_variables_step_decrement(point_shader_program);
		} else {
			geometry_shader_variable_comp_manager.perform_shader_variables_step_decrement(geometry_shader_program);
		}
	}

	void perform_increment_variables() {
		if (shader_program_category_type_to_display == shader_type_rb_point_id) {
			point_shader_variable_comp_manager.perform_shader_variables_step_increment(point_shader_program);
		}
		else {
			geometry_shader_variable_comp_manager.perform_shader_variables_step_increment(geometry_shader_program);
		}
	}

	void clear_variables() {
		if (shader_program_category_type_to_display == shader_type_rb_point_id) {
			point_shader_variable_comp_manager.delete_all_shader_variables();
		}
		else {
			geometry_shader_variable_comp_manager.delete_all_shader_variables();
		}
	}

	bool save_shader_parameters() {
		char const* patterns[] = { "*.vsc" };
		char const* file_pathname = vwDialogs::save_file(nullptr, patterns, 1);

		if (file_pathname == nullptr) {
			vwDialogs::display_error_message("Export File", "ERROR : No file defined to save HCP hex shader component data to\n");
			return false;
		}
		//else
		//	std::cout << "Opened stream to saved HCP shader component data to file " << file_pathname << "\n";

		if (!vwfw_import_export.open_file_stream(file_pathname, OVER_WRITE_FUNCTION_FILE)) {
			vwDialogs::display_error_message("Export File", "ERROR : Could not open stream to save HCP hex shader component data to file " + std::string(file_pathname) + "\n");
			return false;
		}

		export_component(vwfw_import_export.stream);
		vwfw_import_export.close_file_stream();

		return true;
	}

	bool export_component(std::fstream &stream) override {
		if (!stream) { return false; }

		stream << COMPONENT_BLOCK_START << std::endl;

		stream << component_data_type_id << std::endl;
		stream << component_entity_type  << std::endl;
		stream << name                   << std::endl;
		stream << description            << std::endl;

		stream << SHADER_FILES_BLOCK_START << std::endl;
		stream << get_shader_category_type_id(shader_category_type_enum::point_cloud) << std::endl;
		stream << SHADER_FILE_BLOCK_START << std::endl;
		for (shader_code_base_class *shader : shader_category_manager_points.shaders) {
			stream << get_shader_file_type_id(shader->shader_file_type) << std::endl;
			stream << shader->glsl_shader_file_pathname.string()        << std::endl;
		}
		stream << SHADER_FILE_BLOCK_END << std::endl;

		point_shader_variable_comp_manager.export_shader_variables(stream);

		stream << SHADER_FILES_BLOCK_END << std::endl;

		stream << SHADER_FILES_BLOCK_START << std::endl;
		stream << get_shader_category_type_id(shader_category_type_enum::geometry) << std::endl;
		stream << SHADER_FILE_BLOCK_START << std::endl;
		for (shader_code_base_class* shader : shader_category_manager_geometry.shaders) {
			stream << get_shader_file_type_id(shader->shader_file_type) << std::endl;
			stream << shader->glsl_shader_file_pathname.string() << std::endl;
		}
		stream << SHADER_FILE_BLOCK_END << std::endl;

		geometry_shader_variable_comp_manager.export_shader_variables(stream);

		stream << SHADER_FILES_BLOCK_END << std::endl;

		stream << COMPONENT_BLOCK_END << std::endl;
		
		return true; 
	}

	bool load_shader_parameters() {
//std::cout <<"load button clicked\n");// replace with clear variables
		char const* patterns[] = { "*.vsc" };
		char const* file_pathname = vwDialogs::open_file(nullptr, patterns, 1);

		if (file_pathname == nullptr) {
			vwDialogs::display_error_message("Import File", "ERROR : No file defined to import HCP hex shader component data from\n");
			return false;
		}

		if (!vwfw_import_export.import_file(file_pathname)) {
			vwDialogs::display_error_message("Import File", "ERROR : Could not define buffer to import HCP hex shader component\n");
			return false;
		}

		int line_number = vwfw_import_export.line_number;
		std::vector<std::string> lines = vwfw_import_export.lines;

		return import_component(lines, line_number);
	}

	bool import_component(std::vector<std::string>& lines, int& line_number) override {
		std::string line;

		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		//std::cout << "hex_function_import_export_class: read_expression_into_hex_generator_parameters 1111 : " << line_number << ":" << lines[line_number] << std::endl;
		if (!FW::stringtools::contains(lines[line_number], COMPONENT_BLOCK_START)) { // The first line must be the component  block start flag
			vwDialogs::display_error_message("Read HCP hex shader component parameters", "ERROR :\n Could not find component start data block flag at line \n");
			return false;
		}

		// next four lines read in order and of datatype of values that was exported
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		component_data_type_id = std::stoi(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		component_entity_type = std::stoi(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		name = line;
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		description = line;

		line_number++;
		while (!FW::stringtools::contains(lines[line_number], COMPONENT_BLOCK_END) && line_number < lines.size()) {// Have not reached end of shader files to load			
			line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
			if (!FW::stringtools::contains(lines[line_number], SHADER_FILES_BLOCK_START)) { // The next line must be the component shader files start flag
				vwDialogs::display_error_message("Read HCP hex shader component parameters", "ERROR :\n Could not find component shader files start data block flag at line " + std::to_string(line_number) + "\n");
				return false;
			}

			// next line is the shader files category type and it must be of type shader_category_type_enum::point_cloud
			line_number++;
			line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
			//if (get_shader_category_type(std::stoi(line)) != shader_category_type_enum::point_cloud) {
			int shader_category_type_id = std::stoi(line);
			if (shader_category_type_id < 0 || shader_category_type_id > 1) {
				vwDialogs::display_error_message("Read HCP hex shader component parameters", "ERROR :\n Component shader file category not defined as expected at line " + std::to_string(line_number) + "\n");
				return false;
			}

			shader_category_type_enum shader_category_type = get_shader_category_type(shader_category_type_id);

			line_number++;
			line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
			if (!FW::stringtools::contains(lines[line_number], SHADER_FILE_BLOCK_START)) { // The next line must be the component shader file start flag
				vwDialogs::display_error_message("Read HCP hex shader component parameters", "ERROR :\n Could not find component shader file start data block flag at line " + std::to_string(line_number) + "\n");
				return false;
			}

			line_number++;
			while (!FW::stringtools::contains(lines[line_number], SHADER_FILE_BLOCK_END)) {// Have not reached end of shader files to load
				shader_file_type_enum shader_file_type = get_shader_file_type(std::stoi(lines[line_number]));
				line_number++;
				line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
				// Need this to deal with file paths created in the windows file system
				FW::filetools::define_prefered_file_pathname(line);
				std::string shader_file_pathneme = line;

				switch (shader_category_type) {
					case shader_category_type_enum::point_cloud : { shader_category_manager_points.define_shader_file(shader_file_type, shader_file_pathneme);  break; }
					case shader_category_type_enum::geometry    : { shader_category_manager_geometry.define_shader_file(shader_file_type, shader_file_pathneme);  break; }
				}

				line_number++;
			}

			line_number++;
			switch (shader_category_type) {
				case shader_category_type_enum::point_cloud : { 
					if (!point_shader_variable_comp_manager.import_shader_variables(lines, line_number)) {
						return false;
					}
					break; 
				}
				case shader_category_type_enum::geometry    : { 
					if (!geometry_shader_variable_comp_manager.import_shader_variables(lines, line_number)) {
						return false;
					}
					break; 
				}
			}

			line_number++;
			if (!FW::stringtools::contains(lines[line_number], SHADER_FILES_BLOCK_END)) { // The next line must be the component shader file start flag
				vwDialogs::display_error_message("Read HCP hex shader component parameters", "ERROR :\n Could not find component shader file start data block flag at line " + std::to_string(line_number) + "\n");
				return false;
			}

			line_number++;
		}


		return true;
	}

	int get_shader_category_type_id(shader_category_type_enum shader_category) {
		switch (shader_category) {
			case shader_category_type_enum::undefined   : { return -1; break; }
			case shader_category_type_enum::point_cloud : { return 0;  break; }
			case shader_category_type_enum::geometry    : { return 1;  break; }
			case shader_category_type_enum::mesh        : { return 2;  break; }
			case shader_category_type_enum::compute     : { return 3;  break; }
		}
	
		return -1;
	}

	shader_category_type_enum get_shader_category_type(int shader_category_id) {
		switch (shader_category_id) {
			case -1:  { return shader_category_type_enum::undefined   ; break; }
			case 0:   { return shader_category_type_enum::point_cloud ; break; }
			case 1:   { return shader_category_type_enum::geometry    ; break; }
			case 2:   { return shader_category_type_enum::mesh        ; break; }
			case 3:   { return shader_category_type_enum::compute     ; break; }
		}
	
		return shader_category_type_enum::undefined;
	}

	int get_shader_file_type_id(shader_file_type_enum shader_file_type) {
		switch (shader_file_type) {
			case shader_file_type_enum::undefined:       { return -1; break; }
			case shader_file_type_enum::vertex_shader:   { return 0; break; }
			case shader_file_type_enum::geometry_shader: { return 1; break; }
			case shader_file_type_enum::pixel_shader:    { return 2; break; }
			case shader_file_type_enum::compute_shader:  { return 3; break; }
		}

		return -1;
	}

	shader_file_type_enum get_shader_file_type(int file_type_id) {
		switch (file_type_id) {
			case -1 :  { return shader_file_type_enum::undefined; break; }
			case 0  :  { return shader_file_type_enum::vertex_shader; break; }
			case 1  :  { return shader_file_type_enum::geometry_shader; break; }
			case 2  :  { return shader_file_type_enum::pixel_shader; break; }
			case 3  :  { return shader_file_type_enum::compute_shader; break; }
		}

		return shader_file_type_enum::undefined;
	}

	bool update_hex_shaders() {
		shader_program = false;

//std::cout << "VERTEX SOURCE 01\n" << shader_material->default_vertex_shader_file_pathname << "END VERTEX SOURCE\n";
//std::cout << "VERTEX SOURCE 02\n" << shader_material->vertex_shader_file_pathname << "END VERTEX SOURCE\n";
//printf("POINT SOURCE \n%s END POINT SOURCE\n", vw_point_geometry_shader.shader_code.c_str());

//std::cout << "hex_hcp_render_class::define_shader_program 000 : " << shader_material->use_point_shader << std::endl;
		if (shader_program_category_type_to_compile == shader_type_rb_point_id) {
			point_shader->delete_program();

			shader_code_base_class* vertex_shader_code = shader_category_manager_points.get_shader_of_file_type(shader_file_type_enum::vertex_shader);
			shader_code_base_class* pixel_shader_code = shader_category_manager_points.get_shader_of_file_type(shader_file_type_enum::pixel_shader);

			shader_program = point_shader->create_glsl_shader_program(vertex_shader_code->glsl_shader_file_pathname.string(), "", pixel_shader_code->glsl_shader_file_pathname.string());
		}
		else {
			geometry_shader->delete_program();
			shader_code_base_class* vertex_shader_code = shader_category_manager_geometry.get_shader_of_file_type(shader_file_type_enum::vertex_shader);
			shader_code_base_class* geometry_shader_code = shader_category_manager_geometry.get_shader_of_file_type(shader_file_type_enum::geometry_shader);
			shader_code_base_class* pixel_shader_code = shader_category_manager_geometry.get_shader_of_file_type(shader_file_type_enum::pixel_shader);

			shader_program = geometry_shader->create_glsl_shader_program(vertex_shader_code->glsl_shader_file_pathname.string(), geometry_shader_code->glsl_shader_file_pathname.string(), pixel_shader_code->glsl_shader_file_pathname.string());
		}
//std::cout << "hex_hcp_render_class::define_shader_program 222\n";
		if (!shader_program) {
			std::cout << "hex_surface_shader_code_editor_widget_class :: update_hex_shaders : Unable to create shsder program\n";

			if (shader_program_category_type_to_compile == shader_type_rb_point_id) {
				afw_globalc::get_current_logger()->log(LogLevel::INFO, "Hex Surface point shader program could not be created. It has compiltion errors. Compilation log can be viewed in the code log panel.\n");
				vwfw_globalc::get_app_logger()->application_log.AddLog("ERROR : Hex Surface point shader program could not be crearted. It has compiltion errors. Compilation log can be viewed in the code log panel.\n");
				vwfw_globalc::get_app_logger()->code_log.Clear();
				vwfw_globalc::get_app_logger()->display_code_log_code(point_shader->compile_log);
			}
			else {
				afw_globalc::get_current_logger()->log(LogLevel::INFO, "Hex Surface geometry shader program could not be created. It has compiltion errors. Compilation log can be viewed in the code log panel.\n");
				vwfw_globalc::get_app_logger()->application_log.AddLog("ERROR : Hex Surface geometry shader program could not be crearted. It has compiltion errors. Compilation log can be viewed in the code log panel.\n");
				vwfw_globalc::get_app_logger()->code_log.Clear();
				vwfw_globalc::get_app_logger()->display_code_log_code(geometry_shader->compile_log.c_str());
			}
//printf("define_shader_program 22222DDDD\n");
			return false;
		}
		else {
			if (shader_program_category_type_to_compile == shader_type_rb_point_id) {
				current_shader_program_in_use = shader_category_type_enum::point_cloud;
				std::cout << "hex_surface_shader_code_editor_widget_class :: update_hex_shaders : Createed point shader program " << point_shader->program << "\n";
				shader_program_category_type_point_defined = true;
				point_shader_program = shader_program;
				point_shader_variable_comp_manager.update_shader_program(point_shader_program);
				shader_program_category_type_to_display = shader_type_rb_point_id;
				point_shader->use();// comment out of delete ?????
			}
			else {
				current_shader_program_in_use = shader_category_type_enum::geometry;
				std::cout << "hex_surface_shader_code_editor_widget_class :: update_hex_shaders : Createed geometry shader program " << geometry_shader->program << "\n";
				shader_program_category_type_geometry_defined = true;
				geometry_shader_program = shader_program;
				geometry_shader_variable_comp_manager.update_shader_program(geometry_shader_program);
				shader_program_category_type_to_display = shader_type_rb_geomerty_id;
				geometry_shader->set_f1(shader_program, hex_surface_object_data->hex_size * hex_scale_value, "hexSize");
				geometry_shader->use();// comment out of delete ?????
			}

			//if (log_panel != NULL) log_panel->application_log.AddLog("INFO : Shader program created of ID : %i\n", shader_material->shader_program_id);
//printf("define_shader_program 44444 %i\n", entity_render_object->scene_graph_object.scene_object_class.shader_material.shader_program_id);

		}//shader program created


//std::cout << "hex_hcp_render_class::define_shader_program 555 : " << std::endl;
		return true;

	}


	void update_hex_size() {
		if (shader_program) {
//printf("hex_surface_generation_editor_widget_class :: update_hex_size 000 : %i : %i\n", display_as_points, shader_program);

			float hex_surface_size = hex_surface_object_data->hex_size * hex_scale_value;
			//float hex_surface_size = 1.0f * hex_scale_value;

			oglfw_shader_class shader;

			shader.set_f1(shader_program, hex_surface_size, "hexSize");

			float hex_hcp_z_increment = hex_surface_size * 2.0f * sqrt(6.0f) / 3.0f;
			shader.set_f1(shader_program, hex_hcp_z_increment, "hex_hcp_z_increment");
		}

	}


protected:
	shader_category_manager_class shader_category_manager_points;
	shader_category_manager_class shader_category_manager_geometry;

	oglfw_shader_class* point_shader = nullptr;
	oglfw_shader_class* geometry_shader = nullptr;

	int prev_frame = 0;

private:
	GLint shader_program = -1;

	GLint point_shader_program = -1;
	GLint geometry_shader_program = -1;

	int shader_program_category_type_to_compile = 0;
	int shader_program_category_type_to_display = 0;

	bool shader_program_category_type_point_defined = false;
	bool shader_program_category_type_geometry_defined = false;

	const int shader_type_rb_point_id = 0;
	const int shader_type_rb_geomerty_id = 1;

	vwfw_shader_variable_comp_manager_class point_shader_variable_comp_manager;
	vwfw_shader_variable_comp_manager_class geometry_shader_variable_comp_manager;

	vwfw_import_export_class vwfw_import_export;

};