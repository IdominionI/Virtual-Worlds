#pragma once

#include <vector>
#include <algorithm>
#include <chrono>

#include <FrameWork/AFW/Tools/afw_dialogs.h> // PLace this here and not needed to be defined in following included files
#include <FrameWork/AFW/Interface/IconsFontAwesome4.h> // PLace this here and not needed to be defined in following included files

#include <FrameWork/OGLFW/Scene/oglfw_scene.h>
#include "../Scene/voxel_hcp_scene_objects.h"

#include "../../Object/voxel_hcp_object.h"

#include "../../Automata/automata_hcp_surface_import_export.h"

#include <Framework/AFW/ImGUI/ImGuiEx/imgui_custom.h>// this to be defined elsewhere above this file ?????

#include "hcp_surface_automata_rules_widget.h"
#include "hcp_surface_automata_results_widget.h"

//#include "../../Automata/voxel_automata_functions.h" // +++++++++++++++
//#include "../../Render/voxel_hcp_render.h" // ++++++++++++++++++

//#define IM_CLAMP(V, MN, MX)     ((V) < (MN) ? (MN) : (V) > (MX) ? (MX) : (V)) // move this to another location ????

/*
		Hexagonal cellula automata rules widget class

	This class widget defines a ImGui widget and child widgets
	that are used to define one or more sets of cellula automata
	rules that the hexagonal 2D surface grid model can be subjected
	to perform.

	Also this widget class has controls to perform the cellula
	automata rules one incremental step at a time according to the
	defined cellula automata rules that are defined here.
*/

template <class T>
class hcp_surface_automata_widget_class {
public:
	//voxel_hcp_object_class* voxel_hcp_object_to_execute = NULL; // Pointer to the hcp voxel entity data stored in the Virtual Worlds scene data model !!!!!!!!!!!!!


	std::string automata_rules_dir_path = ".//Rules/Automata/Hex2D_A";// Default path name to the directory where the cellular automata rules data files are stored
	std::string automata_grids_dir_path = ".//Grids/Hex2D_G";		  // Default path name to the directory where the cellular automata grid data files are stored

	// The main ImGui window widget function to display widgets and to manage the user interaction with them to
	// create, edit, save/load the hexagaonal cellular automata rules and manage the display and functioning
	// of these rules that act on the main hexagonal automata grid and its display .  

