#pragma once

#include <fstream>
#include <vector>

//#include "../Core/vwfw_atttributes.h"

#include <FrameWork/AFW/Graphics/afw_node_base.h>

#include "../Core/vwfw_data_types.h"

#define COMPONENT_BLOCK_START "{"
#define COMPONENT_BLOCK_END   "}"

class vwfw_object_base_class;

id_key_manager_class<unsigned int> component_id_key;// Must have data type unsigned int and defined outside of tree class otherwise node id not assigned correctly 

//enum class component_animation_action_enum {none=0, increment=1, decrement=2, execute=3};

//struct component_animation_track_struct_type {
//	int animation_component_id = -1;
//	std::string animation_component_parameter_name = "";
//	int animation_component_parameter_id  = -1;
//};

class vwfw_component_base_class : public afw_entity_information_base_struct_type {
public:
	vwfw_component_base_class() {}
	~vwfw_component_base_class() {
		delete_all_sub_components(this);
	}

	int   animation_frame = 0;
	float animation_time  = 0.0f;

	COMPONENT_ENTITY_ID_DATA_TYPE component_data_type_id = INVALID_ID;
	COMPONENT_ENTITY_ID_DATA_TYPE component_entity_type = INVALID_ID;

	virtual bool initialise_component() { return true; }
	virtual bool display_component_ui() { return true; }
	virtual bool copy_component_data(vwfw_component_base_class *component_to_copy) { return false; }
	virtual bool execute_component_function() { return false; }

	virtual bool export_component(std::fstream &stream) { return false; }
	virtual bool import_component(std::vector<std::string>& lines, int& line_number) { return false; }

	virtual bool get_update_geometry_data_flag_status() { return false; }
	virtual void set_update_geometry_data_flag_status(bool value) { }

	//virtual bool define_animation_timeline() { return false; }
	virtual void animation_action() {}

	vwfw_object_base_class* object = nullptr;;
	std::vector<vwfw_component_base_class*> sub_components = {};

	vwfw_component_base_class* create_new_sub_component(std::string name) {
		if (have_sub_component_with_name(name)) {
			return nullptr;
		}

		vwfw_component_base_class* vwfw_sub_component = new vwfw_component_base_class;

		vwfw_sub_component->id = component_id_key.get_available_id_key();
		sub_components.push_back(vwfw_sub_component);
		return vwfw_sub_component;
	}

	bool add_sub_component(vwfw_component_base_class* component) {
		if (have_sub_component_with_name(component->name)) {
			return false;
		}

		component->id = component_id_key.get_available_id_key();
		sub_components.push_back(component);
		return true;
	}

	bool delete_sub_component(data_type_id sub_component_id) {
		for (int i = 0; i < sub_components.size(); i++) {
			if (sub_components[i]->id == sub_component_id) {
				component_id_key.assign_free_id_key(sub_component_id);
				delete sub_components[i];
				sub_components.erase(sub_components.begin() + i);
				return true;
			}

			if (sub_components[i]->delete_sub_component(sub_component_id)) {
				return true;
			}
		}
		return false;
	}

	bool delete_sub_component(std::string name) {
		for (int i = 0; i < sub_components.size(); i++) {
			if (sub_components[i]->name == name) {
				component_id_key.assign_free_id_key(sub_components[i]->id);
				delete sub_components[i];
				sub_components.erase(sub_components.begin() + i);
				return true;
			}

			if (sub_components[i]->delete_sub_component(name)) {
				return true;
			}
		}
		return false;
	}

	// !!!!!! Not yet Tested !!!!!!!!!
	void delete_all_sub_components(vwfw_component_base_class* component) {
		for (int i = component->sub_components.size() - 1; i >= 0; i--) {
			sub_components[i]->delete_all_sub_components(sub_components[i]);

			component_id_key.assign_free_id_key(sub_components[i]->id);
			delete sub_components[i];
			if (component) { component->sub_components.erase(component->sub_components.begin() + i); }
		}
	}

	vwfw_component_base_class* get_sub_component(data_type_id sub_component_id) {
		for (int i = 0; i < sub_components.size(); i++) {
			vwfw_component_base_class* sub_component = sub_components[i];
			if (sub_component->id == sub_component_id) { return sub_component; }

			sub_component = sub_component->get_sub_component(sub_component_id);
			if (sub_component) { return sub_component; }
		}

		return nullptr;
	}

	vwfw_component_base_class* get_sub_component(std::string  sub_component_name) {
		for (int i = 0; i < sub_components.size(); i++) {
			vwfw_component_base_class* sub_component = sub_components[i];
			if (sub_component->name == sub_component_name) { return sub_component; }

			sub_component = sub_component->get_sub_component(sub_component_name);
			if (sub_component) { return sub_component; }
		}

		return nullptr;
	}

	bool have_sub_component_with_name(std::string  sub_component_name) {
		for (int i = 0; i < sub_components.size(); i++) {
			vwfw_component_base_class* sub_component = sub_components[i];
			if (sub_component->name == sub_component_name) { return true; }

			sub_component = sub_component->get_sub_component(sub_component_name);
			if (sub_component) { return true; }
		}

		return false;
	}


protected:

private:


};

template <typename T>
class vwfw_component_value_base_class : public vwfw_component_base_class {
public:
	vwfw_component_value_base_class() {}
	~vwfw_component_value_base_class() {}

	virtual void assign_component_data_type_id() = 0;
	//virtual void assign_component_data_type_id() { component_data_type_id = INVALID_ID; };

	//template<typename T>
	void assign_value(T value_to_assign, COMPONENT_ENTITY_ID_DATA_TYPE value_data_type_id) {
		value = value_to_assign;
		component_data_type_id = value_data_type_id;
	}

	//template<typename T>
	void assign_value(T value_to_assign) {
		value = value_to_assign;
	}

	//template<typename T>
	T get_value() {
		return value;
	};

	//private:
	T value;
};
