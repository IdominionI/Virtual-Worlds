#pragma once

#include <typeinfo>

//#include "../Object/vwfw_object.h"

#include "../Object/vwfw_camera_object.h"
#include "../Object/vwfw_global_light_object.h"

#include "../Object/vwfw_plane_object.h"

#include "../Object/vwfw_reference_grid_glsl_object.h"

#include <Source/Application/Module_HCP_Voxel/Object/hcp_voxel_object.h>
#include <Source/Application/Module_Hex_Surface/Object/hex_surface_object.h>

// ---------- Add other objects here as required ------------------

enum class scene_entity_type_enum { none, variable, object, function, _operator };

class vwfw_scene_class {
public:
	vwfw_scene_class() {}
	~vwfw_scene_class() { delete_all_scene_objects(); }

	
	vwfw_camera_object_class				scene_camera;
	vwfw_global_light_class					scene_global_light;
	reference_grid_glsl_object_class		reference_grid_glsl;//++++

	std::vector<vwfw_object_base_class*>    scene_objects = {};



	vwfw_object_base_class* scene_root_object = nullptr;

	bool add_scene_object(vwfw_object_base_class *object) {
		if (!object) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add scene object : Object undefined\n");
			return false;
		}

		std::string s = object->name;
printf("vwfw_scene_class : add_scene_object name : %s\n", s.c_str());

		object->id = object_id_key.get_available_id_key();
		scene_objects.push_back(object);

		if (!scene_root_object) {
			scene_root_object = object;
		}

		return true;
	}

	vwfw_object_base_class *duplicate_scene_object(data_type_id object_id) {
		vwfw_object_base_class *object_to_duplicate = get_scene_object(object_id);

		if (!object_to_duplicate) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add scene object duplicate : Object undefined\n");
			return nullptr;
		}

		std::string duplicate_name = object_to_duplicate->name;
		duplicate_name = duplicate_name.append("_");
//printf("vwfw_scene_class : duplicate_scene_object name 0000: %s\n", duplicate_name.c_str());

		if (object_of_name_exists(duplicate_name)) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add scene object duplicate : Object with auomatic duplicate name " + duplicate_name + "exists\n");
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Rename existing object with name " + duplicate_name + " before attempt to duplicate scene object\n");
			return nullptr;
		}

//printf("vwfw_scene_class : duplicate_scene_object 1111 : %s\n", duplicate_name.c_str());
		// Find scene object derived class type and create a new derived class assigning it a new name and id key
		switch(object_to_duplicate->object_data_type){
			case VWFW_TEST_OBJECT_DATA_TYPE_ID : {
				vwfw_test_object* duplicate_test_object = new vwfw_test_object;
				duplicate_test_object->initialise_object();

				//duplicate_object
				if (duplicate_test_object->copy_object(object_to_duplicate)) {
					if(add_scene_object(duplicate_test_object)) {
						return duplicate_test_object;
					}
				}
				break; 
			}
		
		}
		return nullptr;
	}

	bool delete_scene_object(vwfw_object_base_class* object) {
		for (int i = 0; i < scene_objects.size(); i++) {
			if (scene_objects[i]->id == object->id) {
				object_id_key.assign_free_id_key(object->id);
				delete scene_objects[i];
				scene_objects.erase(scene_objects.begin() + i);
				return true;
			}
		}
		return false;
	}

	bool delete_scene_object(data_type_id object_id) {
		for (int i = 0; i < scene_objects.size(); i++) {
			if (scene_objects[i]->id == object_id) {
				object_id_key.assign_free_id_key(object_id);
				delete scene_objects[i];
				scene_objects.erase(scene_objects.begin() + i);
				return true;
			}
		}
		return false;
	}

	void delete_all_scene_objects() {
		for (int i = scene_objects.size() - 1; i <= 0; i--) {
			object_id_key.assign_free_id_key(scene_objects[i]->id);
			delete scene_objects[i];
			scene_objects.erase(scene_objects.begin() + i);
		}
	}

	vwfw_object_base_class *get_scene_object(data_type_id object_id) {
		for (vwfw_object_base_class *scene_object : scene_objects) {
			if (scene_object->id == object_id) {
				return scene_object;
			}
		}
		return nullptr;
	}

	bool object_of_name_exists(std::string object_name) {
		for (vwfw_object_base_class* scene_object : scene_objects) {
//printf("vwfw_scene_class : object_of_name_exists name 0000: %i :  %s : %i :  %s\n", scene_object->name.size(), scene_object->name.c_str(), object_name.size() ,object_name.c_str());

			if (scene_object->name == object_name) {
//printf("vwfw_scene_class : object_of_name_exists name 1111: %s : %s\n", scene_object->name.c_str(), object_name.c_str());
				return true;
			}
		}
		return false;
	}

protected:

private:
	id_key_manager_class<unsigned int> object_id_key;// Must have data type unsigned int and defined outside of tree class otherwise node id not assigned correctly 

};