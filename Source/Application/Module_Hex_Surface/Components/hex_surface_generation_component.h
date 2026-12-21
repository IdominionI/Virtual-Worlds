#pragma once

#include <FrameWork/VWFW/Component/vwfw_component.h>

#include "../Editor/hex_surface_generation_widget.h"

#define COMPONENT_DATA_TYPE_ID_HEX_SURFACE_GENERATOR   501
#define COMPONENT_ENTITY_TYPE_ID_HEX_SURFACE_GENERATOR 1001

class hex_surface_generator_component_class : public vwfw_component_base_class, public hex_surface_generation_widget_class {
public:
	hex_surface_generator_component_class() {}
	~hex_surface_generator_component_class() {}

	bool initialise_hex_surface_generator_component(hex_surface_object_data_class *_hex_surface_object_data) {
		if (!_hex_surface_object_data) {

			return false;
		}

		hex_surface_object_data = _hex_surface_object_data;

		hex_surface_random_generator_widget.hex_surface_object_data = _hex_surface_object_data;
		cart_to_voxel_widget.hex_surface_object_data                = _hex_surface_object_data;
		hex_surface_compute_shader_editor.hex_surface_object_data   = _hex_surface_object_data;

		return initialise_component();
	}

	bool initialise_component() override {
		component_data_type_id = COMPONENT_DATA_TYPE_ID_HEX_SURFACE_GENERATOR;
		component_entity_type  = COMPONENT_ENTITY_TYPE_ID_HEX_SURFACE_GENERATOR;

		name        = "Hex Surface Generator";
		description = "Hex Surface Data Generation Methods";

		return true;
	}

	bool display_component_ui() override {
		if (ImGui::CollapsingHeader(name.c_str())) {
			ImGui::BeginChild("hexgch");
			display_ui();
			ImGui::EndChild();
		}

		return true;
	}

	bool get_update_geometry_data_flag_status() override {
		return update_geometry_data;
	}

	void set_update_geometry_data_flag_status(bool value) override {
		update_geometry_data = value;
	}

	void animation_action() override {
		switch (generation_method) {
			case 0: { perform_compute_shader_animation();  break; }// change animation data to compute shader parameters
			case 1: { perform_compute_random_number_animation(); break; }// change animation data to random number generation
			case 2: { perform_mesh_loading_animation(); break; }// change animation data to loading mesh data
		}
	}

	void perform_compute_shader_animation() {
printf("hex_voxel_generator_component_class :: perform_compute_shader_animation %i : %f \n", animation_frame, animation_time);
		hex_surface_compute_shader_editor.animation_action(update_geometry_data, animation_frame, animation_time);
	}

	void perform_compute_random_number_animation() {
printf("hex_voxel_generator_component_class :: perform_compute_random_number_animation %i : %f\n", animation_frame, animation_time);
		hex_surface_random_generator_widget.animation_action(update_geometry_data, animation_frame, animation_time);
	}

	void perform_mesh_loading_animation() {
printf("hex_voxel_generator_component_class :: perform_mesh_loading_animation %i : %f\n", animation_frame, animation_time);
		cart_to_voxel_widget.animation_action(update_geometry_data, animation_frame, animation_time);
	}


private:
};