	void display(voxel_hcp_object_class* hcp_surface_object_to_execute) {
		if (ImGui::Begin("Hex Surface Automata Rules")) {
			float x_pos = 10.0f, y_pos = 35.0f;

			title("Hex Surface Automata");

			y_pos += 15;

			//##### Section to display and manage the list of hexagaonal rules ######
			//      Hexagonal rules define the individual rules that make up 
			//      the cellular automata model.

			text("Automata Rules", x_pos + 235, y_pos);
			y_pos += 15;
			text("Rule           Name", x_pos, y_pos);

			// Widget class that displays an ImGui editor widget to display and manage the hexagonal automata rules 
			hcp_surface_automata_results_widget.hcp_surface_automata_rules_widget.hcp_automata_rules_editor(editor_display_window_size);

			y_pos += 225;

			if (ex_button("Clear All Automata Rules###caacrb", x_pos + 230, y_pos, 175, 20)) {
				clear_automata_rules();
			}

			// #####################################################################

			//##### Section to display and manage the list of hexagaonal rule results ######
			//      The hexagonal rule results defines the assignment of values to the
			//		main hexagaonal automata grid based upon a selection of automata rules

			y_pos += 25;
			text("Automata Rule Results", x_pos + 245, y_pos);
			y_pos += 25;
			//text("Active   Name          Begin    End      Rules     Result Color  Shape    Size  Display", x_pos, y_pos);
			text("Active   Name        Begin  End     Rules    Result Color Display", x_pos, y_pos);

//if (!hcp_surface_object_to_execute) printf("hcp_surface_automata_widget_class::display : 0000 : !hcp_surface_object_to_execute \n");

			// Widget class that displays an ImGui editor widget to display and manage the hexagonal automata rules results
			hcp_surface_automata_results_widget.hcp_automata_rule_results_editor(&hcp_surface_object_to_execute->voxel_object_data, editor_display_window_size);

			y_pos += 225;
			x_pos += 105;

			if (ex_button("Clear All Results###caucrrb", x_pos + 130, y_pos, 155, 20)) {
				clear_automata_rule_results();
			}

			// ######################################################################
			// ##### ImGui buttons to manage the import/export and clearing of the main hexagonal automata grid #####

			y_pos += 25;
			if (ex_button("Import Grid###iagb", x_pos - 30, y_pos, 155, 20)) {
				import_automata_grid(hcp_surface_object_to_execute);
			}

			if (ex_button("Clear Grid###gaucrrb", x_pos + 130, y_pos, 155, 20)) {
				clear_automata_grid(hcp_surface_object_to_execute);
			}

			if (ex_button("Export Grid###eagb", x_pos + 290, y_pos, 155, 20)) {
				export_automata_grid(hcp_surface_object_to_execute);
			}

			// ######################################################################
			// ##### ImGui widget to validate the cellular automata rules #####
			y_pos += 25;

			if (ex_button("Validate Rule Results###vaucrrb", x_pos + 130, y_pos, 155, 20)) {
				validate_automata_rules_results(hcp_surface_object_to_execute);
			}

			// ######################################################################
			// ##### ImGui widgets to manage the execution of the cellular automata rules #####
			y_pos += 25;

			ImGui::SetCursorPosX(x_pos + 90);
			ImGui::Text("No Individual Step Contraints : ");
			ImGui::SameLine();
			ImGui::Checkbox("##hgsc", &ignore_individual_step_intervals);
			y_pos += 25;

			float x_pos2 = x_pos + 105;
			x_pos2 += 18;
			if (ex_button(ICON_FA_STOP "###hausb", x_pos2, y_pos, 40, 23)) {
				stop_automata_execution();
			}

			if (ex_button(ICON_FA_PAUSE "###haupab", x_pos2 + 43, y_pos, 40, 23)) {
				pause_automata_execution();
			}

			// No recording of automata execution to be implemented 
			//if (ex_button(ICON_FA_CIRCLE "###haurb", x_pos2 + 86, y_pos, 40, 23))//ICON_FA_CIRCLE - ICON_FA_RECORD_VINAL
			//	record_automata_execution();

			x_pos2 -= 43;
			if (ex_button(ICON_FA_PLAY "###hauplb", x_pos2 + 129, y_pos, 40, 23)) {
				play_automata_execution();
			}

			if (ex_button(ICON_FA_STEP_FORWARD "###hausfb", x_pos2 + 171, y_pos, 40, 23)) {
				next_step_automata_execution(hcp_surface_object_to_execute);
			}

			ImGui::SetCursorPosX(240);
			ImGui::SetNextItemWidth(165);
			//if (ImGui::SliderFloat("Step execution delay (seconds)##hgpsf", &play_step_execution_slider_delay_time_seconds,0.1f,10.0f,"%2.3f", ImGuiSliderFlags_None)) {
			if (ImGui::DragFloat("Step execution delay (seconds)##hgpsf", &play_step_execution_slider_delay_time_seconds, 0.1f, 0.1f, 10.0f, "%2.1f", ImGuiSliderFlags_None)) {
				play_step_execution_delay_time = int(play_step_execution_slider_delay_time_seconds * 1000.0f);
			}

			y_pos += 50;

			// Typically we would use ImVec2(-1.0f,0.0f) or ImVec2(-FLT_MIN,0.0f) to use all available width,
			// or ImVec2(width,0.0f) for a specified width. ImVec2(0.0f,0.0f) uses ItemWidth.

			// Display a progress bar to indicate progross of cellular automata execution
			float progress_saturated = IM_CLAMP(progress, 0.0f, 1.0f);
			std::string sbuf = std::to_string((int)(progress_saturated * number_automata_steps)) + "/" + std::to_string(number_automata_steps);

			ImGui::SetCursorPosX(x_pos + 130);
			ImGui::SetCursorPosY(y_pos);
			ImGui::ProgressBar(progress, ImVec2(160.f, 0.f), sbuf.c_str());


			// ######################################################################
			// ##### ImGui widgets to save/load and clear all of the cellular automata rules #####
			y_pos += 30;

			if (ex_button(ICON_FA_UPLOAD " Save Rules###hausrb", x_pos + 20, y_pos, 120, 20)) {
				save_automata_rules();
			}

			if (ex_button("Clear All Rules###vaucrb", x_pos + 150, y_pos, 125, 20)) {
				clear_all_automata_rules();
			}

			if (ex_button(ICON_FA_DOWNLOAD " Load Rules###hauirb", x_pos + 280, y_pos, 120, 20)) {
				load_automata_rules(hcp_surface_object_to_execute);
			}

			// If the play button was selected in the GUI control widgets of the execution of the cellular automata rules
			// an automata_play flag is set. If in play mode, the execution of the cellular automata process has a time
			// delay between processes so the user can contol and view the progress of the cellular automata iteration
			// That process of delay is performed here and without it, the process in many cases would be so fast that
			// the user would not be able to view or control the intermediate iteration steps between the start and end 
			// iteration step. Done by getting a time stamp when the iteration process began, and what the current time
			// stamp is. If the difference is less than a user defined interation time step, the next iteration step is
			// not performed, otherwise it is.

			if (automata_play) {
				// This here to easily be able to pause stop automata process perform this statement
				// Seems that placing one or both of the following time statements in a location where it is being constantly
				// updated like outside of this if(automata_play) block will cause the application to unpredictably crash.!!!!!
				end = end_clock.now();// current time stamp of iteration step
				auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start); // current time stamp of iteration step to that of begining difference
//printf("hcp_surface_automata_widget_class : display 0000 : automata_play : %i\n", duration.count());
				if (duration.count() > play_step_execution_delay_time) { // If current time stamp of iteration step > that of begining difference execute next iteration step
//printf("hcp_surface_automata_widget_class : display 11111 : automata_play\n");
					if (!use_multithreading) {
//printf("hcp_surface_automata_widget_class : display 2222 : !use_multithreading : %i : %i \n", current_automata_step, number_automata_steps);
						if (current_automata_step < number_automata_steps) {
							if (!automata_paused) {
//printf("hcp_surface_automata_widget_class : display 3333 : !automata_paused\n");

								//if (!next_step_automata_execution()) { // ++++
								if (!next_step_automata_execution(hcp_surface_object_to_execute)) { // ++++
//printf("hcp_surface_automata_widget_class : display 4444 : !perform_automata_step(current_automata_step)\n");
//if (log_panel != NULL) log_panel->application_log.AddLog("Unable to continue automata generation");
									stop_automata_execution();
								}
								start = start_clock.now();// begin time stamp of iteration step
							}
						}
					}
					else { // Use multithreading

					}
				}
			}
		}

//printf("hcp_surface_automata_widget_class : display 5555 : perform_automata_step(current_automata_step)\n");
		ImGui::End();
	}

	// Set flags to values to stop current automata interation process in play mode
	// or reset flags to start values to perform a new sequence of iteration steps
	void stop_automata_execution() {
		automata_reset = true;
		automata_stopped = true;
		current_automata_step = 0;
		progress = 0.0f;
		automata_paused = false;

		automata_play = false;
	}


	void clear_all_automata_rules() {
		clear_automata_rules();
		clear_automata_rule_results();
	}

