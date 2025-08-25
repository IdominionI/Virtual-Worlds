#include "hcp_voxel_editor_editing_widget.h"

#include <thirdparty/ImGUI/imgui_docking/imgui.h>

#include <FrameWork/AFW/Common/afw_definitions.h>
#include <FrameWork/OGLFW/Application_OGLFW/oglfw_global.h>

#include <FrameWork/AFW/ImGUI/ImGuiEx/imgui_widgets.h>

#include <Source/VW/Editor/Main_Window/Panels/log_panel.h>

#include <Framework/AFW/Tools/afw_dialogs.h>

#include "../../Object/DataTypes/dt_voxel_generator.h"
#include "../../Kernal/voxel_function_import_export.h"

#include "../hcp_voxel_editor_import_export_.h"

void hcp_voxel_editor_editing_widget_class::display() {
	if (!voxel_hcp_object_to_execute) {
		return;
	}

	if(!hcp_analysis_shader) {
std::cout << "hcp_voxel_editor_editing_widget_class : !hcp_analysis_shader\n";
		return;
	}

	hcp_analysis_shader->current_selected_entity_id = current_selected_entity_id;
	hcp_analysis_shader->voxel_hcp_object_to_execute = voxel_hcp_object_to_execute;

	x_pos = 10.0f, y_pos = 70.0f;

	text("HCP Voxel Editor", x_pos + 90, y_pos);

	y_pos += 30;
	hcp_voxel_analysis();
	
	y_pos += 20;

	checkbox("###vedec", "Enable\nEdit", x_pos + 128, y_pos, 55.0f,5.0f, enable_edit);

	if (enable_edit) {
		int s_index = hcp_voxel_selection();

		if (brush_changed) {
			define_test_brush();
			brush_changed = false;
		}

		y_pos += 45;
		if (integer_input("Brush Value##hvebv", test_brush.hcp_voxel_3d_brush.brush_voxel_value, x_pos + 80, y_pos, 40.0f)) {
			if (test_brush.hcp_voxel_3d_brush.brush_voxel_value > 255) test_brush.hcp_voxel_3d_brush.brush_voxel_value = 255;
			if (test_brush.hcp_voxel_3d_brush.brush_voxel_value < 0)   test_brush.hcp_voxel_3d_brush.brush_voxel_value = 0;
		}
	
		y_pos += 30;
		text("Brush Radius", x_pos + 155, y_pos);
		y_pos += 20;
		text("X             Y              Z", x_pos + 90, y_pos);

		y_pos += 30;
		ImGui::SetCursorPosX(50);
		ImGui::SetNextItemWidth(100);
		
		if (ImGui::DragFloat("###vebx", &test_brush.hcp_voxel_3d_brush.radius_3d.x, 0.1f, 0.1f,1000.0f , "%.1f", ImGuiSliderFlags_None)) {
			//test_brush->update_shader_brush_data(); // testing only : no longer needed
		}

		ImGui::SameLine();
		ImGui::SetNextItemWidth(100);
		if (ImGui::DragFloat("###vebmy", &test_brush.hcp_voxel_3d_brush.radius_3d.y, 0.1f, 0.1f,1000.0f , "%.1f", ImGuiSliderFlags_None)) {
			//test_brush->update_shader_brush_data(); // testing only : no longer needed
		}

		ImGui::SameLine();
		ImGui::SetNextItemWidth(100);
		if (ImGui::DragFloat("###vebmz", &test_brush.hcp_voxel_3d_brush.radius_3d.z, 0.1f, 0.1f,1000.0f , "%.1f", ImGuiSliderFlags_None)) {
			//test_brush->update_shader_brush_data(); // testing only : no longer needed
		}

		if (s_index > -1) {
std::cout << "hcp_voxel_editor_editing_widget_class::display :: Brush draw initiated " << s_index << std::endl;

			//define_test_brush();

			test_brush.apply_brush(voxel_hcp_object_to_execute,s_index);
		}
	}


}

