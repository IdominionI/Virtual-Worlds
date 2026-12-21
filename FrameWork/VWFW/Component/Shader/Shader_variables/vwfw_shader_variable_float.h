#pragma once

#include "../vwfw_shader_variable_component.h"

#include "imgui.h"
#include <ImGui/imgui_docking/misc/cpp/imgui_stdlib.h>// Need This so as to be able to input text as a std::string variable

class vwfw_float_shader_variable :public vwfw_shader_variable_struct_type<float> {
public:
	vwfw_float_shader_variable() { variable_type_id = DATA_TYPE_ID_FLOAT; }
	~vwfw_float_shader_variable() {}

	void virtual initialise_shader_variable_values() override {
		value = 0;
		variable_step = 1;
		min_value = 0;
		max_value = 10;
	};

	void virtual initialise_shader_variable_values(float initial_value, float initial_variable_step, float initial_min_value, float initial_max_value) override {
		value = initial_value;
		variable_step = initial_variable_step;
		min_value = initial_min_value;
		max_value = initial_max_value;
	};


	void virtual ui_display() override {
		int id_prefix_number = (variable_id + 1) * 200;
		std::string _variable_name; _variable_name = variable_name;

		std::string id_prefix = "##siv" + std::to_string(id_prefix_number); std::string w_id = "";

		ImGui::SetCursorPosX(20);
		w_id = id_prefix + std::to_string(id_prefix_number + 1);
		ImGui::Checkbox(w_id.c_str(), &active_variable);
		ImGui::SameLine();
		ImGui::SetNextItemWidth(75.0f);
		w_id = id_prefix + std::to_string(id_prefix_number + 2);
		if (ImGui::InputText(w_id.c_str(), &_variable_name, ImGuiInputTextFlags_CallbackCharFilter | ImGuiInputTextFlags_EnterReturnsTrue, Input_Filters::name)) { variable_name = _variable_name; }// ++++

		ImGui::SameLine(); w_id = id_prefix + std::to_string(id_prefix_number + 3); ImGui::SetNextItemWidth(50); ImGui::InputFloat(w_id.c_str(), &value, 0);
		// ************************** Added increment/decrement buttons ********************************
		float t_height = ImGui::GetTextLineHeight();
		float b_height = ImGui::GetTextLineHeight() / 2.0f;
		float xpos = ImGui::GetCursorPosX(); float ypos = ImGui::GetCursorPosY();// These x,y positions seem to be strangely aligned with the diplayed widgets

		ImGui::SameLine(); w_id = id_prefix + std::to_string(id_prefix_number + 4); ImGui::SetNextItemWidth(15);// ImGui::SetCursorPosY(-3);
		ImGui::SetCursorPosY(ypos - t_height - b_height - 5); // This seems to change the alignement and coordinates for all following widgets that use ImGui::SameLine()
		// also  seems it needs to be defined after ImGui::SameLine() or does not take effect
		if (ImGui::Button(w_id.c_str(), ImVec2(15, b_height + 3))) {
//printf("Button + clicked\n");

			perform_shader_variable_increment_step();
			update_shader_variable_uniforms(shader_program_id);
		}

		ImGui::SameLine(); w_id = id_prefix + std::to_string(id_prefix_number + 5); ImGui::SetNextItemWidth(15);
		ImGui::SetCursorPosY(ypos - b_height - 8);
		ImGui::SetCursorPosX(xpos + 180);

		if (ImGui::Button(w_id.c_str(), ImVec2(15, b_height + 3))) {
//printf("Button - clicked\n");

			perform_shader_variable_decrement_step();
			update_shader_variable_uniforms(shader_program_id);
		}

		// ***************************************************
		ImGui::SameLine(); ImGui::SetCursorPosY(ypos - t_height - b_height - 3); // remove ImGui::SetCursorPosY if not using inc/dec buttons above
		w_id = id_prefix + std::to_string(id_prefix_number + 6); ImGui::SetNextItemWidth(50); ImGui::InputFloat(w_id.c_str(), &variable_step, 0);

		ImGui::SameLine(); w_id = id_prefix + std::to_string(id_prefix_number + 7); ImGui::Checkbox(w_id.c_str(), &active_variable_step);
		// min max slider widget

		ImGui::SetCursorPosX(50);
		w_id = id_prefix + std::to_string(id_prefix_number + 8); ImGui::SetNextItemWidth(50); ImGui::InputFloat(w_id.c_str(), &min_value, 0);
		if (!is_compute_shader_variable) {
			ImGui::SameLine(); w_id = id_prefix + std::to_string(id_prefix_number + 9); ImGui::SetNextItemWidth(150);
			if (ImGui::SliderFloat(w_id.c_str(), &value, min_value, max_value)) { 
				value_changed = true; 
				update_shader_variable_uniforms(shader_program_id);
			}
		}
		ImGui::SameLine(); w_id = id_prefix + std::to_string(id_prefix_number + 10); ImGui::SetNextItemWidth(50); ImGui::InputFloat(w_id.c_str(), &max_value, 0);


	}

	void perform_shader_variable_increment_step() override {
		value += variable_step;
		if (value > max_value) {
			value = max_value;
		}
	}

	void perform_shader_variable_decrement_step() override {
		value -= variable_step;
		if (value < min_value) {
			value = min_value;
		}
	}

	void update_shader_variable_uniforms(GLint _shader_program_id) override {
//printf("vwfw_float_shader_variable :: update_shader_variable_uniforms : %i : %s\n", _shader_program_id, variable_name.c_str());
		if (_shader_program_id > -1) {
			shader.set_f1(_shader_program_id, value, variable_name);
		}
	}

	bool import_shader_variable(std::vector<std::string>& lines, int& line_number) override {
		std::string line;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		variable_type_id = stoi(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		variable_name = line;
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		active_variable = stoi(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		active_variable_step = stoi(line);
		// Following values of data type of shader uniform variable
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		value = stof(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		variable_step = stof(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		min_value = stof(line);
		line_number++;
		line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
		max_value = stof(line);

		return true;
	}

	bool export_shader_variable(std::fstream& stream) override {
		stream << variable_type_id	   << std::endl;
		stream << variable_name		   << std::endl;// Need to export as a const char* type to avoid trailing nulls at end of std::string type
		stream << active_variable	   << std::endl;
		stream << active_variable_step << std::endl;
		stream << value				   << std::endl;
		stream << variable_step		   << std::endl;
		stream << min_value			   << std::endl;
		stream << max_value			   << std::endl;

		return true;
	}

protected:
private:
};

#pragma once
