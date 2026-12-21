#pragma once

#include <fstream>

#include <string>
#include <vector>

#include "../../Core/vwfw_data_types.h"

class vwfw_shader_variable_comp_base_class {
public:
	vwfw_shader_variable_comp_base_class() {}
	~vwfw_shader_variable_comp_base_class() {}

	id_type     shader_id        = INVALID_ID;
	id_type     variable_id      = INVALID_ID;
	id_type     variable_type_id = INVALID_ID;
	std::string variable_name    = "";

	GLint shader_program_id = -1;

	bool active_variable      = false;
	bool active_variable_step = false;
	bool value_changed		  = false;

	bool is_compute_shader_variable = false;

	int   animation_frame  = 0;
	float animation_time   = 0.0f;

	void virtual ui_display() {}
	void virtual update_shader_variable_uniforms(GLint mshader_program_id) {}
	void virtual perform_shader_variable_increment_step() {}
	void virtual perform_shader_variable_decrement_step() {}

	bool virtual import_shader_variable(std::vector<std::string> &lines, int &line_number) { return false; }
	bool virtual export_shader_variable(std::fstream &stream) { return false; }

	void virtual initialise_shader_variable_values() {}

	void update_shader_animation_uniforms() {
printf("vwfw_int_shader_variable :: update_shader_variable_uniforms : %i : %i : %f\n",shader_program_id, animation_frame , animation_time);
		if (shader_program_id > -1) {
			shader.set_i1(shader_program_id, animation_frame, "frame");
			shader.set_f1(shader_program_id, animation_time,  "time");
		}
	}

protected:
	oglfw_shader_class shader;
private:

};

template <typename T>
struct vwfw_shader_variable_struct_type : public vwfw_shader_variable_comp_base_class {
	T    value;
	T    variable_step;
	T    min_value;
	T    max_value;

	void virtual initialise_shader_variable_values(T initial_value, T initial_variable_step,T initial_min_value,T initial_max_value) {}
};