void hcp_voxel_editor_editing_widget_class::hcp_voxel_analysis() {

	// **************** //CoolLibs/imgui_gradient widget tool https://github.com/CoolLibs/imgui_gradient

	text("Voxel Value Gradient", x_pos + 85, y_pos);
	y_pos += 30;

	ImGG::interpolation_mode_widget("Interpolation Mode", &hcp_analysis_shader->gradient_widget.gradient().interpolation_mode());
	y_pos += 15;

	text("0                                  255", x_pos + 10, y_pos);
	y_pos += 30;

	hcp_analysis_shader->gradient_settings.gradient_width    = 256.f;
	hcp_analysis_shader->gradient_settings.gradient_height   = 30.f;
	hcp_analysis_shader->gradient_settings.horizontal_margin = 10.f;
	hcp_analysis_shader->gradient_settings.should_use_a_random_color_for_the_new_marks = false;

	hcp_analysis_shader->gradient_settings.flags = ImGG::Flag::ImGuiGradientFlag::NoBorder | ImGG::Flag::ImGuiGradientFlag::NoLabel | ImGG::Flag::ImGuiGradientFlag::NoDragDownToDelete;

	ImGui::SetCursorPosX(15);
	if (hcp_analysis_shader->gradient_widget.widget("My Gradient", hcp_analysis_shader->gradient_settings)) {
		hcp_analysis_shader->update_editor_shader_gradient();
	}

	if (ex_button("Save###vesg", x_pos + 200, y_pos+48, 70, 16))
		save_gradient();

	if (ex_button("Load###velg", x_pos + 200, y_pos+68, 70, 16))
		load_gradient();

	// ************************************************************************************

	y_pos += 100;
	text("Voxel Value Display Range", x_pos + 55, y_pos);
	y_pos += 30;

	hcp_analysis_shader->imgui_int_range_widget.offset.x = 20;
	hcp_analysis_shader->imgui_int_range_widget.min_text_offset = { -5.0f,5.0f };
	hcp_analysis_shader->imgui_int_range_widget.max_text_offset = { -20.0f,5.0f };
	if (hcp_analysis_shader->imgui_int_range_widget.display_int_range_widget(256, 0, 255)) {
		hcp_analysis_shader->update_editor_shader_range();
	}

	if (checkbox("###vedrc", "Enable\nRange", x_pos + 290, y_pos - 10, 55.0f, 5.0f, hcp_analysis_shader->enable_range)) {
		hcp_analysis_shader->update_editor_shader_range();
	}
	// -----------------------------------------------------------------------------
	y_pos += 45;
	if (integer_input("Voxel Value##hvewv", hcp_analysis_shader->selected_value, x_pos + 80, y_pos, 40.0f)) {
		if (hcp_analysis_shader->selected_value > 255) hcp_analysis_shader->selected_value = 255;
		if (hcp_analysis_shader->selected_value < 0)   hcp_analysis_shader->selected_value = 0;
		hcp_analysis_shader->update_editor_shader_value();
	}

	ImGui::SetCursorPosX(30);
	ImGui::SetNextItemWidth(255);
	ImGui::PushStyleColor(ImGuiCol_FrameBg, { 0.0f,0.0f,0.0f,1.0f });
	if (ImGui::SliderInt("##hvewv", &hcp_analysis_shader->selected_value, 0, 255)) {
		if (hcp_analysis_shader->selected_value > 255) hcp_analysis_shader->selected_value = 255;
		if (hcp_analysis_shader->selected_value < 0)   hcp_analysis_shader->selected_value = 0;
		hcp_analysis_shader->update_editor_shader_value();
	}

	ImGui::PopStyleColor(1);// Otherwise all widgets after this will have background color black

	if (checkbox("###vedvc", "Enable\nValue", x_pos + 290, y_pos + 20, 55.0f, 0.0f, hcp_analysis_shader->enable_value)) {
		hcp_analysis_shader->update_editor_shader_value();
	}
	// -----------------------------------------------------------------------------
	y_pos += 55;

	text("Voxel Matrix Display Range", x_pos + 30, y_pos);
	y_pos += 30;
	text("Min             Max", x_pos + 75, y_pos);

	y_pos += 30;
	ImGui::SetCursorPosX(50);
	ImGui::SetNextItemWidth(100);
	if (ImGui::DragInt("###veminx", &hcp_analysis_shader->min_matrix_x, 1, 0, voxel_hcp_object_to_execute->voxel_object_data.matrix_dimension.x - 1, "%d", ImGuiSliderFlags_AlwaysClamp)) {
		if (hcp_analysis_shader->min_matrix_x >= hcp_analysis_shader->max_matrix_x) hcp_analysis_shader->min_matrix_x =hcp_analysis_shader->max_matrix_x - 1;
		hcp_analysis_shader->update_editor_shader_matrix_range();
	}
	
	ImGui::SameLine();
	ImGui::SetNextItemWidth(100);
	if (ImGui::DragInt("X (i)###vemanx", &hcp_analysis_shader->max_matrix_x, 1, 1, voxel_hcp_object_to_execute->voxel_object_data.matrix_dimension.x, "%d", ImGuiSliderFlags_AlwaysClamp)) {
		if (hcp_analysis_shader->max_matrix_x <= hcp_analysis_shader->min_matrix_x) hcp_analysis_shader->max_matrix_x = hcp_analysis_shader->min_matrix_x + 1;
		hcp_analysis_shader->update_editor_shader_matrix_range();
	}
	
	y_pos += 30;
	ImGui::SetCursorPosX(50);
	ImGui::SetNextItemWidth(100);
	if (ImGui::DragInt("###veminy", &hcp_analysis_shader->min_matrix_y, 1, 0, voxel_hcp_object_to_execute->voxel_object_data.matrix_dimension.y - 1, "%d", ImGuiSliderFlags_AlwaysClamp)) {
		if (hcp_analysis_shader->min_matrix_y >= hcp_analysis_shader->max_matrix_y) hcp_analysis_shader->min_matrix_y =hcp_analysis_shader->max_matrix_y - 1;
		hcp_analysis_shader->update_editor_shader_matrix_range();
	}
	
	ImGui::SameLine();
	ImGui::SetNextItemWidth(100);
	if (ImGui::DragInt("Y (j)###vemany", &hcp_analysis_shader->max_matrix_y, 1, 1, voxel_hcp_object_to_execute->voxel_object_data.matrix_dimension.y, "%d", ImGuiSliderFlags_AlwaysClamp)) {
		if (hcp_analysis_shader->max_matrix_y <= hcp_analysis_shader->min_matrix_y) hcp_analysis_shader->max_matrix_y = hcp_analysis_shader->min_matrix_y + 1;
		hcp_analysis_shader->update_editor_shader_matrix_range();
	}
	
	y_pos += 30;
	ImGui::SetCursorPosX(50);
	ImGui::SetNextItemWidth(100);
	if (ImGui::DragInt("###veminz", &hcp_analysis_shader->min_matrix_z, 1, 0, voxel_hcp_object_to_execute->voxel_object_data.matrix_dimension.z - 1, "%d", ImGuiSliderFlags_AlwaysClamp)) {
		if (hcp_analysis_shader->min_matrix_z >= hcp_analysis_shader->max_matrix_z) hcp_analysis_shader->min_matrix_z = hcp_analysis_shader->max_matrix_z - 1;
		hcp_analysis_shader->update_editor_shader_matrix_range();
	}
	
	ImGui::SameLine();
	ImGui::SetNextItemWidth(100);
	if (ImGui::DragInt("Z (k)###vemanz", &hcp_analysis_shader->max_matrix_z, 1, 1, voxel_hcp_object_to_execute->voxel_object_data.matrix_dimension.z, "%d", ImGuiSliderFlags_AlwaysClamp)) {
		if (hcp_analysis_shader->max_matrix_z <= hcp_analysis_shader->min_matrix_z) hcp_analysis_shader->max_matrix_z = hcp_analysis_shader->min_matrix_z + 1;
		hcp_analysis_shader->update_editor_shader_matrix_range();
	}
	

	// -----------------------------------------------------------------------------

}

