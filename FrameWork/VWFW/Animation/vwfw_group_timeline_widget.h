#pragma once

#include "vwfw_animation.h"

//#include <ThirdParty/ImGui/imgui_docking/imgui.h>
//#include <ThirdParty/ImGui/imgui_docking/imgui_internal.h>

#include <FrameWork/VWFW/ImTimeline/ImTimeline.h>
#include <FrameWork/VWFW/Animation/vwfw_animation_timeline.h>

class vwfw_animation_timeline_group_widget_class : public vwfw_animation_timeline_base_class {
public:
	vwfw_animation_timeline_group_widget_class() {}
	~vwfw_animation_timeline_group_widget_class() {}

	void display_ui() {
//printf("vwfw_animation_timeline_group_widget_class display_ui 000\n");
		ImGui::Begin("Animation Timeline");
		display_timeline_controls();
//printf("vwfw_animation_timeline_group_widget_class display_ui 111\n");
		//if (bInit == false) {
		//	vwfw_timeline_group.test_group_init();
		//	bInit = true;
		//}

		ImGui::Separator();

		//vwfw_timeline_group.DrawDebugGUI();
//printf("vwfw_animation_timeline_group_widget_class display_ui 2222\n");
		vwfw_timeline_group.draw_group_timeline();
//printf("vwfw_animation_timeline_group_widget_class display_ui 3333\n");

		if (vwfw_timeline_group.hovered_section && !vwfw_timeline_group.hovered_node && !node_popup && !section_popup) {
//printf("Section hovered %i, %i\n", vwfw_timeline_group.hovered_section->timeline_section_hovered, vwfw_timeline_group.hovered_section->mID);

			if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
				vwfw_timeline_group.selected_section = vwfw_timeline_group.hovered_section;
				display_node_data = false;
				node_popup = false;
				if (vwfw_timeline_group.selected_section) {
printf("Selected time line LLL %i : %i\n", vwfw_timeline_group.selected_section->group_id, vwfw_timeline_group.selected_section->mID);
				}
			}

			if (ImGui::IsMouseClicked(ImGuiMouseButton_Right) && !section_popup) {
				vwfw_timeline_group.selected_section = vwfw_timeline_group.hovered_section;
				display_node_data = false;
				if (vwfw_timeline_group.selected_section) {
printf("Selected time line RRR %i : %i\n", vwfw_timeline_group.selected_section->group_id, vwfw_timeline_group.selected_section->mID);
					selected_timeline_track = vwfw_timeline_group.selected_section;
					section_popup = true;
					node_popup = false;
				}
			}
		}

//printf("vwfw_animation_timeline_group_widget_class display_ui 555\n");
		if (vwfw_timeline_group.hovered_node && !node_popup && !section_popup) {
//printf("Node hovered %s : %i\n", vwfw_timeline_group.hovered_node->displayText.c_str(), vwfw_timeline_group.hovered_node->GetSection());
			if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
				vwfw_timeline_group.selected_node = vwfw_timeline_group.hovered_node;
				if (vwfw_timeline_group.selected_node) {
					display_node_data = true;
printf("Selected node LLL %i : %s \n", vwfw_timeline_group.selected_node->GetSection(), vwfw_timeline_group.selected_node->displayText.c_str());
				}

			}
//printf("vwfw_animation_timeline_group_widget_class display_ui 666\n");
			if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
				vwfw_timeline_group.selected_node = vwfw_timeline_group.hovered_node;
				if (vwfw_timeline_group.selected_node) {
printf("Selected node RRR %i : %s \n", vwfw_timeline_group.selected_node->GetSection(), vwfw_timeline_group.selected_node->displayText.c_str());
					selected_timeline_node = vwfw_timeline_group.selected_node;
					selected_node_track = vwfw_timeline_group.hovered_section;
					node_popup = true;
					display_node_data = false;
				}
			}
		}