protected:

private:
	float progress = 0.0f;
	int   number_automata_steps = 0, current_automata_step = 0;
	bool  automata_paused = false;
	bool  automata_play = false;
	bool  automata_rules_valid = false;
	bool  automata_reset = true;
	bool  use_multithreading = false;
	bool  animate_automata = false;
	bool  automata_stopped = true;
	int   min_step_value = 0, max_step_value = 0;

	bool ignore_individual_step_intervals = false;

	import_export_hcp_surface_automata_rules_class import_export_hcp_surface_automata_rules;

	hcp_surface_automata_rules_widget_class hcp_surface_automata_rules_widget;
	hcp_surface_automata_results_widget_class<T> hcp_surface_automata_results_widget;

	ImVec2 editor_display_window_size = { 610, 200.0f };

	//hcp_surface_import_export_class<T> hcp_surface_import_export;

	// Varables to be used in varying the delay of executing the automata step function
	std::chrono::steady_clock start_clock; // Timer<milliseconds, steady_clock>
	std::chrono::steady_clock end_clock; // Timer<milliseconds, steady_clock>
	std::chrono::steady_clock::time_point start, end;
	int play_step_execution_delay_time = 1000; // milliseonds
	float play_step_execution_slider_delay_time_seconds = 1.0f;


	//voxel_automata_hcp_functions_class        voxel_automata_hcp_functions;// ++++++++++++++++
	//voxel_hcp_render_class					voxel_hcp_render;// ++++++++++++++++

	// !!!!!!!!!!!!!!!!!!!!! Functions !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

	void validate_automata_rules_results(voxel_hcp_object_class* hcp_surface_object_to_execute) {

		hcp_surface_automata_results_widget.automata_rules_verified = hcp_surface_automata_results_widget.verify_result_rules(&hcp_surface_object_to_execute->voxel_object_data);

		if (hcp_surface_automata_results_widget.automata_rules_verified)
			vwDialogs::display_error_message("hcp_surface_automata_widget_class", "INFO : \n Hex Automata rules validated and defined\n");
		else
			vwDialogs::display_error_message("hcp_surface_automata_widget_class", "INFO : \n Invalid Hex Automata rules \n");

//printf("hcp_surface_automata_widget_class : validate_automata_rules_results 1111\n");
//printf("hcp_surface_automata_widget_class : validate_automata_rules_results"); printf("% i\n", hcp_surface_automata_results_widget.automata_rules_verified);// Could this cause application to crash

	}

	void clear_automata_rules() {
		hcp_surface_automata_results_widget.delete_all_automata_rules();
	}

	void clear_automata_rule_results() {
		hcp_surface_automata_results_widget.delete_all_rule_results();
	}

	void clear_automata_grid(voxel_hcp_object_class* hcp_surface_object_to_execute) {

		//if (hcp_surface_object_to_execute) {
		//	T initial_hcp_grid_value = hcp_surface_object_to_execute->get_initial_hcp_grid_value();

		//	for (T& hcp_grid_cell : hcp_surface_object_to_execute->hcp_grid) {
		//		hcp_grid_cell = initial_hcp_grid_value;
		//	}
		//	hcp_surface_object_to_execute->update_hcp_grid_colors();
		//	hcp_surface_object_to_execute->delete_all_hcp_grid_cell_data();
		//	hcp_surface_automata_results_widget.reset_rule_results_hcp_grid_cell_data_id();// +++++
		//}

	}



	// Set flags to pause current automata interation process in play mode
	void pause_automata_execution() {
//printf("paused button pressed\n");
		automata_paused = !automata_paused;

		if (automata_paused == false)
		{
			printf("automata_paused == false\n");
		}
		else
		{
			printf("automata_paused == true\n");
		}
	}

	//void record_automata_execution() {
		// not yet implemented
	//}

	// Set flags to set current automata interation process to play mode
	void play_automata_execution() {
//printf("hcp_surface_automata_widget_class::play_automata_execution 00\n");
		if (!automata_play || automata_paused) {
//printf("hcp_surface_automata_widget_class::play_automata_execution 11\n");
			setup_play();
			start = start_clock.now();
		}
	}

	// Set flags to values to perform cellular iteration in a play or automatic mode
	void setup_play() {
//printf("setup_play 00");
		automata_stopped = false;
		automata_paused = false;
		automata_play = true;

		if (automata_reset) {
			setup_automata_execution();
		}
	}

	// Set up flags to start a cellula automata iteration step process
	// Must be done before any cellula automata step process is performed
	void setup_automata_execution() {
//printf("hcp_surface_automata_widget_class :: setup_automata_execution 111111 :  %i \n" ,  hcp_surface_object_to_execute->hcp_grid.size());

		// following is to update the progress bar
		min_step_value = hcp_surface_automata_results_widget.get_min_rule_start();
		max_step_value = hcp_surface_automata_results_widget.get_max_rule_end();

		number_automata_steps = max_step_value;
		current_automata_step = 0;
		automata_reset = false;
	}

	// Perform the next cellular automata iteration step
	// Possinility of performing such an iteraration step using multiple theads in future is facilitated 
	bool next_step_automata_execution(voxel_hcp_object_class* hcp_surface_object_to_execute) {
		//if (use_multithreading)
		//	thread_next_step_voxel_automata(); // Yet to be implemented, if at all
		//else
			//return next_step_voxel_automata_no_thread();
		return next_step_voxel_automata_no_thread(hcp_surface_object_to_execute);
	}

	// Make a copy of the current iteration state which is to be overwritten 
	bool make_copy_of_current_hcp_surface(std::vector<T>& hcp_grid, std::vector<T>& hcp_grid_copy) {
		if (hcp_grid.empty()) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "hcp_surface_automata_widget_class<T>::make_copy_of_current_hcp_surface() : Hex grid to execute automata is empty.\n");
			return false;
		}

		// Need tests for available ram memeory to make a hex grid copy ?????

