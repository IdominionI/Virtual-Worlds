#pragma once

//#include "vwfw_mesh_object.h"
#include <FrameWork/OGLFW/Objects/oglfw_plane.h>

#define MESH_ENTITY_OBJECT_DATA_TYPE_ID 30
#define SUB_CATEGORY_TYPE_ID_SCENE_PLANE_OBJECT 1100

class vwfw_plane_object_class : public vwfw_object_base_class {
public:
	vwfw_plane_object_class() {	}
	~vwfw_plane_object_class() { delete_object(); }

	oglfw_plane_class*                       plane    = nullptr;

	oglfw_entity_object_geometry_base_class *geometry = nullptr; // ++++++++++++
	oglfw_shader_class* shader = nullptr;

	bool initialise_object() override {
		OBJECT_ENTITY_ID_DATA_TYPE object_data_type         = MESH_ENTITY_OBJECT_DATA_TYPE_ID;
		OBJECT_ENTITY_ID_DATA_TYPE object_category_type     = CATEGORY_TYPE_ID_SCENE_MANDATORY_OBJECT;
		OBJECT_ENTITY_ID_DATA_TYPE object_sub_category_type = SUB_CATEGORY_TYPE_ID_SCENE_PLANE_OBJECT;

		return define_object();
	}

	bool display_object_ui() override {
		ImGui::Text("Test Mesh translate");

		for (vwfw_component_base_class* component : components) {


		}

		return true;
	};


	bool define_object() {
		plane    = new oglfw_plane_class;
		geometry = plane;

		if(!geometry){ return false; }

		if (!define_initial_shader_program()) {
			std::cout << "plane_object_class:: create_scene_plane_object :: !define_initial_shader_program() !!!!! : " << std::endl;
			delete_object();
			return false; 
		}

		geometry->initialise_geometry_data();

        return true;
	}

	void delete_object() {
		delete geometry;
		geometry = nullptr;
		delete shader;
		shader = nullptr;
	}

	bool render_object() override {
		plane->render_geometry();
		return true;
	}



	//************
	bool prepare_object_shader() {
		if (!shader) {
			printf("vwfw_plane_object_class : prepare_object_shader : shader undefined\n");
			return false;
		}

		object_shader_program_id = shader->get_program();
		if (object_shader_program_id < 0) {
			printf("vwfw_plane_object_class : prepare_object_shader : could not get shader program\n");
			return false;
		}

		shader->use();
		return true;
	}

	bool prepare_to_render_object() override {
//printf("vwfw_plane_object_class : prepare_to_render_object 000\n");
		if (!prepare_object_shader()) { return false; }

		return true;
	}
	//************

	bool define_initial_shader_program() {
		//oglfw_shader_class *shader = geometry->shader;// +++++
		shader = geometry->shader;// +++++
		bool shaders_loaded = false;

		if (!shader) {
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

		GLuint sprogram = shader->create_glsl_shader_program("VWAssets/Shaders/default_vert.glsl", "", "VWAssets/Shaders/default_frag.glsl");// +++++++++++
		if (sprogram == 0) {
			printf(" define_initial_shader_program !!!!!! Failed to create shader program\n");
			return false;
		}

		return true;
	}
 
private:


};