//printf("vwfw_animation_timeline_group_widget_class display_ui 444\n");
		if (section_popup) {
			std::string section_popup_label = "Section " + vwfw_timeline_group.selected_section->mProps.mSectionName + "##" + std::to_string(vwfw_timeline_group.selected_section->mID);
//printf("Selected time line RRR 222 %s\n", popup_label.c_str());
			ImGui::OpenPopup(section_popup_label.c_str());

			//if (ImGui::BeginPopupContextItem(popup_label.c_str(), ImGuiPopupFlags_MouseButtonRight)) {
			if(ImGui::BeginPopupContextItem(section_popup_label.c_str(), ImGuiPopupFlags_None)){
				if (ImGui::BeginMenu("Section ... ##tm")) {
					if (ImGui::MenuItem("Add time interval")) {
printf("vwfw_animation_timeline_group_widget_class : display_ui : add Track \n");
						add_new_track_time_interval = true;
						selected_section_group_id = vwfw_timeline_group.selected_section->group_id;
						selected_track_id = vwfw_timeline_group.selected_section->mID;
						section_popup = false;
					}

					if (ImGui::MenuItem("Clear time intervals")) {
printf("vwfw_animation_timeline_group_widget_class : display_ui : clrar all track intervals \n");
						clear_all_time_intervals = true;
						selected_section_group_id = vwfw_timeline_group.selected_section->group_id;
						selected_track_id = vwfw_timeline_group.selected_section->mID;
						section_popup = false;
					}

					if (ImGui::MenuItem("Exit##ts")) {
printf("vwfw_animation_timeline_group_widget_class : display_ui : exit menu \n");
						add_new_track_time_interval = false;
						section_popup = false;
					}

					ImGui::EndMenu();
				}
				ImGui::EndPopup();
			}
			ImGui::CloseCurrentPopup();
		}

		if (node_popup) {
std::string node_popup_label = "Section " + vwfw_timeline_group.selected_section->mProps.mSectionName + "##" + std::to_string(vwfw_timeline_group.selected_section->mID);
			ImGui::OpenPopup(node_popup_label.c_str());

			if (ImGui::BeginPopupContextItem(node_popup_label.c_str(), ImGuiPopupFlags_None)) {
				if (ImGui::BeginMenu("Node ... ##tnm")) {
					if (ImGui::MenuItem("Delete Node")) {
printf("vwfw_animation_timeline_group_widget_class : display_ui : Delete track node \n");
						delete_track_node = true;
						node_popup = false;
					}

					if (ImGui::MenuItem("Exit##tn")) {
printf("vwfw_animation_timeline_group_widget_class : display_ui : exit menu \n");
						delete_track_node = false;
						node_popup = false;
					}

					ImGui::EndMenu();
				}
				ImGui::EndPopup();
			}
			ImGui::CloseCurrentPopup();

		}

		// =========================================================
//printf("vwfw_animation_timeline_group_widget_class display_ui 777\n");

		if (add_new_track_time_interval && selected_section_group_id > -1 && selected_track_id > -1) {
//printf("add_new_track_time_interval AAAA %i :  %i\n", selected_section_group_id, selected_track_id);
			if(define_new_track_time_interval(selected_section_group_id, selected_timeline_track)){
//printf("add_new_track_time_interval BBBB %i : %i\n",selected_section_group_id, selected_track_id);
printf("add_new_track_time_interval BBBB \n");
				add_new_track_time_interval = false;
				selected_timeline_track = nullptr;
				selected_section_group_id = -1;
				selected_track_id = -1;
			}
//printf("add_new_track_time_interval CCCC \n");
		}

		if (clear_all_time_intervals && selected_section_group_id > -1 && selected_track_id > -1) {
//printf("clear_all_track_time_intervals AAAA %i :  %i\n", selected_section_group_id, selected_track_id);
			clear_all_track_time_intervals(selected_section_group_id, selected_timeline_track);
//printf("clear_all_track_time_intervals BBBB \n");
			clear_all_time_intervals = false;
			selected_timeline_track = nullptr;
			selected_section_group_id = -1;
			selected_track_id = -1;
		}

		if (delete_track_node && selected_node_track) {
printf("delete_track_node AAAA %i :  %i : %i\n", selected_section_group_id, selected_node_track_id, selected_timeline_node->GetID());
			delete_selected_node(selected_node_track,selected_timeline_node);
			delete_track_node = false;
			selected_node_track = nullptr;
			selected_timeline_node = nullptr;
		}