// Adaptation of openframework pointPickerexample to pick and edit hcp voxel matrix values

int hcp_voxel_editor_editing_widget_class::hcp_voxel_selection() {
	int selected_index = -1;

	if (voxel_hcp_object_to_execute) {
		cam = oglfw_globalc::get_current_selected_camera();
		if (cam) {
			//GLFWwindow *cwindow = cam->get_glfw_Window();
			glfw_window_base_class* cwindow = cam->get_glfw_Window();
			if (cwindow) {
				glm::vec2 mouseXY = oglfw_globalc::get_current_mouseXY();

				glm::ivec2 cwinpos = {};

				//if (cwindow)
					//glfwGetWindowPos(cwindow, &cwinpos.x, &cwinpos.y);
					//cwinpos = cwindow->get_window_position();
					cwinpos = cwindow->get_position();
				//else
				//	std::cout << "hcp_voxel_editor_editing_widget_class:display cwindow = nullptr \n" << std::endl;

				mouseXY -= cwinpos;

				if (mouseXY.x > -1 && mouseXY.y > -1 && mouseXY.x <= cwindow->get_width() && mouseXY.y <= cwindow->get_height()) {

					//mouseXY.x -= float(cwinpos.x);
					//mouseXY.y -= float(cwinpos.y);

					if (!cam) {
						std::cout << "hcp_voxel_editor_editing_widget_class:display !cam \n" << std::endl;
					}
					//std::cout << "hcp_voxel_editor_editing_widget_class:display 00000  " << cam->getGlobalPosition().x << " : " << cam->getGlobalPosition().y << " : " << cam->getGlobalPosition().z << std::endl;

					std::vector <voxel_data_type>& voxel_matrix_data = voxel_hcp_object_to_execute->voxel_object_data.voxel_matrix_data;
					int n = int(voxel_matrix_data.size());

					float nearestDistance = 0;
					glm::vec2 nearestVertex = {};
					int nearestIndex = 0;
					glm::vec3  voxel_cart_coord = {};

					glm::vec3 mouse(mouseXY.x, mouseXY.y, 0);
					for (int i = 0; i < n; i++) {
						int voxel_value = voxel_matrix_data[i];
						//glm::vec3  voxel_cart_coord   = voxel_hcp_object_to_execute->voxel_object_data.get_voxel_world_cartesian_coordinate(i);
						voxel_cart_coord = voxel_hcp_object_to_execute->voxel_object_data.get_voxel_world_cartesian_coordinate(i);
						glm::vec3 cur = cam->worldToScreen(voxel_cart_coord);

						//std::cout << "hcp_voxel_editor_editing_widget_class:display 11111  " << cur.x << " : " << cur.y << " : " << cur.z << std::endl;
						//std::cout << "hcp_voxel_editor_editing_widget_class:display 11111  " << voxel_cart_coord.x << " : " << voxel_cart_coord.y << " : " << voxel_cart_coord.z << std::endl;
						float distance = glm::distance(cur, mouse);
						if (i == 0 || distance < nearestDistance) {
							nearestDistance = distance;
							nearestVertex = cur;
							nearestIndex = i;
						}
					}

					// Following begin:end is for debugging. Comment out or delete when finished with
					//ImGui::Begin;
					//	ImGui::SetCursorPosY(700);
					//	ImGui::Text("Debug point picker !!!!");
					//	ImGui::Text("nearestDistance : %f : nearestVertex %f : %f : nearestIndex : %i ", nearestDistance, nearestVertex.x, nearestVertex.y, nearestIndex);
					//	ImGui::Text("mouseXY : %f : %f", mouseXY.x, mouseXY.y);
					//	ImGui::Text("voxel_cart_coord : %i : %i ", cwinpos.x, cwinpos.y);
					//	//ImGui::Text("voxel_cart_coord : %f : %f : %f ", voxel_cart_coord.x, voxel_cart_coord.y, voxel_cart_coord.z);
					//ImGui::End;


					// -------- Display active voxel to query/edit -----------
					// - Highlight selected central voxel to edit with a cirle
					// - and text displaying voxel grid index and value -
					
					// Get drawlist pointer to the current/main viewport displaying 3D voxel graphics
					ImDrawList *draw_list = afw_globalc::get_current_ImGui_DrawList();

					//if (!draw_list) printf("!draw_list\n");

					// get screen 2D coordinate of projected displayed 3D voxel center point
					ImVec2 screen_point = { float(cwinpos.x) + nearestVertex.x, float(cwinpos.y) + nearestVertex.y };

					// Define points to diosplay a line on screen from voxel center point to mouse location
					ImVec2 p1 = screen_point;
					ImVec2 p2 = { float(cwinpos.x) + mouseXY.x,float(cwinpos.y) + mouseXY.y };

					// Draw circle around active voxel and line from active voxel to mouse location
					draw_list->AddCircle(screen_point, 5, ImColor(ImVec4(1.0f, 1.0f, 0.0f, 1.0f)), 20, 1);
					draw_list->AddLine(p1, p2, ImColor(ImVec4(1.0f, 1.0f, 0.0f, 1.0f)), 1.0f);
					
					// Define offsets from active voxel 2D screen loacation to display text
					float x_text_offset = 10.0f;
					float y_text_offset = -10.0f;

					// Define text to display of active voxel index and value
					voxel_data_type value = voxel_hcp_object_to_execute->voxel_object_data.voxel_matrix_data[nearestIndex];
					std::string value_text = std::to_string(nearestIndex) + "\n" + std::to_string(value);

					// Display active voxel index and value
					draw_list->AddText({screen_point.x + x_text_offset,screen_point.y + y_text_offset }, ImColor(50.0f, 45.0f, 255.0f, 255.0f), value_text.c_str());


					// ---------------------------------------------------

					// Old openframework point cloud display - Delete when done with
					// !!!!!!!!!!! Need a substitute for this - DONE above!!!!!!!!!!!!
							//ofSetColor(ofColor::gray);
							//ofDrawLine(nearestVertex, mouse);

							//ofNoFill();
							//ofSetColor(ofColor::yellow);
							//ofSetLineWidth(2);
							//ofDrawCircle(nearestVertex, 4);
							//ofSetLineWidth(1);

							//glm::vec2 offset(10, -10);
							//ofDrawBitmapStringHighlight(ofToString(nearestIndex), mouse + offset);
					// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

//std::cout << "hcp_voxel_editor_editing_widget_class:display 22222  " << nearestVertex.x << " : " << nearestVertex.y << " : "  << std::endl;
//std::cout << "hcp_voxel_editor_editing_widget_class:display 33333  " << mouse.x << " : " << mouse.y << " : "  << std::endl;
//std::cout << "hcp_voxel_editor_editing_widget_class:display 44444  " << nearestIndex   << std::endl;


					if (ImGui::IsKeyReleased(ImGuiKey_Space))// Selected index of the hcp voxel matrix data to perform functions on
						selected_index = nearestIndex;

				}

			}
		}
	}

	return selected_index;
}

