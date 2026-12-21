#pragma once

#include <string>
#include <vector>
#include <filesystem>

#include <FrameWork/AFW/ImGUI/ImGuiEx/imgui_widgets.h>

#include "../../Core/vwfw_data_types.h"

#include "../../Editor/vwfw_glsl_editor.h"


struct shader_source_code_base_struct_type {
	bool activate_for_compilation = false;

	shader_file_type_enum shader_file_type = shader_file_type_enum::undefined;

	std::string			  shader_source_code	    = "";
	std::filesystem::path glsl_shader_file_pathname = "";

	bool source_code_pathname_defined(){
		if (glsl_shader_file_pathname.empty()) { return false; }
		if (!glsl_shader_file_pathname.has_filename()) { return false; }
		if (!std::filesystem::exists(glsl_shader_file_pathname.string())) {return false;}

		return true;
	}

	bool source_code_defined() {
		if (shader_source_code.empty()) { return false; }
		return true;
	}
};

class shader_code_base_class : public shader_source_code_base_struct_type {
public:
	shader_code_base_class(){}
	~shader_code_base_class(){}


	bool create_new_shader_code_file(shader_file_type_enum _shader_file_type, std::string shader_source_code_filename = "Untitled") {
		if (shader_file_type == shader_file_type_enum::undefined) {
			vwDialogs::display_error_message("Edit shader source code", "ERROR : \n Shader source code file type to edit is undefined. \nEdit shader source code aborted");
			return false;
		}

		glsl_shader_file_pathname = shader_source_code_filename;
		shader_file_type          = _shader_file_type;

		vwfw_glsl_editor.initialise(shader_file_type, glsl_shader_file_pathname.string());
		vwfw_glsl_editor.display_glsl_editor();
		return true;
	}

	bool edit_soure_code() {
		if (shader_file_type == shader_file_type_enum::undefined) {
			vwDialogs::display_error_message("Edit shader source code", "ERROR : \n Shader source code file type to edit is undefined. \nEdit shader source code aborted");
			return false;
		}

		vwfw_glsl_editor.file_pathname = glsl_shader_file_pathname;
		vwfw_glsl_editor.file_type = shader_file_type;

		vwfw_glsl_editor.initialise(shader_file_type, glsl_shader_file_pathname.string());
		vwfw_glsl_editor.load_text_to_edit(shader_source_code);
		vwfw_glsl_editor.display_glsl_editor();
	}

	bool edit_shader_code_file(shader_file_type_enum _shader_file_type, std::filesystem::path shader_source_code_file_pathname) {
		glsl_shader_file_pathname = shader_source_code_file_pathname;
		shader_file_type		  = _shader_file_type;

		return edit_file_source_code();
	}

	bool edit_file_source_code() {
		if (!source_code_pathname_defined()) {
			vwDialogs::display_error_message("Edit shader source code", "ERROR : \n Shader source code file pathname to edit is undefined or does not exist. \nEdit shader source code aborted");
			return false;
		}

		if (shader_file_type == shader_file_type_enum::undefined) {
			vwDialogs::display_error_message("Edit shader source code", "ERROR : \n Shader source code file type to edit is undefined. \nEdit shader source code aborted");
			return false;
		}

		vwfw_glsl_editor.file_pathname = glsl_shader_file_pathname;
		vwfw_glsl_editor.file_type     = shader_file_type;

		if (!vwfw_glsl_editor.load_file(glsl_shader_file_pathname)) {
			vwDialogs::display_error_message("Edit shader source code", "ERROR : \n Could not load shader source code file to edit. \nEdit shader source code aborted");
			return false;
		}

		vwfw_glsl_editor.initialise(shader_file_type, glsl_shader_file_pathname.string());
		vwfw_glsl_editor.display_glsl_editor();
	}


	bool display_ui_activated(std::string label, float x_pos = 10.0f, float y_pos = 10, id_type id = 0) {
		text(label.c_str(), x_pos, y_pos);
		if (ex_button(glsl_shader_file_pathname.filename().string() + "##" + std::to_string(id), x_pos + 80, y_pos, 190, 20)) {
			display_shader_code_edit_dialogue = true;
		}

		if (display_shader_code_edit_dialogue) { display_ui_shader_code_edit_dialogue(); }

		if (display_shader_code_editor) { if (!vwfw_glsl_editor.display_glsl_editor()) { display_shader_code_editor = false; } }

		return true;
	}