//printf("hcp_surface_automata_widget_class :: make_copy_of_current_hcp_surface 00000 :  %i \n" ,hcp_grid.size());// ++++
		hcp_grid_copy.clear();
		hcp_grid_copy = hcp_grid;

		return true;
	}

	// Perform the next iteration step using no CPU threading
	bool next_step_voxel_automata_no_thread(voxel_hcp_object_class* hcp_surface_object_to_execute) {
//printf("hcp_surface_automata_widget_class :: next_step_voxel_automata_no_thread 000\n");
		if (automata_reset) {
			setup_automata_execution();
		}

		automata_stopped = false;

		if (current_automata_step <= max_step_value) {
			if (perform_automata_step(hcp_surface_object_to_execute, current_automata_step)) {
				current_automata_step++;
				progress = ((float)current_automata_step / (float)max_step_value);
//printf("hcp_surface_automata_widget_class :: next_step_voxel_automata_no_thread 111\n");
				return true;
			}
		}
		return false;
	}

	// Perform the cellula automata iteration step
	// hcp_surface_object_to_execute : hex grid class with current hexgagonal automata grid data of the current current completes iteration step
	// step : iteration step to perform and updat
	bool perform_automata_step(voxel_hcp_object_class* hcp_surface_object_to_execute, int step) {

printf("hcp_surface_automata_widget_class :: perform_automata_step 00 :");  printf("%i\n", step);

		std::vector<T> hcp_grid_copy = {};// Copy of hex grid data of current automata step

		if (!hcp_surface_object_to_execute) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "hcp_surface_automata_widget_class<T>::perform_automata_step()  No voxel hcp object specified to execute\n");
			return false;
		}

		//make_copy_of_current_hcp_surface(hcp_surface_object_to_execute->hcp_grid, hcp_grid_copy);
		make_copy_of_current_hcp_surface(hcp_surface_object_to_execute->voxel_object_data.voxel_matrix_data, hcp_grid_copy);

		if (hcp_grid_copy.size() != hcp_surface_object_to_execute->voxel_object_data.voxel_matrix_data.size()) {
			printf("hcp_surface_automata_widget_class :: perform_automata_step 11AA :"); printf("%i :: %i \n", hcp_grid_copy.size(), hcp_surface_object_to_execute->voxel_object_data.voxel_matrix_data.size());
		}

