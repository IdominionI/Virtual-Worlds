#pragma once

#include "vwfw_animation.h"

#include <ThirdParty/ImGui/imgui_docking/imgui.h>
#include <ThirdParty/ImGui/imgui_docking/imgui_internal.h>

#include <FrameWork/VWFW/ImTimeline/ImTimeline.h>
#include <FrameWork/VWFW/ImTimeline/VWFW/vwfw_section_group.h>


class vwfw_animation_widget_class : public animation_manager_class {
public:
	vwfw_animation_widget_class() {}
	~vwfw_animation_widget_class() {}

	void display_ui() {

		display_timeline_controls();

		if (bInit == false) {
			const int CATEGORY_SWEETS_ID = 0;
			const int CATEGORY_DRINKS_ID = 1;
			const int CATEGORY_FOOD_ID = 3;

			mTimeline.AddNewNode(CATEGORY_SWEETS_ID, 10, 30, "Pudding");
			mTimeline.AddNewNode(CATEGORY_DRINKS_ID, 20, 40, "Coffee");
			//mTimeline.AddNewNode(CATEGORY_DRINKS_ID, 45, 60, "Cafe Latte", std::make_shared<CustomNodeTest>());
			mTimeline.AddNewNode(CATEGORY_DRINKS_ID, 45, 60, "Cafe Latte");
			mTimeline.AddNewNode(CATEGORY_FOOD_ID, 25, 70, "Pasta");

			mTimeline.SetTimelineName(CATEGORY_SWEETS_ID, "Sweets");
			mTimeline.SetTimelineName(CATEGORY_FOOD_ID, "Food");
			mTimeline.SetTimelineName(CATEGORY_DRINKS_ID, "Drinks");
			auto& displayProps = mTimeline.GetSectionDisplayProperties(CATEGORY_DRINKS_ID);
			displayProps.mHeight = 70.0f;

			mTimeline.SetMaxFrame(140);

			mTimeline.SetTimelineHeight(CATEGORY_DRINKS_ID, 70.0f);

			bInit = true;
		}

		ImGui::Separator();


		mTimeline.DrawDebugGUI();
		
		mTimeline.hovered_node = nullptr;

		mTimeline.DrawTimeline();
		if (mTimeline.hovered_section && !mTimeline.hovered_node) {
//printf("Section hovered %i, %i\n", mTimeline.hovered_section->timeline_section_hovered, mTimeline.hovered_section->mID);

			if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
				mTimeline.selected_section = mTimeline.hovered_section;
				if(mTimeline.selected_section){
printf("Selected time line LLL %i\n", mTimeline.selected_section->mID);
				}
			}

			if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
				mTimeline.selected_section = mTimeline.hovered_section;
				if(mTimeline.selected_section){
printf("Selected time line RRR %i\n", mTimeline.selected_section->mID);
				}
			}

		}

		if (mTimeline.hovered_node) {
//printf("Node hovered %s : %i\n", mTimeline.hovered_node->displayText.c_str(), mTimeline.hovered_node->GetSection());
			if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
				mTimeline.selected_node = mTimeline.hovered_node;
				if(mTimeline.selected_node){
printf("Selected node LLL %i : %s \n", mTimeline.selected_node->GetSection(), mTimeline.selected_node->displayText.c_str());
				}
			}

			if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
				mTimeline.selected_node = mTimeline.hovered_node;
				if(mTimeline.selected_node){
printf("Selected node RRR %i : %s \n", mTimeline.selected_node->GetSection(), mTimeline.selected_node->displayText.c_str());
				}
			}
		}

		// Displaying timeline as a child window creates problems that cannot be resolved.