	bool display_ui_shader_code_edit_dialogue() {
//printf("shader_code_base_class : display_ui_shader_code_edit_dialogue\n");
		if (display_shader_code_edit_dialogue) {
			ImGui::OpenPopup("Shader Code");

			if (ImGui::BeginPopup("Shader Code"))
			{
					if (ImGui::MenuItem("Edit Shader File")) {
//printf("shader_code_base_class: display_ui_shader_code_edit_dialogue :Edit Shader File %s\n",glsl_shader_file_pathname.string().c_str());
						if(vwfw_glsl_editor.load_file(glsl_shader_file_pathname)){
							vwfw_glsl_editor.initialise(shader_file_type, glsl_shader_file_pathname.filename().string());
							display_shader_code_editor = true;
						}
						else {
//printf("shader_code_base_class: display_ui_shader_code_edit_dialogue : Could not load file %s to Edit Shader File\n", glsl_shader_file_pathname.string().c_str());
						}
						display_shader_code_edit_dialogue = false;
					}

					if (ImGui::MenuItem("New Shader")) {
//printf("shader_code_base_class: display_ui_shader_code_edit_dialogue :New Shader\n");
						if (display_shader_code_editor) {
							vwfw_glsl_editor.new_file();
						}
						else {
							vwfw_glsl_editor.initialise(shader_file_type);
							display_shader_code_editor = true;
						}
					}

					if (ImGui::MenuItem("Import a Shader File")) {
//printf("shader_code_base_class: display_ui_shader_code_edit_dialogue :Import a Shader File\n");
						display_shader_code_edit_dialogue = false;						
					}

					if (ImGui::MenuItem("Ignore")) {
//printf("shader_code_base_class: display_ui_shader_code_edit_dialogue :Ignore\n");
						display_shader_code_edit_dialogue = false;			
					}

				ImGui::EndPopup();
			}
		}

		return true;
	}

protected:

private:
	bool display_shader_code_edit_dialogue = false;
	bool display_shader_code_editor = false;

	vwfw_glsl_editor_class vwfw_glsl_editor;
};

class shader_category_manager_class {
public:
	shader_category_manager_class() {}
	~shader_category_manager_class() {}

	id_type id = INVALID_ID;
	shader_category_type_enum shader_category = shader_category_type_enum::undefined;
	std::string shader_category_s = "undefined";

	std::vector<shader_code_base_class*> shaders = {};

	bool initialise(shader_category_type_enum _shader_category) {
		shader_category = _shader_category;

		if (shader_category == shader_category_type_enum::undefined) {
			return false;
		}

		switch(shader_category) {
			case shader_category_type_enum::point_cloud:{ define_point_cloud_shaders(); break; }
			case shader_category_type_enum::geometry:   { define_geometry_shaders(); break; }
			case shader_category_type_enum::mesh:       { define_mesh_shaders(); break; }
			case shader_category_type_enum::compute:    { define_compute_shaders(); break; }
		}

		return true;
	}

	void display(float x_pos = 10,	float y_pos = 10) {

		switch(shader_category) {
			case shader_category_type_enum::point_cloud:{ display_point_cloud_shaders(x_pos,y_pos); break; }
			case shader_category_type_enum::geometry:   { display_geometry_shaders(x_pos, y_pos); break; }
			case shader_category_type_enum::mesh:       { display_mesh_shaders(x_pos, y_pos); break; }
			case shader_category_type_enum::compute:    { display_compute_shaders(x_pos, y_pos); break; }
		}
	}

	void display_point_cloud_shaders(float x_pos, float y_pos) {
		if (shaders.size() < 2) return;

		shaders[0]->display_ui_activated("vertex : ", x_pos, y_pos, 0);
		shaders[1]->display_ui_activated("Pixel  : ", x_pos, y_pos+30, 1);
	}

	void display_geometry_shaders(float x_pos, float y_pos) {
		if (shaders.size() < 3) return;

		shaders[0]->display_ui_activated("vertex   : ", x_pos, y_pos, 0);
		shaders[1]->display_ui_activated("Geometry : ", x_pos, y_pos+30, 1);
		shaders[2]->display_ui_activated("Pixel    : ", x_pos, y_pos +60, 2);
	}

	void display_mesh_shaders(float x_pos, float y_pos) {
		if (shaders.size() < 2) return;

		shaders[0]->display_ui_activated("vertex : ", x_pos, y_pos, 0);
		shaders[1]->display_ui_activated("Pixel  : ", x_pos, y_pos + 30, 1);
	}

	void display_compute_shaders(float x_pos, float y_pos){
		if (shaders.size() < 1) return;

		shaders[0]->display_ui_activated("Compute : ", x_pos, y_pos, 0);
	}

	bool define_shader_file(shader_file_type_enum shader_file_type, std::filesystem::path glsl_shader_file_pathname) {
		for (shader_code_base_class *shader : shaders) {
			if(shader->shader_file_type == shader_file_type){
				shader->glsl_shader_file_pathname = glsl_shader_file_pathname;
				return true;
			}
		}

		return false;
	}

	shader_code_base_class* get_shader_of_file_type(shader_file_type_enum shader_file_type) {
		for (shader_code_base_class* shader : shaders) {
			if (shader->shader_file_type == shader_file_type) {
				return shader;
			}
		}

		return nullptr;
	}

protected:

private:

	// Order of following should not change 
	void define_point_cloud_shaders() {
		define_shader(shader_file_type_enum::vertex_shader);
		define_shader(shader_file_type_enum::pixel_shader);

		shader_category_s = "Point Cloud";
	}

	void define_geometry_shaders() {
		define_shader(shader_file_type_enum::vertex_shader);
		define_shader(shader_file_type_enum::geometry_shader);
		define_shader(shader_file_type_enum::pixel_shader);

		shader_category_s = "Geometry";
	}

	void define_mesh_shaders() {
		define_shader(shader_file_type_enum::vertex_shader);
		define_shader(shader_file_type_enum::pixel_shader);

		shader_category_s = "Mesh";
	}

	void define_compute_shaders() {
		define_shader(shader_file_type_enum::compute_shader);

		shader_category_s = "Compute";
	}

	void define_shader(shader_file_type_enum shader_file_type) {
		shader_code_base_class* shader = new shader_code_base_class;
		shader->shader_file_type = shader_file_type;
		shaders.push_back(shader);
	}
};