//		for (int i = 0; i < hcp_surface_object_to_execute->voxel_object_data.voxel_matrix_data.size(); i++) {
////printf("hcp_surface_automata_widget_class :: perform_automata_step @@@@@@HG : %i ::",i);
////			switch (hcp_surface_object_to_execute->hcp_grid_value_data_type) {
////				//case hcp_grid_value_data_type_enum::Boolean: dn->value.second.bvalue = hcp_grid->hcp_grid[hcp_neighbour_index].bvalue; break;
////				//case hcp_grid_value_data_type_enum::Float:   dn->value.second.fvalue = hcp_grid->hcp_grid[hcp_neighbour_index].fvalue; break;
////				//case hcp_grid_value_data_type_enum::Integer: dn->value.second.ivalue = hcp_grid->hcp_grid[hcp_neighbour_index].ivalue; break;
////				//case hcp_grid_value_data_type_enum::Double:  dn->value.second.dvalue = hcp_grid->hcp_grid[hcp_neighbour_index].dvalue; break;
////		
////				case hcp_grid_value_data_type_enum::Boolean:  printf("hcp_surface_automata_widget_class :: perform_automata_step : Boolean:%i\n", hcp_surface_object_to_execute->voxel_object_data.voxel_matrix_data[i]); break;
////				case hcp_grid_value_data_type_enum::Float:    printf("hcp_surface_automata_widget_class :: perform_automata_step : Float:  %f\n", hcp_surface_object_to_execute->voxel_object_data.voxel_matrix_data[i]); break;
////				case hcp_grid_value_data_type_enum::Integer:  printf("hcp_surface_automata_widget_class :: perform_automata_step : Integer:%i\n", hcp_surface_object_to_execute->voxel_object_data.voxel_matrix_data[i]); break;
////				case hcp_grid_value_data_type_enum::Double:   printf("hcp_surface_automata_widget_class :: perform_automata_step : Double: %d\n", hcp_surface_object_to_execute->voxel_object_data.voxel_matrix_data[i]); break;
////			}
//// 
//		   printf("hcp_surface_automata_widget_class :: perform_automata_step voxel_matrix_data : Integer:%i\n", hcp_surface_object_to_execute->voxel_object_data.voxel_matrix_data[i]);
//		}

//for (int i = 0; i < hcp_grid_copy.size(); i++) {
////	printf("hcp_surface_automata_widget_class :: perform_automata_step @@@@@@HGC : %i ::", i);
////	switch (hcp_surface_object_to_execute->hcp_grid_value_data_type) {
////		//case hcp_grid_value_data_type_enum::Boolean: dn->value.second.bvalue = hcp_grid->hcp_grid[hcp_neighbour_index].bvalue; break;
////		//case hcp_grid_value_data_type_enum::Float:   dn->value.second.fvalue = hcp_grid->hcp_grid[hcp_neighbour_index].fvalue; break;
////		//case hcp_grid_value_data_type_enum::Integer: dn->value.second.ivalue = hcp_grid->hcp_grid[hcp_neighbour_index].ivalue; break;
////		//case hcp_grid_value_data_type_enum::Double:  dn->value.second.dvalue = hcp_grid->hcp_grid[hcp_neighbour_index].dvalue; break;
////
////	case hcp_grid_value_data_type_enum::Boolean:  printf("Boolean:%i\n", hcp_grid_copy[i]); break;
////	case hcp_grid_value_data_type_enum::Float:    printf("Float:  %f\n", hcp_grid_copy[i]); break;
////	case hcp_grid_value_data_type_enum::Integer:  printf("Integer:%i\n", hcp_grid_copy[i]); break;
////	case hcp_grid_value_data_type_enum::Double:   printf("Double: %d\n", hcp_grid_copy[i]); break;
////	}
//	printf("hcp_surface_automata_widget_class :: perform_automata_step hcp_grid_copy : Integer:%i\n", hcp_grid_copy[i]);
//}