//		float ww = ImGui::GetWindowWidth();
//printf("display_ui() %f \n", ww);
		//if(ImGui::BeginChild("TestChild", {0,0}, ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY, ImGuiWindowFlags_None)) {
		//if(ImGui::BeginChild("TestChild", { ww,0}, ImGuiChildFlags_ResizeX| ImGuiChildFlags_ResizeY, ImGuiWindowFlags_None)) {
		//	vwfw_timeline_section_group.display_timeline_group();
		//	ImGui::EndChild();
		//}
		

		perforn_animation();
	}

	// ==========================================================================================

	void display_timeline_controls() {
		//float x_pos = timeline_data.wsize.x / 2.0f - 85.0f;
		float x_pos = 100;
		float y_pos = 0.0f;

		//float x_pos = x_pos + 90;
		text("Animation Controls", x_pos + 20, y_pos);
		y_pos += 20;

		if (ex_button(ICON_FA_CARET_LEFT "###vaupbb", x_pos, y_pos, 40, 23)) {
			reverse_animation();
		}

		if (ex_button(ICON_FA_STOP "###vausb", x_pos + 43, y_pos, 40, 23)) {
			stop_animation();
		}

		if (ex_button(ICON_FA_CIRCLE "###vaurb", x_pos + 86, y_pos, 40, 23)) {//ICON_FA_CIRCLE - ICON_FA_RECORD_VINAL
			record_animation();
		}

		if (ex_button(ICON_FA_PLAY "###vaupfb", x_pos + 129, y_pos, 40, 23)) {
			play_animation();
		}

		y_pos += 30;

		if (ex_button(ICON_FA_STEP_BACKWARD "###vausbb", x_pos, y_pos, 40, 23)) {
			perform_animation_backward_step();
		}

		if (ex_button(ICON_FA_PAUSE "###vauppb", x_pos + 43, y_pos, 40, 23)) {
			pause_animation();
		}

		if (ex_button(ICON_FA_RETWEET "###vaurpb", x_pos + 86, y_pos, 40, 23)) {
			cycle_animation();
		}

		if (ex_button(ICON_FA_STEP_FORWARD "###vausfb", x_pos + 129, y_pos, 40, 23)) {
			perform_animation_forward_step();
		}

		//y_pos += 30;

		//text("Zoom factor", x_pos - 170, y_pos);
		//float_input_delta("###zf0", timeline_data.zoom, 1.0f, x_pos - 90, y_pos, 60, ICON_FA_CARET_UP"###zf0u", ICON_FA_CARET_DOWN"###zf0d");
		//if (timeline_data.zoom < 1.0f) timeline_data.zoom = 1.0f;
		//if (float(timeline_data.end_frame - timeline_data.start_frame) / timeline_data.zoom < 2.0f)
		//	timeline_data.zoom = float(timeline_data.end_frame - timeline_data.start_frame) / 2.0f;
		//timeline_data.zoom = floorf(timeline_data.zoom);

		//text("Current frame :", x_pos, y_pos);
		//integer_input("###acf", timeline_data.current_frame, x_pos + 110, y_pos, 60);

		//text("Step Increment", x_pos + 185, y_pos);
		//integer_input_delta("###si0", timeline_data.frame_step_increment, 1, x_pos + 290, y_pos, 60, ICON_FA_CARET_UP"###si0u", ICON_FA_CARET_DOWN"###si0d");
		//if (timeline_data.frame_step_increment < 1) timeline_data.frame_step_increment = 1;
		//if (timeline_data.frame_step_increment > (timeline_data.end_frame - timeline_data.start_frame) / 2) timeline_data.frame_step_increment = (timeline_data.end_frame - timeline_data.start_frame) / 2;
	
	}

	void reverse_animation() {
		//std::cout <<"animation_timeline_panel_class:reverse_animation 000 : reverse_animation\n";
		animation_play = false;
		animation_stopped = false;

		if (!animation_reverse_play) {
			setup_play();
			animation_reverse_play = true;
			animation_play_setup = true;
			animation_settings.previous_frame = mTimeline.get_current_timestamp();
			animation_settings.animation_action = animation_action_enum::reverse_play;
		}

		if (animation_paused) // needs testing
			animation_play_setup = false; // Needed if user pauses play and then recomences play by pressing play

		animation_paused = false;
	}

	void play_animation() {
//std::cout <<"animation_timeline_panel_class:play_animation 000 : animation play\n";
		animation_reverse_play = false;
		animation_stopped      = false;

		if (!animation_play) {
			setup_play();
			animation_play       = true;
			animation_play_setup = true;
			animation_settings.previous_frame   = mTimeline.get_current_timestamp();
			animation_settings.animation_action = animation_action_enum::play;
		}

		if (animation_paused)// needs testing
			animation_play_setup = false; // Needed if user pauses play and then recomences play by pressing play

		animation_paused = false;
	}


	void cycle_animation() {
//std::cout <<"animation_timeline_panel_class:cycle_animation 000 : cycle_animation\n";
		animation_repeat = !animation_repeat;
		play_animation();
	}

	void record_animation() {
//std::cout <<"animation_timeline_panel_class:record_animation 000 : record_animation\n";
		// not yet decided if this is to be permitted or done in the timeline editor
	}


	void perform_animation_backward_step() {
		s32 current_timestamp = mTimeline.get_current_timestamp();

		if (current_timestamp > animation_settings.begin_frame) {
			mTimeline.set_current_timestamp(current_timestamp - 1);

			animation_settings.update(current_timestamp);

			// Add functions of decrememtal procedures here
		}

		setup_timeline_data();
		//if (!animation_range.frame_inside_interval(timeline_data.current_frame))  //current frame is outside defined timeline boundary
		//	return false;

		//animation_settings.animation_action = animation_action_enum::step_back;
		//animation_settings.frame_step = timeline_data.frame_step_increment;
		//animation_settings.previous_frame = timeline_data.current_frame;

		//if (!animation_range.frame_inside_interval(timeline_data.current_frame - timeline_data.frame_step_increment)) {//incremented frame is outside defined timeline boundary
		//	animation_settings.current_frame = animation_range.frame_interval.first;
		//	timeline_data.current_frame = animation_range.frame_interval.first;									 // Assign incremented frame to max timeline boundary
		//}
		//else {
		//	animation_settings.current_frame -= animation_settings.frame_step;
		//	timeline_data.current_frame -= timeline_data.frame_step_increment;
		//}

		//animate_current_frame(true);

	}

	void setup_play() {
		//std::cout <<"animation_timeline_panel_class:setup_play 000 : setup_play\n";
		animation_stopped = false;
		animation_paused  = false;

		setup_timeline_data();
	}

	void stop_animation() {
		//std::cout <<"animation_timeline_panel_class:stop_animation 000 : stop_animation\n";
		animation_stopped	   = true;
		animation_paused	   = false;
		animation_play		   = false;
		animation_repeat	   = false;
		animation_reverse_play = false;
		animation_record	   = false;

		animation_play_setup = false;

		animation_settings.animation_action = animation_action_enum::stop;

		setup_timeline_data();
	}

	void pause_animation() {
		animation_paused = !animation_paused;
	}

	void perform_animation_forward_step() {
		s32 current_timestamp = mTimeline.get_current_timestamp();

		//if (current_timestamp < mTimeline.GetMaxFrame()) {
		if (current_timestamp < animation_settings.end_frame) {
			mTimeline.set_current_timestamp(current_timestamp + 1);

			animation_settings.update(current_timestamp);
			// Add functions of incrememtal procedures here
		}


		// ******************
		setup_timeline_data();
		//if (!animation_range.frame_inside_interval(timeline_data.current_frame)) //current frame is outside defined timeline boundary
		//	return false;

		//animation_settings.animation_action = animation_action_enum::step_forward;
		//animation_settings.frame_step = timeline_data.frame_step_increment;
		//animation_settings.previous_frame = timeline_data.current_frame;

		//if (!animation_range.frame_inside_interval(timeline_data.current_frame + timeline_data.frame_step_increment)) {//incremented frame is outside defined timeline boundary
		//	animation_settings.current_frame = animation_range.frame_interval.second;
		//	timeline_data.current_frame = animation_range.frame_interval.second;									 // Assign incremented frame to max timeline boundary
		//}
		//else {
		//	animation_settings.current_frame += animation_settings.frame_step;
		//	timeline_data.current_frame += timeline_data.frame_step_increment;
		//}

		//animate_current_frame(true);

	}

	void setup_timeline_data() {
		animation_settings.current_frame      = animation_settings.current_frame;

		animation_range.frame_interval.first  = animation_settings.begin_frame;
		animation_range.frame_interval.second = animation_settings.end_frame;
	}

	// ==========================================================================================

	void perforn_animation() {
		if (animation_play) {
//std::cout <<"animation_timeline_panel_class:perforn_animation 000 : animation play : " << timeline_data.current_frame << ":" << timeline_data.end_frame << std::endl;
			if (mTimeline.get_current_timestamp() <= animation_settings.end_frame) {
//std::cout <<"animation_timeline_panel_class:perforn_animation AAAA : ! animation paused\n";
				if (!animation_paused) {
//std::cout <<"animation_timeline_panel_class:perforn_animation BBB : ! animation paused\n";

					setup_timeline_data();
					if (animation_range.frame_inside_interval(mTimeline.get_current_timestamp())) { //current frame is inside defined timeline boundary
						//animation_settings.frame_step       = timeline_data.frame_step_increment;
						animation_settings.frame_step       = 1;

						animate_current_frame(animation_play_setup);

						animation_settings.previous_frame = mTimeline.get_current_timestamp();

						if (animation_play_setup)
							animation_play_setup = false; // this needs to be set to prevent animation setup for every frame and only prform updates of data

						if(mTimeline.get_current_timestamp() >= animation_settings.end_frame) // have reached the end of the time line to perform animation frame functions
							stop_animation();
						else {
							if (!animation_range.frame_inside_interval(mTimeline.get_current_timestamp() + 1)) {//next frame is outside defined timeline boundary
								animation_settings.current_frame = animation_range.frame_interval.second;
								mTimeline.set_current_timestamp(animation_range.frame_interval.second);									// Assign incremented frame to max timeline boundary
							}
							else {
								animation_settings.current_frame += animation_settings.frame_step;
								mTimeline.set_current_timestamp(mTimeline.get_current_timestamp()+ animation_settings.frame_step);
							}
						}
					}
				}
//std::cout <<"animation_timeline_panel_class:perforn_animation 111 : animation play\n";
				if (mTimeline.get_current_timestamp() >= animation_settings.end_frame) {
//std::cout <<"animation_timeline_panel_class:perforn_animation 222 urrent_animation_frame >= end_frame\n";
					if (restore_animation_on_completion && !animation_repeat) { // Restore initial conditions of animation
						restore_initial_frame_conditions();
					} else {
//std::cout <<"animation_timeline_panel_class:perforn_animation 333\n";
						if (animation_repeat) {
//std::cout <<"animation_timeline_panel_class:perforn_animation 444\n";
							restore_initial_frame_conditions();
							animation_repeat = true;// because restore_initial_frame(); sets animation_repeat to false
							play_animation();
						}
					}
				}
			} else {
//std::cout <<"animation_timeline_panel_class:perforn_animation CCCC : ! animation stopped\n";
					stop_animation();
					mTimeline.set_current_timestamp(animation_settings.end_frame);
			}
		} else{
			if (animation_reverse_play) {
//std::cout <<"animation_timeline_panel_class:perforn_animation 000 : animation reverse play\n";
				if (mTimeline.get_current_timestamp() >= animation_settings.begin_frame) {
//printf("animation_reverse_play 000 ::current_animation_frame > start_frame %i : %i\n", current_animation_frame, start_frame);
					if (!animation_paused) {
//printf("animation_reverse_play 1111 ::\n");
						setup_timeline_data();
						if (animation_range.frame_inside_interval(mTimeline.get_current_timestamp())) { //current frame is inside defined timeline boundary
							animation_settings.frame_step = 1;

							animate_current_frame(animation_play_setup);

							animation_settings.previous_frame = mTimeline.get_current_timestamp();

							if (animation_play_setup)
								animation_play_setup = false; // this needs to be set to prevent animation setup for every frame and only prform updates of data

							if (mTimeline.get_current_timestamp() <= animation_settings.begin_frame) // have reached the start of the time line to perform animation frame functions
								stop_animation();
							else {
								if (!animation_range.frame_inside_interval(mTimeline.get_current_timestamp() - 1)) {//next frame is outside defined timeline boundary
									animation_settings.current_frame = animation_range.frame_interval.first;
									mTimeline.set_current_timestamp(animation_range.frame_interval.first);									// Assign decremented frame to min timeline boundary
								}
								else {
									animation_settings.current_frame -= animation_settings.frame_step;
									mTimeline.set_current_timestamp(mTimeline.get_current_timestamp() - 1);
								}
							}
						}
					}
//else
//std::cout << "animation_timeline_panel_class:perforn_animation 000 : animation paused reverse\n"; // Not yet implemented
				} else {
//std::cout <<"animation_timeline_panel_class:perforn_animation CCCC : ! animation stopped\n";
					stop_animation();
					mTimeline.set_current_timestamp(animation_settings.begin_frame);
				}
			} else{
				if (animation_record) { // Not yet implemented
//std::cout <<"animation_timeline_panel_class:perforn_animation 000 : animation record\n"; // Not yet implemented
					if (mTimeline.get_current_timestamp() <= animation_settings.end_frame) {
						if (!animation_paused) {
							// animation recoed code here
							mTimeline.set_current_timestamp(mTimeline.get_current_timestamp()+1);
						}
					} else {
//std::cout <<"animation_timeline_panel_class:perforn_animation CCCC : ! animation stopped\n";
						stop_animation();
						mTimeline.set_current_timestamp(animation_settings.end_frame);
					}
				}
			}
		}
	}

	void restore_initial_frame_conditions() {
		//std::cout << "animation_timeline_panel_class:restore_initial_frame_conditions 000 : restore_initial_frame_conditions\n";

		stop_animation();
		mTimeline.set_current_timestamp(animation_settings.begin_frame);
		animation_settings.current_frame = animation_settings.begin_frame;
		animation_settings.animation_action = animation_action_enum::none;
		restore_initial_frame();
	}

	void animate_current_frame(bool setup_frame) {
	}

private:
	ImTimeline::Timeline mTimeline = ImTimeline::Timeline();
	bool bInit = false;

	bool restore_animation_on_completion = false;

	bool animation_play         = false;
	bool animation_paused       = false;
	bool animation_reverse_play = false;
	bool animation_stopped      = false;
	bool animation_repeat       = false;
	bool animation_record       = false;

	bool animation_play_setup = false;

	animation_data_struct_type animation_settings;
	animation_interval_struct  animation_range;

	void restore_initial_frame() {
		//for (animation_object_basis_class animation_object : animation_objects) {
		//	animation_object.restore_initial_frame();
		//}
	}

};
