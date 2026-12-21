#pragma once

//#include <FrameWork/VWFW/ImTimeline/VWFW/vwfw_section_group.h>
#include <FrameWork/VWFW/Animation/vwfw_animation.h>
//#include <FrameWork/VWFW/Object/vwfw_object.h>

#define ANIMATION_ACTION_NONE_ID         0
#define ANIMATION_ACTION_INCREMENT_ID    1
#define ANIMATION_ACTION_DECREMENT_ID    2
#define ANIMATION_ACTION_EXECUTION_ID    3

class vwfw_animation_timeline_base_class {
public:
	vwfw_animation_timeline_base_class() {}
	~vwfw_animation_timeline_base_class() {}

	vwfw_timeline_group_class vwfw_timeline_group;

	std::vector<animation_timeline_link_struct_type *> animation_timeline_links; // Compiler complains if do not have vector of a pointer type
	
	//-------------------------------------------

	bool add_animation_object_link(vwfw_object_base_class *object) {
		if (!object) {
			// error message
			return false;
		}

		int group_id = vwfw_timeline_group.add_subgroup(object->name);
		if (group_id < 0) {
			// error message
			return false;
		}

		vwfw_timeline_group_class *object_subgroup = vwfw_timeline_group.get_subgroup(group_id);

		if (!object_subgroup) {
			// error message
			return false;
		}

		if (get_object_subgroup(object)) {
			// info message group for current object is already present
			return true; //as animation object link exists but do not want to add a new entry to animation_timeline_object_links
		}

		animation_timeline_link_struct_type *animation_timeline_link = new animation_timeline_link_struct_type;

		animation_timeline_link->animation_timeline_object_link = { object_subgroup ,object };

		animation_timeline_links.push_back(animation_timeline_link);

		return true;
	}

	bool remove_animation_object_link(vwfw_object_base_class *object) {
		if (!object) {
			// error message
			return false;
		}

		for (int i = animation_timeline_links.size() - 1; i > -1; i--) {
			if (animation_timeline_links[i]->animation_timeline_object_link.second == object) {
				vwfw_timeline_group_class *object_group = animation_timeline_links[i]->animation_timeline_object_link.first;

				vwfw_timeline_group.delete_subgroup(object_group->group_id);
				animation_timeline_links.erase(animation_timeline_links.begin() + i);
				return true;
			}
		}

		return false;
	}

	vwfw_timeline_group_class *get_object_subgroup(vwfw_object_base_class *object) {
		for (animation_timeline_link_struct_type *animation_timeline_link : animation_timeline_links){
			if (animation_timeline_link->animation_timeline_object_link.second == object) {
				return animation_timeline_link->animation_timeline_object_link.first;
			}
		}

		return nullptr;
	}

	int get_animation_timeline_links_object_index(vwfw_object_base_class *object) {
		for (int i = 0; i < animation_timeline_links.size(); i++) {
			if (animation_timeline_links[i]->animation_timeline_object_link.second == object) {
				return i;
			}
		}

		return INVALID_ID;
	}

	// No component can be a sub component so all components are a subgroup of parent object subgroup
	bool add_animation_object_component_link(vwfw_object_base_class *object,vwfw_component_base_class *component) {
		if (!object) {
			afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add object component : Object undefined\n");
			return false;
		}

		if (!component) {
			afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add object component : Component undefined\n");
			return false;
		}

		vwfw_timeline_group_class *object_subgroup = get_object_subgroup(object);

		if (!object_subgroup) {
			afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add object component : Object group " + object->name + " could not be found\n");
			return false;
		}

		int component_subgroup_id = object_subgroup->add_subgroup(component->name);
		if (component_subgroup_id < 0) {
			afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add object component : Object component " + component->name + " was not added to the timeline\n");
			return false;
		}

		vwfw_timeline_group_class* component_subgroup = object_subgroup->get_subgroup(component_subgroup_id);

		if (!component_subgroup) {
			afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add object component : Object component " + component->name + " could not be found in the timeline data\n");
			return false;
		}

		int object_index = get_animation_timeline_links_object_index(object);
		if (object_index == INVALID_ID) {
			afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add object component : Object index to add " + component->name + " was not found\n");
			return false;
		}

		if(!animation_timeline_links[object_index]->add_animation_timeline_component_link({ component_subgroup ,component })){
			afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add object component : " + component->name + " memory allocation failed\n");
			return false;
		}


printf("vwfw_animation_timeline_base_class : add_animation_object_component_link 999 %i  : %i \n", object_subgroup->group_id, component_subgroup->group_id);
		add_component_timeline_track(object_subgroup, component_subgroup);

		return true;
	}