printf("hcp_surface_automata_widget_class :: perform_automata_step 11"); printf(": %i :: %i \n", step, hcp_surface_object_to_execute->voxel_object_data.voxel_matrix_data.size());

// !!!!!!!!!!!!!!!!UNCOMMENT THIS BLOCK WHEN NOT TESTING !!!!!!!!!!!!!!!!!!!!!!!
		// Perform next cellula automata iteration step using the current cellular automat data stored within the hcp_surface_object_to_execute class and
		// store results into the hcp_grid_copy dynamic vector array. If unsuccesful return a false value and do not destroy current cellular automata data
		if (!hcp_surface_automata_results_widget.perform_hcp_surface_automata_generation(step, ignore_individual_step_intervals, hcp_surface_object_to_execute, hcp_grid_copy)) return false;

//printf("hcp_surface_automata_widget_class :: perform_automata_step 22"); printf(": %i : %i \n", step, hcp_surface_object_to_execute->hcp_grid_cells_data_list.size());
printf("hcp_surface_automata_widget_class :: perform_automata_step 22"); printf(": %i : %i \n", step, hcp_grid_copy.size());

		// Successful step iteration process performed : substitute the next step cellular iteration process and state
		// performed and stored in the hcp_grid_copy dynamic vector array to be the current cellular iteration state
		// and update the hex grid display colors to correlate to the current defied color gradient 
		hcp_surface_object_to_execute->voxel_object_data.voxel_matrix_data = hcp_grid_copy;
		//hcp_surface_object_to_execute->update_hcp_grid_colors();

		//for(int i=0;i< hcp_surface_object_to_execute->hcp_grid.size();i++){
		//	printf("hcp_surface_automata_widget_class :: perform_automata_step 22AA : %i: %i\n",i, hcp_surface_object_to_execute->hcp_grid[i]);
		//}

		//for (int i = 0; i < hcp_surface_object_to_execute->hcp_grid_cells_data_list.size(); i++) {
			//hcp_surface_object_to_execute->hcp_grid_cells_data_list[i].hcp_grid_cells_display_color = hcp_surface_automata_results_widget.hcp_surface_automata_rule_results[i].result_display_color;
			//hcp_surface_object_to_execute->hcp_grid_cells_data_list[i].hcp_grid_cells_display_shape = hcp_surface_automata_results_widget.hcp_surface_automata_rule_results[i].result_display_shape;
			//hcp_surface_object_to_execute->hcp_grid_cells_data_list[i].display_data = hcp_surface_automata_results_widget.hcp_surface_automata_rule_results[i].display_result;
//printf("hcp_surface_automata_widget_class :: perform_automata_step 33A : %i : %i \n", step, hcp_surface_object_to_execute->hcp_grid_cells_data_list[0].hcp_grid_cells_index.size());
		//}

printf("in perform_voxel_automata_generation 33 : %i : %i\n", step, hcp_surface_object_to_execute->voxel_object_data.voxel_matrix_data.size());

		hcp_surface_object_to_execute->set_voxel_value_range(MIN_VOXEL_VALUE, MAX_VOXEL_VALUE);// need to define values for min/max voxel value range or have incorrect to misleading display
		hcp_surface_object_to_execute->define_geometry_data();// need to define updated geometry data to be displayed