void hcp_voxel_editor_editing_widget_class::save_gradient() {
//	std::cout << "Pressed Save gradient button\n";

	hcp_voxel_editor_import_export_class hcp_voxel_editor_import_export;

	char const* patterns[] = { "*.grd" };
	char const* file_pathname = vwDialogs::save_file(nullptr, patterns, 1);

	if (file_pathname == nullptr) {
		if (log_panel != NULL) log_panel->application_log.AddLog("ERROR : No gradient file defined to save gradient data to\n");
		return;
	} 
//else
//printf("save_generation_parameters != NULL %s \n", file_pathname);
//printf("save_generation_parameters != NULL  \n");

//ImGG::Gradient grad_list = hcp_analysis_shader->gradient_widget.gradient();
	ImGG::Gradient grad_list = hcp_analysis_shader->gradient_widget.gradient();
	std::list<ImGG::Mark> gradient_marks = grad_list.get_marks();

//std::cout << "hcp_voxel_editor_editing_widget_class:: update_editor_shader_gradient " << gradient_marks.size() << std::endl;

	// ---------------- Gradient uniforms ------------------------------
	ImGG::Interpolation interpolation_mode = grad_list.interpolation_mode();

	std::string interpolation_mode_s = "Linear";

	if (interpolation_mode != ImGG::Interpolation::Linear)
		interpolation_mode_s = "Step";
		
	std::vector<std::pair<float,glm::vec4>> gradient_data;

	for (ImGG::Mark gradient_mark : gradient_marks) {
		float  pos = gradient_mark.position.get();
		ImVec4 col = gradient_mark.color;

		std::pair<float,glm::vec4> gradient_entry;

		gradient_entry.first  = pos;
		gradient_entry.second = { col.x,col.y,col.z,col.w };

		gradient_data.push_back(gradient_entry);
//std::cout << "hcp_voxel_editor_editing_widget_class:: update_editor_shader_gradient " << pos << ":" << i << std::endl;

	}

	if (hcp_voxel_editor_import_export.export_gradient(file_pathname,interpolation_mode_s,gradient_data)) {
		if (log_panel != NULL) log_panel->application_log.AddLog("INFO :Voxel volume generation parameter data saved to file\n %s\n", file_pathname);
	}

}

