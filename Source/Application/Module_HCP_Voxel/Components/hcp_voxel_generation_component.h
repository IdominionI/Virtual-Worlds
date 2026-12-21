#pragma once

#include <FrameWork/VWFW/Component/vwfw_component.h>

#include "../Editor/hcp_voxel_generation_widget.h"

//#include <FrameWork/VWFW/ImTimeline/VWFW/vwfw_section_group.h>
#include <FrameWork/VWFW/Animation/vwfw_animation_timeline.h>

#define COMPONENT_DATA_TYPE_ID_HCP_VOXEL_GENERATOR   500
#define COMPONENT_ENTITY_TYPE_ID_HCP_VOXEL_GENERATOR 1000

class hcp_voxel_generator_component_class : public vwfw_component_base_class, public hcp_voxel_generation_widget_class {
public:
	hcp_voxel_generator_component_class() {}
	~hcp_voxel_generator_component_class() {}

	vwfw_animation_timeline_base_class *vwfw_animation_timeline;

	bool initialise_hcp_voxel_generator_component(hcp_voxel_object_data_class *_hcp_voxel_object_data) {
		if (!_hcp_voxel_object_data) {

			return false;
		}

		hcp_voxel_object_data = _hcp_voxel_object_data;

		hcp_voxel_random_generator_widget.hcp_voxel_object_data = _hcp_voxel_object_data;
		cart_to_voxel_widget.hcp_voxel_object_data              = _hcp_voxel_object_data;
		hcp_voxel_compute_shader_editor.hcp_voxel_object_data   = _hcp_voxel_object_data;

		return initialise_component();
	}

	bool initialise_component() override {
		component_data_type_id = COMPONENT_DATA_TYPE_ID_HCP_VOXEL_GENERATOR;
		component_entity_type = COMPONENT_ENTITY_TYPE_ID_HCP_VOXEL_GENERATOR;

		name = "HCP Voxel Generator";
		description = "HCP Voxel Data Generation Methods";

		return true;
	}

	bool display_component_ui() override {
		if (ImGui::CollapsingHeader(name.c_str())) {
			ImGui::BeginChild("hpcgch");
			display_ui();
			if (generation_method_changed) {
				define_animation_timeline();
				generation_method_changed = false;
			}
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
printf("hcp_voxel_generator_component_class :: perform_compute_shader_animation %i : %f \n", animation_frame, animation_time);
		hcp_voxel_compute_shader_editor.animation_action(update_geometry_data, animation_frame, animation_time);
	}

	void perform_compute_random_number_animation() {
printf("hcp_voxel_generator_component_class :: perform_compute_random_number_animation %i : %f\n", animation_frame, animation_time);
		hcp_voxel_random_generator_widget.animation_action(update_geometry_data, animation_frame, animation_time);
	}

	void perform_mesh_loading_animation() {
printf("hcp_voxel_generator_component_class :: perform_mesh_loading_animation %i : %f\n", animation_frame, animation_time);
		cart_to_voxel_widget.animation_action(update_geometry_data, animation_frame, animation_time);
	}

	void define_animation_timeline() { // to be determined if needed and what needs to be done when changing generation methods
printf("hcp_voxel_generator_component_class :: define_animation_timeline\n");

	}

	// ++++++++++^

private:
};