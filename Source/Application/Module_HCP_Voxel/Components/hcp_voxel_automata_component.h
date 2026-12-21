#pragma once

#include <FrameWork/VWFW/Component/vwfw_component.h>


#include <Source/Application/Module_HCP_Voxel/Object/hcp_voxel_object.h>

#include "../Editor/hcp_voxel_automata_widget.h"


#define COMPONENT_DATA_TYPE_ID_HCP_VOXEL_AUTOMATA   510
#define COMPONENT_ENTITY_TYPE_ID_HCP_VOXEL_AUTOMATA 1010

class hcp_voxel_automata_component_class : public vwfw_component_base_class, public  hcp_surface_automata_widget_class<voxel_data_type> {
public:
	hcp_voxel_automata_component_class() {}
	~hcp_voxel_automata_component_class() {}

	bool initialise_hcp_voxel_autmata_component(hcp_voxel_object_data_class *_hcp_voxel_object_data) {
		if (!_hcp_voxel_object_data) {

			return false;
		}

		hcp_voxel_object_data = _hcp_voxel_object_data;

		return initialise_component();
	}

	bool initialise_component() override {
		component_data_type_id = COMPONENT_DATA_TYPE_ID_HCP_VOXEL_AUTOMATA;
		component_entity_type  = COMPONENT_ENTITY_TYPE_ID_HCP_VOXEL_AUTOMATA;

		name        = "HCP Voxel Automata Rules Editor";
		description = "HCP Voxel Automata rules editor";

		return true;
	}

	bool display_component_ui() override {
		if (ImGui::CollapsingHeader("HCP Voxel Automata Rules Editor")) {
			ImGui::BeginChild("hcpARch");
				display_ui(hcp_voxel_object_data);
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
		automata_animation_action(hcp_voxel_object_data, animation_frame, animation_time);
	}

private:
	hcp_voxel_object_data_class *hcp_voxel_object_data = nullptr;
};