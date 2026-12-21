#pragma once

#include <fstream>

#include <FrameWork/AFW/Tools/afw_id_key_manager.h>

#include "vwfw_shader_variables.h"

#define SHADER_VARIABLES_BLOCK_START "(("
#define SHADER_VARIABLES_BLOCK_END   "))"

#define SHADER_VARIABLE_BLOCK_START "("
#define SHADER_VARIABLE_BLOCK_END   ")"

id_key_manager_class<unsigned int> shader_variable_id_key;// Must have data type unsigned int and defined outside of tree class otherwise node id not assigned correctly 

class vwfw_shader_variable_comp_manager_class {
public:
	vwfw_shader_variable_comp_manager_class() {}
	~vwfw_shader_variable_comp_manager_class() {}

	std::vector<vwfw_shader_variable_comp_base_class*> shader_variables;

	GLint shader_program_id = -1;

	bool display_variable_menu = false;
	vwfw_shader_variable_comp_base_class* selected_shader_variable = nullptr;

	void display_shader_variables() {
		ImGui::BeginChild("shader_variables", ImVec2(320, 300.0f), true);
		for (vwfw_shader_variable_comp_base_class* shader_variable : shader_variables) {
			std::string var_header = shader_variable->variable_name + "##" + std::to_string(shader_variable->variable_id);

			if (ImGui::CollapsingHeader(var_header.c_str(), ImGuiTreeNodeFlags_None)) {
				// No ImGui widget must occur before ImGui::IsItemHovered() or have the IsItemHovered() 
				// function will not opperate on the desired ImGui::CollapsingHeader widget
				// This seems to only work when CollapsingHeader is highlighted and open
				if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenOverlappedByWindow) && ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
//printf("ImGui::IsItemHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Right)RR\n");
					display_variable_menu = true;
					selected_shader_variable = shader_variable;
				}

				//if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenOverlappedByWindow) && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
				if ( ImGui::IsMouseClicked(ImGuiMouseButton_Left)) { // Using a test for ImGui::IsItemHovered as well as lef mous button does not seem to work
//printf("ImGui::IsItemHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left)LL\n");
					display_variable_menu = false;
					selected_shader_variable = nullptr;
				}

				shader_variable->ui_display();
//ImGui::Text("Item Hovered:11 %d", ImGui::IsItemHovered());
			} else { // This seems to work when CollapsingHeader is highlighted and not open
				if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenOverlappedByWindow) && ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
//printf("ImGui::IsItemHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Right)RR\n");
					display_variable_menu = true;
					selected_shader_variable = shader_variable;
				}
			}
		}

		if (display_variable_menu) {
			//if (ImGui::BeginPopupContextWindow("Variable00", ImGuiPopupFlags_MouseButtonRight)) { // THis does not work
			if (ImGui::BeginPopupContextWindow("Variable00", ImGuiPopupFlags_None)) {
				if (ImGui::MenuItem("Delete Variable")) {
//printf("Delete Variable\n");
					delete_shader_variable(selected_shader_variable->variable_id);
					display_variable_menu = false;
				}

//				if (ImGui::MenuItem("Copy Variable")) {
//printf("Copy Variable\n");
//					//copy_shader_variable(selected_shader_variable);
//					display_variable_menu = false;
//				}
				ImGui::EndPopup();
			} 

			if (ImGui::IsMouseClicked(ImGuiPopupFlags_MouseButtonLeft)) {
printf("ImGui::IsMouseClicked(ImGuiPopupFlags_MouseButtonLeft)AA\n");
				display_variable_menu = false;
			}
		}

		if (!display_variable_menu) {
			//if (ImGui::BeginPopupContextItem("tedt", ImGuiPopupFlags_MouseButtonRight)) { // THis does not work
			if (ImGui::BeginPopupContextWindow("Variable11", ImGuiPopupFlags_MouseButtonRight)) {
				if (ImGui::BeginMenu("Add Variable ...")) {
					if (ImGui::MenuItem("Integer")) {
//printf("Add INt Variable\n");
						add_new_variable(DATA_TYPE_ID_INT);
						//display_variable_menu = false;
					}

					if (ImGui::MenuItem("Float")) {
//printf("Add float Variable\n");
						add_new_variable(DATA_TYPE_ID_FLOAT);
						//display_variable_menu = false;
					}

					if (ImGui::MenuItem("Boolean")) {
//printf("Add Bool Variable\n");
						//display_variable_menu = false;
						add_new_variable(DATA_TYPE_ID_BOOL);
					}

					//Add other variable data types here as needed

					ImGui::EndMenu();
				}
				ImGui::EndPopup();
			}
		}