void hcp_voxel_editor_editing_widget_class::load_gradient() {
	std::cout << "Pressed Load gradient button\n";

	hcp_voxel_editor_import_export_class hcp_voxel_editor_import_export;

	char const* patterns[] = { "*.grd" };
	char const* file_pathname = vwDialogs::open_file(nullptr, patterns, 1);

	if (file_pathname == nullptr) {
		if (log_panel != NULL) log_panel->application_log.AddLog("ERROR : No gradient file defined to import gradient data from\n");
		return;
	}


	std::string interpolation_mode_s = "";
	std::vector<std::pair<float,glm::vec4>> gradient_data;


	if (!hcp_voxel_editor_import_export.import_gradient(file_pathname,interpolation_mode_s,gradient_data)) {
		if (log_panel != NULL) log_panel->application_log.AddLog("Error : Gradient data could not be imported from file\n %s\n", file_pathname);
		return;
	}

	//ImGG::Gradient grad_list = hcp_analysis_shader->gradient_widget.gradient();
	//grad_list.clear();

	hcp_analysis_shader->gradient_widget.gradient().clear();
	
	if (interpolation_mode_s == "Linear")
		hcp_analysis_shader->gradient_widget.gradient().interpolation_mode() = ImGG::Interpolation::Linear;
	else
		hcp_analysis_shader->gradient_widget.gradient().interpolation_mode() = ImGG::Interpolation::Constant;

	for (std::pair<float,glm::vec4> gradient_mark : gradient_data) {
		ImGG::RelativePosition rel_pos(gradient_mark.first);
		ImGG::ColorRGBA        color = { gradient_mark.second.x,gradient_mark.second.y,gradient_mark.second.z,gradient_mark.second.w };
		ImGG::Mark mark;

		mark.position = rel_pos;
		mark.color    = color;

		hcp_analysis_shader->gradient_widget.gradient().add_mark(mark);
	}


	if (log_panel != NULL) log_panel->application_log.AddLog("INFO :Compute expresion voxel generation parameter data imported from file\n %s\n", file_pathname);

}