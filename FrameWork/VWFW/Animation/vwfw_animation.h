#pragma once
#include <vector>

#include <FrameWork/VWFW/Component/vwfw_component.h>

#include <FrameWork/VWFW/ImTimeline/VWFW/vwfw_section_group.h>

typedef std::pair<int, int>     animation_frame_interval_type;
typedef std::pair<float, float> animation_time_interval_type;

enum class animation_action_enum { none, step_forward, step_back, play, reverse_play, stop, pause, record, cycle };

struct animation_data_struct_type {
	animation_action_enum animation_action = animation_action_enum::none;
	int animation_action_extra = 0;

	int   current_frame = 0;
	float current_time = 0.0f;

	int   begin_frame = 0;
	int   end_frame   = 100;

	int   previous_frame = 0;
	float previous_time = 0.0f;

	float frames_per_second = 24.0f;
	float seconds_per_frame = 1.0f / 24.0f;

	int   frame_step = 1;
	float time_step = 1.0f / 24.0f;

	void update(int frame) {
		previous_frame = current_frame;
		previous_time = current_time;
		current_frame = frame;
		current_time = calc_current_time();
	}

	float calc_current_time() {
		return time_duration_from_frames(current_frame);
	}

	int calc_current_frame() {
		return no_frames_in_timeI(current_time);
	}

	float time_duration_from_frames(int number_frames) {
		return float(number_frames) / frames_per_second;
	}

	float no_frames_in_timeR(float time) {
		return abs(frames_per_second / time);
	}

	int no_frames_in_timeI(float time) {
		return int(floor(no_frames_in_timeR(time)));
	}

	int frame_step_interval() {
		return current_frame - previous_frame;
	}

	float get_seconds_per_frame() {
		return 1.0f / frames_per_second;
	}

	float time_step_interval() {
		//std::cout << "animation_data_struct_type:time_step_interval : 0000 : " << current_frame << ":" << previous_frame << ":" << seconds_per_frame << "::" << float(current_frame - previous_frame) * seconds_per_frame << std::endl;
		return float(current_frame - previous_frame) * get_seconds_per_frame();
	}
};

enum class animation_keyframe_interpolation_type_enum { step, linear }; // others to be added later

typedef std::pair <vwfw_timeline_group_class *, vwfw_object_base_class*> animation_timeline_object_link_type;
typedef std::pair < vwfw_timeline_group_class*, vwfw_component_base_class*> animation_timeline_component_link_type;

struct animation_timeline_link_struct_type {
	animation_timeline_object_link_type animation_timeline_object_link;

	std::vector<animation_timeline_component_link_type> animation_timeline_component_links = {};

	bool add_animation_timeline_component_link(animation_timeline_component_link_type timeline_component_link) {
		for (animation_timeline_component_link_type animation_timeline_component_link : animation_timeline_component_links) {
			if (animation_timeline_component_link.second == timeline_component_link.second) {
				return false; // Hava an existing timeline component 
			}
		}

		animation_timeline_component_links.push_back(timeline_component_link);
		return true;
	}

	bool remove_animation_timeline_component_link(animation_timeline_component_link_type animation_timeline_component_link) {
		for (int i = animation_timeline_component_links.size()-1; i > 0;i--) {
			if (animation_timeline_component_links[i].second == animation_timeline_component_links[i].second) {
				animation_timeline_component_links.erase(animation_timeline_component_links.begin() + i);
				return true; 
			}
		}

		return false;
	}

	animation_timeline_component_link_type get_animation_timeline_component_link(std::string component_name) {
		for (animation_timeline_component_link_type animation_timeline_component_link : animation_timeline_component_links) {
			if (animation_timeline_component_link.second->name == component_name) {
				return animation_timeline_component_link;
			}
		}

		animation_timeline_component_link_type animation_timeline_component_link = { nullptr,nullptr };
		return animation_timeline_component_link;// Null pointer return
	}

	int get_animation_timeline_component_link_index(std::string component_name) {
		for (int i = 0; i< animation_timeline_component_links.size(); i ++) {
			if (animation_timeline_component_links[i].second->name == component_name) {
				return i;
			}
		}

		return -1;
	}

};

struct animation_interval_struct {
public:
	//int interval_id = -1; not sure will be needed

	bool interval_active = true;

	animation_frame_interval_type frame_interval;
	animation_time_interval_type  time_interval;

	void update_time_interval(animation_data_struct_type animation_data) { // called only when frame interval is changed externally
		time_interval.first = animation_data.time_duration_from_frames(frame_interval.first);
		time_interval.second = animation_data.time_duration_from_frames(frame_interval.second);
	}

	void update_frame_interval(animation_data_struct_type animation_data) { // called only when time interval is changed externally
		frame_interval.first = animation_data.no_frames_in_timeI(time_interval.first);
		frame_interval.second = animation_data.no_frames_in_timeI(time_interval.second);
	}

	bool frame_inside_interval(int frame) {
		return(frame >= frame_interval.first && frame <= frame_interval.second);
	}

	bool time_inside_interval(float time) {
		return(time >= time_interval.first && time <= time_interval.second);
	}

private:
};