	bool remove_animated_component_link(vwfw_object_base_class *object, vwfw_component_base_class *component) {
		if (!object) {
			// error message
			return false;
		}

		if (!component) {
			// error message
			return false;
		}

		vwfw_timeline_group_class* object_subgroup = get_object_subgroup(object);

		if (!object_subgroup) {
			// error message
			return false;
		}

		int index = get_animation_timeline_links_object_index(object);
		if (index == INVALID_ID) {
			// error message
			return false;
		}

		for (int i = animation_timeline_links[index]->animation_timeline_component_links.size() - 1; i > -1; i--) {
			if (animation_timeline_links[index]->animation_timeline_component_links[i].second == component) {
				animation_timeline_links[index]->animation_timeline_component_links.erase(animation_timeline_links[index]->animation_timeline_component_links.begin() + i);
				return true;
			}
		}

		return false;
	}

	bool add_component_timeline_track(vwfw_timeline_group_class* object, vwfw_timeline_group_class* component_subgroup) {
		if (!object) {
			afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add object component track : Object undefined\n");
			return false;
		}

		if (!component_subgroup) {
			afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add object component track : Component for object " + object->group_name + " undefined\n");
			return false;
		}

		int component_track_index = component_subgroup->get_subgroup_section("Track00");
		if (component_track_index > -1) {
			afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add object component timeline track for component "+ component_subgroup->group_name +" of object " + object->group_name + "\n It already exists");
			return false;
		}

		// Use following if whish to have an initial timeline track with a dfault time interval
		//int component_track_section_id = component_subgroup->define_new_group_section_id();
		//component_subgroup->add_new_node(component_track_section_id, "Track00", "Interval 00", 0, 10);

		int component_track_section_id = component_subgroup->define_new_group_section("Track00"); // Prefer to have an initial timeline track with no time interval

		sTimelineSection &TimelineSection = component_subgroup->GetTimelineSection(component_track_section_id);
printf("vwfw_animation_timeline_base_class : add_component_timeline_track 000 %i  : %i : %i %i\n", component_track_section_id, TimelineSection.mID, TimelineSection.group_id , component_subgroup->group_id);
		TimelineSection.group_id = component_subgroup->group_id;
printf("vwfw_animation_timeline_base_class : add_component_timeline_track 111 %i  : %i : %i %i\n", component_track_section_id, TimelineSection.mID, TimelineSection.group_id , component_subgroup->group_id);

		// Using this crashes the application as it doe not seen to assign a value here even though it worked in testing
		// Safest method is to use the above two lines at all times
		//component_subgroup->GetTimelineSection(component_track_section_id).group_id = component_subgroup->group_id; 

		return true;
	}

// ------------------------------------

	vwfw_component_base_class* get_componet_object_link(vwfw_timeline_group_class* object, vwfw_timeline_group_class* component) {
printf("vwfw_animation_timeline_base_class : get_componet_object_link 000\n");
		for (animation_timeline_link_struct_type *animation_timeline_link : animation_timeline_links) {
			//if (animation_timeline_link->animation_timeline_object_link.first->group_name == object->group_name) {
			if(animation_timeline_link->animation_timeline_object_link.first){
printf("vwfw_animation_timeline_base_class : get_componet_object_link 111 %s\n", animation_timeline_link->animation_timeline_object_link.first->group_name.c_str());
				if (animation_timeline_link->animation_timeline_object_link.first == object) {
					animation_timeline_component_link_type component_link = animation_timeline_link->get_animation_timeline_component_link(component->group_name);
					vwfw_component_base_class *object_component = component_link.second;
					if (object_component) {
printf("vwfw_animation_timeline_base_class : get_componet_object_link 222 %s\n", object_component->name.c_str());
						return object_component;
					}
				}
			}
		}

		return nullptr;
	}

	//-------------------------------------------

	int add_timeline_group(std::string group_name) {
		return vwfw_timeline_group.add_subgroup(group_name);
	}

	int add_timeline_subgroup(int group_id, std::string sub_group_name) {
		vwfw_timeline_group_class *sub_group = vwfw_timeline_group.find_subgroup(group_id);

		if(!sub_group) {
			//error message
			return -1;
		}

		return sub_group->add_subgroup(sub_group_name); 
	}

	int add_subgroup_section(int group_id, std::string section_name ) {
		vwfw_timeline_group_class* sub_group = vwfw_timeline_group.find_subgroup(group_id);

		if (!sub_group) {
			//error message
			return -1;
		}

		return sub_group->define_new_group_section(section_name);
	}

	int add_timeline_subgroup_node(int group_id, std::string section_name, std::string node_name, int start_frame, int end_frame) {
		vwfw_timeline_group_class *sub_group = vwfw_timeline_group.find_subgroup(group_id);

		if (!sub_group) {
			//error message
			return -1;
		}

		int section_id = sub_group->get_subgroup_section(section_name);

		if (section_id < 0) {
			section_id = timeline_section_id_key.get_next_available_id_key();
			if (section_id < 0) {
				// error mwssage
				return -1;
			}
		}

		sub_group->add_new_node(section_id, section_name, node_name, 20, 40);
		return section_id;
	}

	//-------------------------------------------
protected:

private:
};