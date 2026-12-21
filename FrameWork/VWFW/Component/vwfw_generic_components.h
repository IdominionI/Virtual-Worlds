#pragma once

#include "vwfw_component.h"
#include "imgui.h"

class vwfw_testi_component_class : public vwfw_component_value_base_class<int> {
public:
	vwfw_testi_component_class() { assign_component_data_type_id(); }
	~vwfw_testi_component_class() {}

	void assign_component_data_type_id() override { component_data_type_id = DATA_TYPE_ID_INT; };

	bool display_component_ui() override { 
		//printf("Test UI int component : dataType %i : value %i\n", component_data_type_id, get_value<int>());
		ImGui::Spacing();
		//ImGui::Text("integer test"); ImGui::SameLine();
		ImGui::SliderInt("Integer test",&value,0,100,"%3i");

		return true; 
	}

	bool copy_component_data(vwfw_component_base_class *component_to_copy) override { 
		if (!component_to_copy) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add duplicate component : Component to duplicate undefined\n");
			return false;
		}

		if (component_to_copy->component_data_type_id != DATA_TYPE_ID_INT) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add duplicate component : Component to duplicate is of incompatible data type\n");
			return false;
		}

		vwfw_testi_component_class *dpo = static_cast<vwfw_testi_component_class*>(component_to_copy);

		value = dpo->value;
		
		return true;
	}

private:
};

class vwfw_testf_component_class : public vwfw_component_value_base_class<float> {
public:
	vwfw_testf_component_class() { assign_component_data_type_id(); }
	~vwfw_testf_component_class() {}

	void assign_component_data_type_id() override { component_data_type_id = DATA_TYPE_ID_FLOAT; };

	bool display_component_ui() override { 
//printf("vwfw_testf_component_class: dataType %i : value %f\n", component_data_type_id, value);
		ImGui::Spacing();

		ImGui::SliderFloat("Float test", &value, 0.0f, 100.0f, "%3.3f");

		return true;
	}

	bool copy_component_data(vwfw_component_base_class* component_to_copy) override {
		if (!component_to_copy) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add duplicate component : Component to duplicate undefined\n");
			return false;
		}

		if (component_to_copy->component_data_type_id != DATA_TYPE_ID_FLOAT) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add duplicate component : Component to duplicate is of incompatible data type\n");
			return false;
		}

		vwfw_testf_component_class* dpo = static_cast<vwfw_testf_component_class*>(component_to_copy);

		value = dpo->value;

		return true;
	}

private:
};

class vwfw_translate_component_class : public vwfw_component_value_base_class<glm::vec3> {
public:
	vwfw_translate_component_class() { assign_component_data_type_id(); }
	~vwfw_translate_component_class() {}

	void assign_component_data_type_id() override { component_data_type_id = DATA_TYPE_ID_VEC3; };

	bool display_component_ui() override {
		//glm::vec3 vec3 = get_value<glm::vec3>();

		ImGui::Spacing();
		ImGui::Text("Position"); ImGui::SameLine();
		//if (ImGui::DragFloat3("##P", (float*)&position_, 0.01f, -FLT_MAX, FLT_MAX)) set_local_position(position_);
		if (ImGui::DragFloat3("##P", (float*)&value, 0.01f, -FLT_MAX, FLT_MAX)) set_local_position(value);

		//printf("Test UI translate component : dataType %i : x %f : y %f : z %f\n", component_data_type_id, get_value<glm::vec3>().x, get_value<glm::vec3>().y, get_value<glm::vec3>().z);

		return true; 
	}

	bool copy_component_data(vwfw_component_base_class* component_to_copy) override {
		if (!component_to_copy) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add duplicate component : Component to duplicate undefined\n");
			return false;
		}

		if (component_to_copy->component_data_type_id != DATA_TYPE_ID_VEC3) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add duplicate component : Component to duplicate is of incompatible data type\n");
			return false;
		}

		vwfw_translate_component_class* dpo = static_cast<vwfw_translate_component_class*>(component_to_copy);

		value = dpo->value;

		return true;
	}

	void set_local_position(const glm::vec3& position)
	{
		position_ = position;
		//markForUpdate();
	}

private:

	glm::vec3 position_ = {0.0f,0.0f,0.0f};
	//glm::quat rotation_ = { 0.0f,0.0f,0.0f,0.0f };;
	//glm::vec3 scale_    = { 1.0f,1.0f,1.0f };;

};