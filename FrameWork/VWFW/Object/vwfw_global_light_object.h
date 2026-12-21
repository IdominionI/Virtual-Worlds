#pragma once

#include <FrameWork/OGLFW/Shader/oglfw_shader.h>

#include "vwfw_object.h"

#include "Widgets/global_light_widget.h"

#define GLOBAL_LIGHT_ENTITY_OBJECT_DATA_TYPE_ID 20

class vwfw_global_light_class : public vwfw_object_base_class, public ofLight {
public:
	vwfw_global_light_class() {}
	~vwfw_global_light_class() {}

	bool initialise_object() override {
		OBJECT_ENTITY_ID_DATA_TYPE object_data_type			= GLOBAL_LIGHT_ENTITY_OBJECT_DATA_TYPE_ID;
		OBJECT_ENTITY_ID_DATA_TYPE object_category_type		= CATEGORY_TYPE_ID_SCENE_MANDATORY_OBJECT;
		OBJECT_ENTITY_ID_DATA_TYPE object_sub_category_type = INVALID_ID;

		mandatory_scene_object = true;
		display_object = false;

		// Components needed here
		// translation component
		// shader component

		return true;
	}

	bool display_object_ui() override {
		global_light_parameters_widget.display(this);

		for (vwfw_component_base_class* component : components) {


		}

		return true;
	};

	bool update_object_shader_data(int shader_id) override {

		if (shader_id < 0) {
			std::cout << "oglfw_camera_base_class::update_shader_uniforms : shader_id < 0 " << shader_id << std::endl;
			return false;
		}

		oglfw_shader_class shader;

		//shader.set_vec3(shader_id, global_light_parameters_widget.lighting_dir_vector, "lighting_direction");
		shader.set_vec3(shader_id, get_light_direction(), "lighting_direction");

		shader.set_vec4(shader_id, getAmbientColor(), "light_color");

		//shader.set_f1(shader_id, global_ambience, "global_ambience");

		shader.set_f1(shader_id, get_light_intensity(), "lighting_intensity");

		return false;
	}

protected:

private:
	global_light_parameters_widget_class global_light_parameters_widget;

};