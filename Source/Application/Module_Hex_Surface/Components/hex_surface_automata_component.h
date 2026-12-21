#pragma once

#include <FrameWork/VWFW/Component/vwfw_component.h>

#include "../Editor/hex_surface_automata_widget.h"

#define COMPONENT_DATA_TYPE_ID_HEX_SURFACE_AUTOMATA   511
#define COMPONENT_ENTITY_TYPE_ID_HEX_SURFACE_AUTOMATA 1011

class hex_surface_automata_component_class : public vwfw_component_base_class, public  hex_surface_automata_widget_class<hex_surface_data_type> {
public:
	hex_surface_automata_component_class() {}
	~hex_surface_automata_component_class() {}

	bool initialise_hex_surface_autmata_component(hex_surface_object_data_class *_hex_surface_object_data) {
		if (!_hex_surface_object_data) {

			return false;
		}

		hex_surface_object_data = _hex_surface_object_data;

		return initialise_component();
	}

	bool initialise_component() override {
		component_data_type_id = COMPONENT_DATA_TYPE_ID_HEX_SURFACE_AUTOMATA;
		component_entity_type  = COMPONENT_ENTITY_TYPE_ID_HEX_SURFACE_AUTOMATA;

		name        = "Hex Surface Automata Rules Editor";
		description = "Hex Surface Automata rules editor";

		return true;
	}

	bool display_component_ui() override {
		if (ImGui::CollapsingHeader("Hex surface Automata Rules Editor")) {
			ImGui::BeginChild("hexach");
				display_ui(hex_surface_object_data);
			ImGui::EndChild();
		}
		return true;
	}

	bool get_update_geometry_data_flag_status() override {
if(update_geometry_data) printf("hex_surface_automata_component_class : get_update_geometry_data_flag_status :update_geometry_data\n");
		return update_geometry_data;
	}

	void set_update_geometry_data_flag_status(bool value) override {
		update_geometry_data = value;
	}

	void animation_action() override {
		automata_animation_action(hex_surface_object_data, animation_frame, animation_time);
	}

private:
	hex_surface_object_data_class *hex_surface_object_data = nullptr;
};