//printf("vwfw_animation_timeline_group_widget_class display_ui 888\n");

		perforn_animation();
		ImGui::End();
	}

	// ==========================================================================================

	void display_timeline_controls() {
		float x_pos = 100;
		float y_pos = 30.0f;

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

		ImGui::SetNextItemWidth(100);
		if (ImGui::SameLine(150, 150); ImGui::InputInt("Fames/Second", &fps, 1, 5, ImGuiInputTextFlags_None)) {
			if (fps < 1) { fps = 1; }
			if (fps > 120) { fps = 120; }
		}
		//ImGui::DragInt("Fames/Second", &fps, 1.f, 0, 60);
		ImGui::SetNextItemWidth(100);
		ImGui::SameLine(350, 150);ImGui::DragInt("Min Display Frame", &vwfw_timeline_group.Timeline::mFrameMin, 1, 0, vwfw_timeline_group.Timeline::mFrameMax);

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




		ImGui::SameLine(150, 150);
		if (vwfw_timeline_group.Timeline::mMainPlayer) {
			s32 current_timestamp = vwfw_timeline_group.Timeline::mMainPlayer->GetCurrentTimestamp();
			ImGui::SetNextItemWidth(100);
			if (ImGui::DragInt("Current Frame", &current_timestamp, 1.f, 0, vwfw_timeline_group.mFrameMax)) {
				vwfw_timeline_group.Timeline::mMainPlayer->SetStartTimestamp(current_timestamp);
			}
		}
		ImGui::SameLine(350, 150);
		ImGui::SetNextItemWidth(100);
		ImGui::DragInt("Max Display Frame", &vwfw_timeline_group.Timeline::mFrameMax, 1, vwfw_timeline_group.Timeline::mFrameMin + 1);

		ImGui::SetNextItemWidth(100);
		ImGui::DragInt("Start Animation Frame", &vwfw_timeline_group.Timeline::start_animation_frame, 1, 0, vwfw_timeline_group.Timeline::end_animation_frame);
		ImGui::SameLine(150, 150);
		ImGui::SetNextItemWidth(100);
		ImGui::DragInt("End Animation Frame", &vwfw_timeline_group.Timeline::end_animation_frame, 1, vwfw_timeline_group.Timeline::start_animation_frame + 1, 100000);
		ImGui::SameLine(400, 150);
		ImGui::SetNextItemWidth(100);
		ImGui::SliderFloat("Scale", &vwfw_timeline_group.Timeline::mZoomLerpTarget, 1.f, 80.f);

		if (display_node_data && vwfw_timeline_group.selected_node && !node_popup) {
			ImGui::Text("Selected: Node Properties:");
	
			ImGui::Text("ID: %d |", vwfw_timeline_group.selected_node->GetID());
			ImGui::SameLine();
			ImGui::Text("Section: %d |", vwfw_timeline_group.selected_node->GetSection());
			ImGui::SameLine();
			ImGui::Text("Label: %s", vwfw_timeline_group.selected_node->displayText.c_str());
			
			ImGui::SetNextItemWidth(100);
			ImGui::DragInt("Start", &vwfw_timeline_group.selected_node->start,1,0, vwfw_timeline_group.selected_node->end-1);
			ImGui::SameLine(150,100);
			ImGui::SetNextItemWidth(100);
			if (ImGui::DragInt("End", &vwfw_timeline_group.selected_node->end, 1, vwfw_timeline_group.selected_node->start + 1)) {
				if (vwfw_timeline_group.selected_node->end < vwfw_timeline_group.selected_node->start + 1) {
					vwfw_timeline_group.selected_node->end = vwfw_timeline_group.selected_node->start + 1;
				}
			}

		}
	}

	void reverse_animation() {
		//std::cout <<"animation_timeline_panel_class:reverse_animation 000 : reverse_animation\n";
		animation_play = false;
		animation_stopped = false;

		if (!animation_reverse_play) {
			setup_play();
			animation_reverse_play = true;
			animation_play_setup = true;
			animation_settings.previous_frame = vwfw_timeline_group.get_current_timestamp();
			animation_settings.animation_action = animation_action_enum::reverse_play;
		}

		if (animation_paused) // needs testing
			animation_play_setup = false; // Needed if user pauses play and then recomences play by pressing play

		animation_paused = false;
	}

	void play_animation() {
		//std::cout <<"animation_timeline_panel_class:play_animation 000 : animation play\n";
		animation_reverse_play = false;
		animation_stopped = false;

		if (!animation_play) {
			setup_play();
			animation_play = true;
			animation_play_setup = true;
			animation_settings.previous_frame = vwfw_timeline_group.get_current_timestamp();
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
		s32 current_timestamp = vwfw_timeline_group.get_current_timestamp();

		if (current_timestamp > animation_settings.begin_frame) {
			vwfw_timeline_group.set_current_timestamp(current_timestamp - 1);

			animation_settings.update(current_timestamp);
			perform_animation_tasks();
		}
	}

	void setup_play() {
		//std::cout <<"animation_timeline_panel_class:setup_play 000 : setup_play\n";
		animation_stopped = false;
		animation_paused = false;

		setup_timeline_data();
	}

	void stop_animation() {
		//std::cout <<"animation_timeline_panel_class:stop_animation 000 : stop_animation\n";
		animation_stopped = true;
		animation_paused = false;
		animation_play = false;
		animation_repeat = false;
		animation_reverse_play = false;
		animation_record = false;

		animation_play_setup = false;

		animation_settings.animation_action = animation_action_enum::stop;

		setup_timeline_data();
	}

	void pause_animation() {
		animation_paused = !animation_paused;
	}

	void perform_animation_tasks() {
		s32 current_timestamp = vwfw_timeline_group.get_current_timestamp();

		//if (vwfw_timeline_group.get_current_timestamp() <= vwfw_timeline_group.GetMaxFrame()) {
		if (vwfw_timeline_group.get_current_timestamp() <= vwfw_timeline_group.end_animation_frame) {
			for (vwfw_timeline_group_class *object : vwfw_timeline_group.timeline_subgroups) {	// Each scene object
				if (object->active_group) {														// Each active scene object
					for (vwfw_timeline_group_class *component : object->timeline_subgroups) {	// each object component
						if (component->active_group) {											// each active object component
//							TimelineDataMap tracks = component->mTimelines;						// Component tracks :: do not use this method as application will crash
//							for (auto &track : tracks) {										// Each Component timeline track (one) :: use auto as actual datatype too long to type out
//printf("vwfw_animation_timeline_group_widget_class :: perform animation forward step 000 \n");
							for (auto &track : component->mTimelines) {							// Each Component timeline track (one) :: use auto as actual datatype too long to type out :: must have reference or app will crash
//printf("vwfw_animation_timeline_group_widget_class :: perform animation forward step 111 \n");
								if (track.second.timeline_section_active) {					    // Each active Component timeline track (one)
									ImDataController *nodes = track.second.mNodeData;			// Get list of timeline time intervals or nodes for timeline track
									if (nodes) {
										nodes->iterate([&](TimelineNode& node) {					// each timeline time intervals or nodes for timeline track
											if (current_timestamp >= node.start && current_timestamp <= node.end) {


printf("vwfw_animation_timeline_group_widget_class :: perform animation forward step inside active time interval %i \n", current_timestamp);

												vwfw_component_base_class *objet_component = get_componet_object_link(object, component);
												if (objet_component) {
													objet_component->animation_frame = current_timestamp;
													objet_component->animation_time  = float(current_timestamp)/float(fps);

													objet_component->animation_action();
												}

											}
										});
									}
								}
							}
						}
					}
				}
			}
		}

	}

	void perform_animation_forward_step() {
		s32 current_timestamp = vwfw_timeline_group.get_current_timestamp();

		if (current_timestamp < vwfw_timeline_group.end_animation_frame) {
			vwfw_timeline_group.set_current_timestamp(current_timestamp + 1);

			animation_settings.update(current_timestamp);
			perform_animation_tasks();
		}
	}

	void setup_timeline_data() {
		animation_settings.current_frame = animation_settings.current_frame;

		animation_range.frame_interval.first = animation_settings.begin_frame;
		animation_range.frame_interval.second = animation_settings.end_frame;
	}

	// ==========================================================================================

	void perforn_animation() {
		s32 current_timestamp = vwfw_timeline_group.get_current_timestamp();
		//if (current_timestamp > vwfw_timeline_group.end_animation_frame) {
		//	stop_animation();
		//	vwfw_timeline_group.set_current_timestamp(animation_settings.end_frame);
		//	return;
		//}


		if (animation_play) {
			//s32 current_timestamp = vwfw_timeline_group.get_current_timestamp();
//std::cout <<"animation_timeline_panel_class:perforn_animation 000 : animation play : " << timeline_data.current_frame << ":" << timeline_data.end_frame << std::endl;
			if (current_timestamp <= vwfw_timeline_group.end_animation_frame) {
//std::cout <<"animation_timeline_panel_class:perforn_animation AAAA : ! animation paused\n";
				if (!animation_paused) {
//std::cout <<"animation_timeline_panel_class:perforn_animation BBB : ! animation paused\n";
					perform_animation_tasks();
					vwfw_timeline_group.set_current_timestamp(current_timestamp + 1);

//std::cout <<"animation_timeline_panel_class:perforn_animation 111 : animation play" << vwfw_timeline_group.get_current_timestamp() << "\n";
					if (vwfw_timeline_group.get_current_timestamp() > vwfw_timeline_group.end_animation_frame) {
//std::cout <<"animation_timeline_panel_class:perforn_animation 222 urrent_animation_frame >= end_frame\n";
						if (restore_animation_on_completion && !animation_repeat) { // Restore initial conditions of animation
							restore_initial_frame_conditions();
						}
						else {
//std::cout <<"animation_timeline_panel_class:perforn_animation 333\n";
							if (animation_repeat) {
//std::cout <<"animation_timeline_panel_class:perforn_animation 444\n";
								restore_initial_frame_conditions();
								animation_repeat = true;// because restore_initial_frame(); sets animation_repeat to false
								play_animation();
							}
						}
					}
				}
			} else {
//std::cout <<"animation_timeline_panel_class:perforn_animation CCCC : ! animation stopped\n";
				stop_animation();
				vwfw_timeline_group.set_current_timestamp(vwfw_timeline_group.end_animation_frame);
			}
		}
		else {
			if (animation_reverse_play) {
				//s32 current_timestamp = vwfw_timeline_group.get_current_timestamp();
//std::cout <<"animation_timeline_panel_class:perforn_animation 000 : animation reverse play\n";
				if (current_timestamp >= vwfw_timeline_group.start_animation_frame) {
//printf("animation_reverse_play 000 ::current_animation_frame > start_frame %i : %i\n", current_animation_frame, start_frame);
					if (!animation_paused) {
//printf("animation_reverse_play 1111 ::\n");
						perform_animation_tasks();
						vwfw_timeline_group.set_current_timestamp(current_timestamp - 1);

						if (vwfw_timeline_group.get_current_timestamp() < vwfw_timeline_group.start_animation_frame) {// have reached the start of the time line to perform animation frame functions
							stop_animation();
							vwfw_timeline_group.set_current_timestamp(vwfw_timeline_group.start_animation_frame);
						}
					}
//else
//std::cout << "animation_timeline_panel_class:perforn_animation 000 : animation paused reverse\n"; // Not yet implemented
				} else {
//std::cout <<"animation_timeline_panel_class:perforn_animation CCCC : ! animation stopped\n";
					stop_animation();
					vwfw_timeline_group.set_current_timestamp(vwfw_timeline_group.start_animation_frame);
				}
			} else {
				if (animation_record) { // Not yet implemented
					//s32 current_timestamp = vwfw_timeline_group.get_current_timestamp();
//std::cout <<"animation_timeline_panel_class:perforn_animation 000 : animation record\n"; // Not yet implemented
					if (vwfw_timeline_group.get_current_timestamp() <= vwfw_timeline_group.end_animation_frame) {
						if (!animation_paused) {
							// animation recoed code here
							vwfw_timeline_group.set_current_timestamp(current_timestamp + 1);
						}
					}
					else {
//std::cout <<"animation_timeline_panel_class:perforn_animation CCCC : ! animation stopped\n";
						stop_animation();
						vwfw_timeline_group.set_current_timestamp(vwfw_timeline_group.end_animation_frame);
					}
				}
			}
		}
	}

	void restore_initial_frame_conditions() {
//std::cout << "animation_timeline_panel_class:restore_initial_frame_conditions 000 : restore_initial_frame_conditions\n";

		stop_animation();
		vwfw_timeline_group.set_current_timestamp(vwfw_timeline_group.start_animation_frame);
		animation_settings.current_frame = animation_settings.begin_frame;
		animation_settings.animation_action = animation_action_enum::none;
		restore_initial_frame();
	}

	void animate_current_frame(bool setup_frame) {
	}

	bool define_new_track_time_interval(int selected_section_group_id, sTimelineSection *timeline_track) {
//printf("vwfw_animation_timeline_group_widget_class : define_new_track_time_interval !!!!!! 000 %i : %i \n", selected_section_group_id, timeline_track->group_id);
		if (selected_section_group_id < 0) { return true; }
//printf("vwfw_animation_timeline_group_widget_class : define_new_track_time_interval !!!!!! 111\n");
		if (!timeline_track) { return true; }

//printf("vwfw_animation_timeline_group_widget_class : define_new_track_time_interval !!!!!! 222\n");

		if (timeline_track->mID < 0) {
			return true;
		}
//printf("vwfw_animation_timeline_group_widget_class : define_new_track_time_interval !!!!!! 333\n");
		vwfw_timeline_group_class *section_group = vwfw_timeline_group.find_subgroup(timeline_track->group_id);
//printf("vwfw_animation_timeline_group_widget_class : define_new_track_time_interval !!!!!! 444\n");
		if (!section_group) {
			return true;
		}

//printf("vwfw_animation_timeline_group_widget_class : define_new_track_time_interval section_group !!!!!! 00AA %i : %i\n", section_group->group_id, timeline_track->group_id);

		if (timeline_track->group_id != section_group->group_id) {
			return true;
		}

		bool new_track_time_interval_defined = false;

		std::string time_interval_label = "Interval";

		float x_pos = 10.0f;
		float y_pos = 10.0f;

		std::string popup_label = "Track Interval";
		ImGui::OpenPopup(popup_label.c_str());

		// Always center this window when appearing
		// If do not do this will get this popup not allways appearing on screen 
		// in a position that the user can interact with. CRITICAL !!!!!
		ImVec2 center = ImGui::GetMainViewport()->GetCenter();
		ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

		if (ImGui::BeginPopupModal(popup_label.c_str(), NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
//printf("define_new_track_time_interval !!!!!! 111\n");

			ImGui::InputInt("Start Frame", &new_time_interval_start_frame, 1, 10);
			ImGui::InputInt("End   Frame", &new_time_interval_end_frame, 1, 10);

			y_pos += 60.0f;

			if (invalid_interval_entry) {
				ImGui::Text("Invalid timeline interval entry : Begin time Exceeds End time.\n Please correct for timeline interval to be accepted");
				y_pos += 30.0f;
			}

			if (ex_button("Accept##sann", x_pos, y_pos, 100.0f, 30.0f)) {
printf("define_new_track_time_interval : Add node !!!!!! %i : %i\n", selected_section_group_id, timeline_track->mID);
				if(new_time_interval_start_frame < new_time_interval_end_frame){
					section_group->AddNewNode(timeline_track->mID, new_time_interval_start_frame, new_time_interval_end_frame, time_interval_label);
					new_track_time_interval_defined = true;
					invalid_interval_entry = false;
				} else {
					invalid_interval_entry = true;
				}
			}

			if (ex_button("Cancel##sann", x_pos + 250, y_pos, 100.0f, 30.0f)) {
				new_track_time_interval_defined = true;
				invalid_interval_entry = false;
			}

//printf("define_new_track_time_interval !!!!!! 2222\n");
			ImGui::EndPopup();
		}


		
//printf("define_new_track_time_interval !!!!!! 3333 \n");
//printf("define_new_track_time_interval !!!!!! 3333A %i \n", new_track_time_interval_defined);

		return new_track_time_interval_defined;
	}

	void clear_all_track_time_intervals(int selected_section_group_id, sTimelineSection *timeline_track) {
		if (selected_section_group_id < 0) { return; }

		if (!timeline_track) { return; }

//printf("define_new_track_time_interval !!!!!! 000\n");

		if (timeline_track->mID < 0) {
			return;
		}

		vwfw_timeline_group_class *section_group = vwfw_timeline_group.find_subgroup(timeline_track->group_id);

		if (!section_group) {
			return;
		}

//printf("define_new_track_time_interval section_group !!!!!! 00AA %i : %i\n", section_group->group_id, timeline_track->group_id);

		if (timeline_track->group_id != section_group->group_id) {
			return;
		}

		section_group->delete_all_section_nodes(timeline_track->mID);
	}

	void delete_selected_node(sTimelineSection *selected_node_track, TimelineNode *timeline_node) {
//printf("delete_selected_node 0000 \n");
		if (!selected_node_track) { return; }
		
		//if (selected_node_track_id < 0) { return; }

		if (!timeline_node) { return; }

		if (timeline_node->GetSection() != selected_node_track->mID) {
			return;
		}

		vwfw_timeline_group_class* section_group = vwfw_timeline_group.find_subgroup(selected_node_track->group_id);

		if (!section_group) {
			return;
		}

//printf("delete_selected_node !!!!!! 00AA %i : %i : %i : %i %i\n", section_group->group_id, selected_node_track->group_id, timeline_node->GetID(), timeline_node->GetSection(), selected_node_track->mID);
		section_group->DeleteItem(timeline_node->GetSection(), timeline_node->start, timeline_node->end);

	}

private:
	bool bInit = false;

	bool restore_animation_on_completion = false;

	bool animation_play = false;
	bool animation_paused = false;
	bool animation_reverse_play = false;
	bool animation_stopped = false;
	bool animation_repeat = false;
	bool animation_record = false;

	bool animation_play_setup   = false;
	bool invalid_interval_entry = false;

	animation_data_struct_type animation_settings;
	animation_interval_struct  animation_range;

	int fps = 24;

	void restore_initial_frame() {
		//for (animation_object_basis_class animation_object : animation_objects) {
		//	animation_object.restore_initial_frame();
		//}
	}
	// ++++++++++++
	bool section_popup = false;
	bool add_new_track_time_interval = false;
	bool clear_all_time_intervals = false;
	int  selected_section_group_id    = -1;
	int  selected_track_id            = -1;

	bool node_popup				= false;
	bool delete_track_node		= false;
	int  selected_node_track_id = -1;
	bool display_node_data = false;

	int new_time_interval_start_frame = 0;
	int new_time_interval_end_frame   = 1;

	sTimelineSection *selected_timeline_track = nullptr;
	sTimelineSection *selected_node_track = nullptr;
	TimelineNode     *selected_timeline_node  = nullptr;
	// ++++++++++++
};
