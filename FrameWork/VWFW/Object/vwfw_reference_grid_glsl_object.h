#pragma once

#include <FrameWork/AFW/Application/afw_global.h>

#include "../Object/vwfw_reference_grid.h"
#include "Widgets/vwfw_reference_grid_widget.h"

#define SCENE_CATEGORY_REFGRID "refgrid"

#define REF_GRID_ENTITY_OBJECT_DATA_TYPE_ID 40
#define SUB_CATEGORY_TYPE_ID_SCENE_REF_GRID_OBJECT 1200

class reference_grid_glsl_object_class : public vwfw_object_base_class {
public:
	reference_grid_glsl_object_class() {}
	~reference_grid_glsl_object_class() {
		delete_object();
	}

	oglfw_ref_grid_class *ref_grid = nullptr;

	oglfw_entity_object_geometry_base_class *geometry = nullptr;
	oglfw_shader_class* shader = nullptr;

	bool initialise_object() override {
		OBJECT_ENTITY_ID_DATA_TYPE object_data_type         = REF_GRID_ENTITY_OBJECT_DATA_TYPE_ID;
		OBJECT_ENTITY_ID_DATA_TYPE object_category_type     = REF_GRID_ENTITY_OBJECT_DATA_TYPE_ID;
		OBJECT_ENTITY_ID_DATA_TYPE object_sub_category_type = SUB_CATEGORY_TYPE_ID_SCENE_REF_GRID_OBJECT;

		return define_object();
	}

	bool display_object_ui() override {
		//camera_poperties_widget.display(this, name);
		vwfw_reference_grid_glsl_widget.display(ref_grid);

		return true;
	};

	bool define_object() {
		ref_grid = new oglfw_ref_grid_class;
		geometry = ref_grid;

		if (!geometry) { return false; }

		create_scene_ref_grid_object();

		return true;
	}

	void delete_object() {
		delete ref_grid;
		ref_grid = nullptr;
		delete geometry;
		geometry = nullptr;
	}

	bool prepare_to_render_object() override {
//printf("vwfw_plane_object_class : prepare_to_render_object 000\n");
		if (!geometry->shader) {
			printf("reference_grid_glsl_class : prepare_object_shader : shader undefined\n");
			return false;
		}

		object_shader_program_id = geometry->shader->get_program();
		if (object_shader_program_id < 0) {
			printf("reference_grid_glsl_class : prepare_object_shader : could not get shader program\n");
			return false;
		}

		geometry->shader->use();
		return true;
	}

	bool render_object() override {
		geometry->render_geometry();
		return true;
	}

	bool create_scene_ref_grid_object() {
		if (!define_initial_shader_program()) {
			std::cout << "ref_grid_object_class:: create_scene_ref_grid_object :: !define_initial_shader_program() !!!!! : " << std::endl;
			return false;
		}

		geometry->initialise_geometry_data();

		if (geometry->shader) {
			if (!geometry->shader->shader_compile_successful) {
std::cout << "ref_grid_object_class:: create_scene_ref_grid_object:ref_grid  Shaders not loaded !!!!! : " << std::endl;
//std::string s = "jjjj\n";
//cout << s << std::endl;
std::cout << geometry->shader->compile_log << std::endl;
std::cout << "ref_grid_object_class:: create_scene_ref_grid_object:ref_grid  Shaders not loaded !!!!! END : " << std::endl;
			}
			else {
std::cout << " Shaders loaded ^^^^^ : " << geometry->shader->program << " : " << std::endl;
std::cout << "ref_grid_object_class:: create_scene_ref_grid_object:  ref_grid Shaders loaded ^^^^^ : " << std::endl;
//cout << entity_object03->geometry->shader->compile_log << std::endl;
				return true;
			}
		}
		else {
			std::cout << "ref_grid_object_class:: create_scene_ref_grid_object:  ref_grid Shader not created : " << std::endl;
			return false;
		}

		return true;

	}

	bool update_object_shader_data(int shader_id) override {
		if (shader_id < 0) {
			std::cout << "oglfw_camera_base_class::update_shader_uniforms : shader_id < 0 " << shader_id << std::endl;
			return false;
		}

		geometry->update_geometry_uniforms();

		return true;
	}

	bool define_initial_shader_program() {
		oglfw_shader_class* shader = geometry->shader;// +++++
		bool shaders_loaded = false;

//printf("define_initial_shader_program :Vertex glsl file %s\n"   , shader_material->default_vertex_shader_file_pathname.string().c_str() );
//printf("define_initial_shader_program :Geometry glsl file %s\n" , shader_material->default_point_shader_file_pathname.string().c_str());
//printf("define_initial_shader_program :Fragment glsl file %s\n" , shader_material->default_fragment_shader_file_pathname.string().c_str());

		if (shader == NULL) {
			shader = geometry->create_shader();
		}
		else {
			if (geometry->has_internal_shader()) {
				geometry->delete_shader();
				shader = geometry->create_shader();

				if (shader == NULL) {
					//if (log_panel != NULL) log_panel->code_log.AddLog("ERROR : Could not create shader program.\n");
					printf("ERROR :define_initial_shader_program : Could not create shader program.\n");
					return false;
				}
			}
		}

		geometry->initialise_geometry_data();// Critical to have this function initialted or nothing will be displayed using a geometry shader.

		GLuint sprogram = shader->create_glsl_shader_program("VWAssets/Shaders/grid_vert.glsl", "VWAssets/Shaders/grid_geometry.glsl", "VWAssets/Shaders/grid_frag.glsl");// +++++++++++
		//GLuint sprogram = shader->create_glsl_shader_program("assets/shaders/grid_vert.glsl", "", "assets/shaders/grid_frag.glsl");// +++++++++++
		if (sprogram == 0) {
			printf("Failed to create initial reference grid shader program\n");

			// For some strange c++ thing, the compilor gives error expected an identifier if have LogLevel::ERROR confusing as this does not occur else where
			afw_globalc::get_current_logger()->log(LogLevel::DEBUGG, shader->compile_log);

			return false;
		}
//else {
//	printf(" define_initial_shader_program ###### Create shader program\n");
	//shader_material->shader_program_id = shader->get_program();
	//if (log_panel != NULL) log_panel->application_log.AddLog("INFO : Shader program created of ID : %i\n", shader_material->shader_program_id);

//}

		return true;
	}

private:
	vwfw_reference_grid_glsl_widget_class vwfw_reference_grid_glsl_widget;
};