// !!!!! For some reason this does not work !!!!!
//		if (ImGui::IsMouseClicked(ImGuiPopupFlags_MouseButtonLeft)) {
//printf("ImGui::IsMouseClicked(ImGuiPopupFlags_MouseButtonLeft)ZZ\n");
//			display_variable_menu = false;
//		}

		ImGui::EndChild();
	}

	template <typename T>
	bool add_new_variable() {
		T* variable = new T;
		if (variable) {
			//T->initialise_shader_variable_values();
			return add_shader_variable(variable);
		}

		return false;
	}

	bool add_new_variable(data_type_id variable_data_type_id) {
		switch (variable_data_type_id) {
			case DATA_TYPE_ID_INT: { add_new_variable<vwfw_int_shader_variable>(); return true; break; }
			case DATA_TYPE_ID_FLOAT: { add_new_variable<vwfw_float_shader_variable>(); return true; break; }
			//case DATA_TYPE_ID_BOOL: { add_new_variable<vwfw_bool_shader_variable>(); return true; break; }

			//Add other variable data types here as needed
		}

		return false;
	}


	bool add_shader_variable(vwfw_shader_variable_comp_base_class* shader_variable) {
		shader_variable->variable_id = shader_variable_id_key.get_available_id_key();
		shader_variable->initialise_shader_variable_values();
		shader_variable->shader_program_id = shader_program_id;
		shader_variables.push_back(shader_variable);

		return true;
	}

	bool delete_shader_variable(id_type variable_id) {
		for (size_t i = 0; i < shader_variables.size(); i++) {
			if (shader_variables[i]->variable_id == variable_id) {
				shader_variable_id_key.assign_free_id_key(shader_variables[i]->variable_id);
				delete shader_variables[i];
				shader_variables.erase(shader_variables.begin() + i);
				return true;
			}
		}
		return false;
	}

	bool delete_shader_variable(std::string variable_name) {
		for (size_t i = 0; i < shader_variables.size(); i++) {
			if (shader_variables[i]->variable_name == variable_name) {
				shader_variable_id_key.assign_free_id_key(shader_variables[i]->variable_id);
				delete shader_variables[i];
				shader_variables.erase(shader_variables.begin() + i);
				return true;
			}
		}
		return false;
	}

	void delete_all_shader_variables() {
		for (int i = shader_variables.size() - 1; i >= 0; i--) {
			shader_variable_id_key.assign_free_id_key(shader_variables[i]->variable_id);
			delete shader_variables[i];
			shader_variables.erase(shader_variables.begin() + i);
		}
	}

	vwfw_shader_variable_comp_base_class* get_variable(id_type variable_id) {
		for (vwfw_shader_variable_comp_base_class* shader_variable : shader_variables) {
			if (shader_variable->variable_id == variable_id) { return shader_variable; }
		}
		return nullptr;
	}

	vwfw_shader_variable_comp_base_class *get_variable(std::string variable_name) {
		for (vwfw_shader_variable_comp_base_class *shader_variable : shader_variables) {
			if (shader_variable->variable_name == variable_name) { return shader_variable; }
		}
		return nullptr;
	}

	template <typename T>
	T* cast_to_variable_data_type(vwfw_shader_variable_comp_base_class* shader_variable) {
		return static_cast<T*>(shader_variable);
	}

	void update_shader_variables_uniforms(GLint _shader_program_id) {
		for (vwfw_shader_variable_comp_base_class* shader_variable : shader_variables) {
			if (shader_variable->active_variable) { shader_variable->update_shader_variable_uniforms(_shader_program_id); }
		}
	}

	void update_shader_program(GLint _shader_program_id) {
		shader_program_id = _shader_program_id;
		update_shader_variables_shader_program(_shader_program_id);
	}

	void update_shader_variables_shader_program(GLint _shader_program_id) {
		for (vwfw_shader_variable_comp_base_class* shader_variable : shader_variables) {
			shader_variable->shader_program_id = _shader_program_id;
		}
	}

	void perform_shader_variables_step_increment(GLint _shader_program_id) {
		for (vwfw_shader_variable_comp_base_class* shader_variable : shader_variables) {
			if (shader_variable->active_variable && shader_variable->active_variable_step) {
				shader_variable->perform_shader_variable_increment_step();
				shader_variable->update_shader_variable_uniforms(_shader_program_id);
			}
		}
	}

	void perform_shader_variables_step_decrement(GLint _shader_program_id) {
		for (vwfw_shader_variable_comp_base_class* shader_variable : shader_variables) {
			if (shader_variable->active_variable && shader_variable->active_variable_step) {
				shader_variable->perform_shader_variable_decrement_step();
				shader_variable->update_shader_variable_uniforms(_shader_program_id);
			}
		}
	}

	bool export_shader_variables(std::fstream &stream) {
		stream << SHADER_VARIABLES_BLOCK_START << std::endl;
		for (vwfw_shader_variable_comp_base_class* shader_variable : shader_variables) {
			stream << SHADER_VARIABLE_BLOCK_START << std::endl;
			shader_variable->export_shader_variable(stream);
			stream << SHADER_VARIABLE_BLOCK_END << std::endl;
		}
		stream << SHADER_VARIABLES_BLOCK_END << std::endl;

		return true;
	}

	bool import_shader_variables(std::vector<std::string> &lines,int &line_number) {
		delete_all_shader_variables();
		std::string line;

		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		if (!FW::stringtools::contains(lines[line_number], SHADER_VARIABLES_BLOCK_START)) { // The next line must be the component shader variables block start flag
			vwDialogs::display_error_message("Read HCP voxel shader component variabel parameters", "ERROR :\n Could not find component shader variables start data block flag at line " + std::to_string(line_number) + "\n");
			return false;
		}

		line_number++;
		while (!FW::stringtools::contains(lines[line_number], SHADER_VARIABLES_BLOCK_END)) {// Have not reached end of shader files to load
			line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
			if (!FW::stringtools::contains(lines[line_number], SHADER_VARIABLE_BLOCK_START)) { // The next line must be the component shader variable block start flag
				vwDialogs::display_error_message("Read HCP voxel shader component variable parameters", "ERROR :\n Could not find component shader variable start data block flag at line " + std::to_string(line_number) + "\n");
				return false;
			}

			// Read next line to the the variable type id that is to be imported and then based upon what the variable type id value, import that variable type 
			line_number++;
			line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
			id_type variable_type_id = std::stoi(line);
			vwfw_shader_variable_comp_base_class *shader_variable = get_variable_of_type(variable_type_id);
			if (!shader_variable) {
				vwDialogs::display_error_message("Read HCP voxel shader component variable parameters", "ERROR :\n Have Component shader variable of invalid type at line " + std::to_string(line_number) + "\n");
				return false; 
			}

			if (!shader_variable->import_shader_variable(lines, line_number)) {
				vwDialogs::display_error_message("Read HCP voxel shader component variable parameters", "ERROR :\n Unable to import component shader variable of invalid value at line " + std::to_string(line_number) + "\n");
				return false;
			}

			//add_shader_variable(shader_variable);
			shader_variable->variable_id = shader_variable_id_key.get_available_id_key();
			shader_variable->shader_program_id = shader_program_id;
			shader_variables.push_back(shader_variable);

			line_number++;
			if (!FW::stringtools::contains(lines[line_number], SHADER_VARIABLE_BLOCK_END)) { // The next line must be the component shader variable block start flag
				vwDialogs::display_error_message("Read HCP voxel shader component variable parameters", "ERROR :\n Could not find component shader variable end data block flag at line " + std::to_string(line_number) + "\n");
				return false;
			}

			line_number++;
		}

		return true;
	}

	vwfw_shader_variable_comp_base_class *get_variable_of_type(id_type variable_tyep_id) {
		switch (variable_tyep_id) {
			case DATA_TYPE_ID_INT: { 
				vwfw_int_shader_variable *shader_variable = new vwfw_int_shader_variable;
				return shader_variable;
				break; }
			case DATA_TYPE_ID_FLOAT: {
				vwfw_float_shader_variable* shader_variable = new vwfw_float_shader_variable;
				return shader_variable;
				break;
			}

			//Add other variable data types here as needed
		}

		return nullptr;
	}

protected:

private:

};