printf("hcp_surface_automata_widget_class :: perform_automata_step 44"); printf(": %i\n", step);

		return true;
	}

	void thread_next_step_voxel_automata() {// Not implemented
printf("thread_next_step_voxel_automata 00");
/*
		if (current_selected_enity_id < 0) {
			if (log_panel != NULL) log_panel->application_log.AddLog("ERROR", "next_step_voxel_automata_thread():: No voxel hcp object specified to execute");
			return;
		}

printf("thread_next_step_voxel_automata 01 : ");

		automata_stopped = false;

		// Saving Voxel automata data not needed as the automata data is directly saved and stord by this editor
		//Save Automata rules to execute for selected voxel object
		//save_current_automata_data()

		// set automata object to execute automata function data on
		voxel_automata_hcp_functions.hcp_surface_object_to_execute = hcp_surface_object_to_execute;
		voxel_automata_hcp_functions.cloud                       = hcp_surface_object_to_execute;
		voxel_automata_hcp_functions.voxel_hcp_automata_rules    = hcp_surface_object_to_execute->hcp_surface_object_data.hcp_surface_automata_rules;
//printf("thread_next_step_voxel_automata 02 : ");

		// following is to update the progress bar
		int max_step_value = voxel_automata_hcp_functions.get_max_voxel_automata_step_value();

//printf("thread_next_step_voxel_automata 03 : %i ",max_step_value);

		number_automata_steps = max_step_value;

		if (current_automata_step <= max_step_value)
			if (thread_perform_automata_step(current_automata_step)) {
				current_automata_step++;
				progress =  ((float)current_automata_step/ (float) max_step_value);
			}
*/
		automata_stopped = true;

printf("thread_next_step_voxel_automata 04 : ");
	}

	bool thread_perform_automata_step(int step) { // Not implemented
printf("INFO : thread_perform_automata_step 00 : %i\n", step);
/*
		if (!voxel_automata_hcp_thread_functions.perform_voxel_automata_generation(step)) return false;
//printf("INFO","perform_automata_step 01 : %i",step);

		//####### GET RENDER OBJECT THAT HAS GEOMETRY DATA AND UPDATE #######
		scene_node_class <render_object_class> *scene_voxel_object = scene_manager->get_render_object(current_selected_enity_id);
//printf("voxel_hcp_autmoata_widget_class :: execute_voxel_function 11111\n");

		if (scene_voxel_object == NULL) {
			if (log_panel != NULL) log_panel->application_log.AddLog("ERROR : Voxel Automata : Could not find voxel in the scene to update geometry data.\n");
//printf("voxel_hcp_autmoata_widget_class 22222 scene_voxel_object == NULL.\n");
			return false;
		}
		else {
//printf("voxel_hcp_autmoata_widget_class 33333 scene_voxel_object != NULL.\n");

			if (!voxel_hcp_render.update_geometry_vertex_cloud_data(&hcp_surface_object_to_execute->point_cloud, scene_voxel_object, log_panel)) {
				if (log_panel != NULL) log_panel->application_log.AddLog("ERROR :Voxel Automata : Scene voxel object geometry could not be updated.\n");
//printf("voxel_hcp_autmoata_widget_class 44444 not updated\n");
				return false;
			}

//printf("voxel_hcp_autmoata_widget_class :: execute_voxel_function 55555\n");
		}
*/
		return true;
	}



	void save_automata_rules() {// Have crash here !!!!!

//printf("hcp_surface_automata_widget_class :: save_automata_rules 000\n");
		char const* patterns[] = { "*HCPAR.txt" };
//printf("hcp_surface_automata_widget_class :: save_automata_rules 000AAAA\n");
		char const* file_pathname = vwDialogs::save_file(automata_rules_dir_path.c_str(), patterns, 1);// get file pathname to save automata rules data to
//printf("hcp_surface_automata_widget_class :: save_automata_rules 000BBBB\n");
		if (file_pathname == nullptr) {
			//printf("hcp_surface_automata_widget_class :: save_automata_rules 000CCC\n");
						//vwDialogs::display_error_message("Save Automata rules", "ERROR : \n No automata rules file defined to save hex surface automata rules data to\nSave automata rules aborted");
			return;
		}
//printf("hcp_surface_automata_widget_class :: save_automata_rules 111\n");;

		// Link current automata rules class data to export class
		import_export_hcp_surface_automata_rules.hcp_surface_automata_result_rules = hcp_surface_automata_results_widget.hcp_surface_automata_rule_results;
		import_export_hcp_surface_automata_rules.hcp_surface_automata_rules = hcp_surface_automata_results_widget.hcp_surface_automata_rules_widget.hcp_surface_automata_rules;
		import_export_hcp_surface_automata_rules.export_hcp_surface_automata_rules(file_pathname);

//printf("hcp_surface_automata_widget_class :: save_automata_rules 222\n");

	}

	bool load_automata_rules(voxel_hcp_object_class* hcp_surface_object_to_execute) {
		printf("hcp_surface_automata_widget_class::load_automata_rules 000\n");

		char const* patterns[] = { "*HCPAR.txt" };
//printf("hcp_surface_automata_widget_class::load_automata_rules 111");printf("%s \n", patterns[0]);
		char const* file_pathname = vwDialogs::open_file(automata_rules_dir_path.c_str(), patterns, 1);// get file pathname to import automata rules data from

		if (file_pathname == nullptr) {
			//vwDialogs::display_error_message("Save Automata rules", "ERROR : \n No automata rules file defined to import hex grid automata rules data from.\n");
			return false;
		}
//printf("hcp_surface_automata_widget_class::load_automata_rules 222\n");
		stop_automata_execution();
		//hcp_surface_object_to_execute->delete_all_hcp_grid_cell_data();// clear hexagonal automata grid data

//printf("hcp_surface_automata_widget_class::load_automata_rules 333\n");
		hcp_surface_automata_results_widget.define_and_clear_hcp_surface_automata_rules_and_results();// clear hexagonal automata rules data

		import_export_hcp_surface_automata_rules.import_hcp_surface_automata_rules(file_pathname);// import hexagonal autoamata rules into temp import_export_hcp_surface_automata_rules class list of rules

//std::cout << "hcp_surface_automata_widget_class::load_automata_rules 444 : "; std::cout << import_export_hcp_surface_automata_rules.hcp_surface_automata_rules.size() << std::endl;
		// Create new list of hexagonal automata result rules from imported list of hexagonal automata result rules
		for (hcp_surface_automata_rule_result_struct_type& result_rule : import_export_hcp_surface_automata_rules.hcp_surface_automata_result_rules) {
			result_rule.define_imgui_shape();
			hcp_surface_automata_results_widget.add_rule_result(result_rule);
		}

		// Create new list of hexagonal automata rules from imported list of hexagonal automata rules
		for (hcp_surface_automata_rule_struct_type rule : import_export_hcp_surface_automata_rules.hcp_surface_automata_rules) {
			// Need to edit sub rule id number manually here to enable ImGui to display widgets without error and to initialise an ID idetification for each sub rule.
			for (hcp_automata_sub_rule_struct_type& sub_rule : rule.sub_rules) {
//std::cout << "hcp_surface_automata_widget_class::load_automata_rules iiiiiA : "; std::cout << rule.sub_rules.size() << "::" << sub_rule.sub_rule_id << std::endl;
				rule.sub_rule_id += 1;
				sub_rule.sub_rule_id = rule.sub_rule_id;
//std::cout << "hcp_surface_automata_widget_class::load_automata_rules iiiiiB : "; std::cout << rule.sub_rules.size() << "::" << sub_rule.sub_rule_id << std::endl;
			}
			hcp_surface_automata_results_widget.hcp_surface_automata_rules_widget.add_rule(rule);
		}

		setup_automata_execution();
//std::cout << "hcp_surface_automata_widget_class::load_automata_rules 1111 : "; std::cout << hcp_surface_automata_results_widget.hcp_surface_automata_rules_widget.hcp_surface_automata_rules.size() << std::endl;
		return true;
	}

	void export_automata_grid(voxel_hcp_object_class* hcp_surface_object_to_execute) {
		printf("hcp_surface_automata_widget_class :: export_automata_grid000\n");
/*
		char const* patterns[] = { "*HGAD.txt" };
		char const* file_pathname = vwDialogs::save_file(automata_grids_dir_path.c_str(), patterns, 1);

		if (file_pathname == nullptr) {// No file selected
			//vwDialogs::display_error_message("Save Automata Grid Data", "ERROR : \n No hex grid data file defined to save hex surface grid data to\nSave hex grid data aborted");
			return;
		}
		//else
		//printf("save_generation_parameters != NULL %s \n", file_pathname);
		//printf("save_automata_rules != NULL  \n");
		printf("hcp_surface_automata_widget_class :: export_automata_grid111\n");
		hcp_surface_import_export.export_hcp_surface_automata_grid(file_pathname, hcp_surface_object_to_execute);
*/
//if (log_panel != NULL) log_panel->application_log.AddLog("INFO : hex surface automata rules data saved to file\n %s\n", file_pathname);
	}

	void import_automata_grid(voxel_hcp_object_class* hcp_surface_object_to_execute) {
		printf("hcp_surface_automata_widget_class :: import_automata_grid000\n");
/*		stop_automata_execution();

		char const* patterns[] = { "*HGAD.txt" };
		printf("hcp_surface_automata_widget_class :: import_automata_grid111\n");
		char const* file_pathname = vwDialogs::open_file(automata_grids_dir_path.c_str(), patterns, 1);

		if (file_pathname == nullptr) {
			return;
		}

		if (!hcp_surface_object_to_execute) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "hcp_surface_automata_widget_class<T>::import_automata_grid() : ERROR :  Could not import automata hex grid. hcp_surface_object_to_execute undefined \n");
			return;
		}
		printf("hcp_surface_automata_widget_class :: import_automata_grid222\n");
		hcp_surface_object_to_execute->clear_all_hcp_grid_cell_data(); // It is assumed that when inporting a grid, the automata rules are not changed so only need to clear existing hex grid cell data
		//hcp_surface_object_to_execute->delete_all_hcp_grid_cell_data();
		hcp_surface_object_to_execute->delete_hcp_grid();
		hcp_surface_automata_results_widget.reset_rule_results_hcp_grid_cell_data_id();
		//else
		//	//printf("save_generation_parameters != NULL %s \n", file_pathname);
		//	printf("load_automata_rules != NULL  \n");

		hcp_surface_import_export.import_hcp_surface_automata_grid(file_pathname, hcp_surface_object_to_execute);

		hcp_surface_object_to_execute->define_hcp_grid_coordinates();
		hcp_surface_object_to_execute->update_hcp_grid_colors();

		std::cout << "hcp_surface_automata_widget_class<T>::import_automata_grid() 00000 : " << hcp_surface_object_to_execute->hcp_grid.size() << std::endl;// ++++
*/
	}

};
