#pragma once

#include "../Component/vwfw_component.h"

#include <FrameWork/AFW/Graphics/afw_node_base.h>
#include <FrameWork/AFW/Tools/afw_id_key_manager.h>

#include "../Core/vwfw_data_types.h"

//#if !defined(IMGUI_DEFINE_MATH_OPERATORS)
//#define IMGUI_DEFINE_MATH_OPERATORS
//#endif
//#include "../Animation/vwfw_animation_timeline.h" // +++++++++++

class vwfw_animation_timeline_base_class; // Need this to avoid circular referencing 

class vwfw_object_base_class : public afw_entity_information_base_struct_type {
public:
	vwfw_object_base_class() {}
	~vwfw_object_base_class() {
		delete_all_components();
		// If have object hierachy this would have delete all sub objects here as well
	}

	OBJECT_ENTITY_ID_DATA_TYPE object_data_type         = INVALID_ID;
	OBJECT_ENTITY_ID_DATA_TYPE object_category_type     = INVALID_ID;
	OBJECT_ENTITY_ID_DATA_TYPE object_sub_category_type = INVALID_ID;

	bool mandatory_scene_object = false;

	bool  display_object           = true;
	GLint object_shader_program_id = INVALID_ID;

	// Consider following if objects can consist of being in a hierachy of parent-child form
	//vwfw_object_base_class                *parent = nullptr;
	//std::vector<vwfw_object_base_class *>  children = {};
	std::vector<vwfw_component_base_class*> components = {};

	virtual bool initialise_object() { return false; }
	virtual bool define_geometry_data() { return false; }// ++++
	//virtual void delete_object() {}// ++++

	virtual bool display_object_ui() { return true; };

	virtual bool copy_object(vwfw_object_base_class *object) { return false; }

	virtual bool prepare_to_render_object() { return false; }
	virtual bool render_object() { return false; }

	virtual bool add_object_to_animation_timline(vwfw_animation_timeline_base_class &vwfw_animation_timeline){ return false; } // +++++++++++
	virtual bool animate_object() { return false; }

	virtual bool update_object_data() { return false; }
	virtual bool update_object_shader_data(int shader_id) { return false; }

	virtual void clear_shader_variables() {}
	virtual void update_shader() {}
	virtual void update_shader_variables() {}

	virtual void processInput(GLFWwindow *window, gflw_event_struct_type &glfw_event) {}

	virtual bool save_object() { return false; }
	virtual bool import_object() { return false; }

	vwfw_component_base_class* get_component(data_type_id component_id) {
		for (vwfw_component_base_class* component : components) {
			if (component->id == component_id) return component;
			// have a recursive functionality for sub components?????
		}

		return nullptr;
	}

	vwfw_component_base_class* get_component(std::string  component_name) {
		for (vwfw_component_base_class* component : components) {
			if (component->name == component_name) return component;
			// have a recursive functionality for sub components?????
		}

		return nullptr;
	}

	bool have_component_with_name(std::string  component_name) {
		for (vwfw_component_base_class* component : components) {
			if (component->name == component_name) return true;
			// have a recursive functionality ?????
		}

		return false;
	}

	bool have_component_with_id(data_type_id component_id) {
		for (vwfw_component_base_class* component : components) {
			if (component->id == component_id) return true;
			// have a recursive functionality ?????
		}

		return false;
	}

	bool add_component(vwfw_component_base_class* object_component) {
		if (!object_component) {
			// error message
printf("vwfw_object_base_class : !object_component\n");

			return false;
		}

		if (have_component_with_name(object_component->name) || have_component_with_id(object_component->id)) {
			// error message
printf("vwfw_object_base_class : object component allready exists %s : %i  \n", object_component->name.c_str(), object_component->id);
			return false;
		}

		object_component->object = this;
		object_component->id = component_id_key_manager.get_available_id_key();
printf("vwfw_object_base_class : add_component %s : %i  \n", object_component->name.c_str(), object_component->id);
		components.push_back(object_component);

		return true;
	}

	bool delete_component(std::string  component_name) {
		for (int i = components.size() - 1; i >= 0; i--) {
			if (components[i]->name == component_name) {
				component_id_key_manager.assign_free_id_key(components[i]->id);
				delete components[i];
				components.erase(components.begin() + i);
				return true;
			}
		}

		return false;
	}

	bool delete_component(data_type_id component_id) {
		for (int i = components.size() - 1; i >= 0; i--) {
			if (components[i]->id == component_id) {
				component_id_key_manager.assign_free_id_key(components[i]->id);
				delete components[i];
				components.erase(components.begin() + i);
				return true;
			}
		}

		return false;
	}

	void delete_all_components() {
		for (int i = components.size() - 1; i >= 0; i--) {
			component_id_key_manager.assign_free_id_key(components[i]->id);
			delete components[i];
			components.erase(components.begin() + i);
		}
	}

protected:

private:
	id_key_manager_class<unsigned int> component_id_key_manager;


};