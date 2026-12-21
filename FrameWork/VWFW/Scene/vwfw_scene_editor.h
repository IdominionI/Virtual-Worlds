#pragma once

#include "imgui.h"

#include "vwfw_scene.h"

#include "vwfw_scene_manager.h"

//#include "../Animation/vwfw_group_timeline_widget.h"

class vwfw_scene_editor_class {
public:
	vwfw_scene_editor_class() {}
	~vwfw_scene_editor_class() {}

	vwfw_scene_manager_class vwfw_scene_manager;

	//vwfw_animation_timeline_group_widget_class vwfw_animation_timeline_widget;

	glm::vec4 *background_color = nullptr;

	bool *display_crosshairs	= nullptr;
	bool *display_camera_info	= nullptr;
	bool *display_gimbal		= nullptr;

	ImU32 *xhair_color_viewport = nullptr;

	ImVec4 xhair_color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);

	bool display_editor() {
//printf("vwfw_scene_editor_class : display_editor 000\n");
		if (first_run) {
			first_run = false;// If this not placed here then first_run not set to false and get repeated attempts to create a new tree

	//printf("vwfw_scene_editor_class : display_editor AAA\n");
			if (!vwfw_scene_manager.create_vwfw_tree("Scene Objects")) {
//printf("vwfw_scene_editor_class : display_scene_objects_panel !vwfw_scene_manager.create_vwfw_tree\n");
				return false;
			}

			//vwfw_scene_manager.create_animation_timeline();
			//vwfw_animation_timeline_widget = vwfw_scene_manager.vwfw_animation_timeline;
		}

//printf("vwfw_scene_editor_class : display_editor 111\n");
		display_scene_objects_panel();
//printf("vwfw_scene_editor_class : display_editor 222\n");
		vwfw_scene_manager.vwfw_animation_timeline_widget.display_ui();
//printf("vwfw_scene_editor_class : display_editor 222\n");
		render_scene();
//printf("vwfw_scene_editor_class : display_editor 333\n");		
		return true;
	}

	void display_scene_objects_panel(){
		if (ImGui::Begin("Scene")) {
			ImGuiTabBarFlags tab_bar_flags = ImGuiTabBarFlags_None;
			if (ImGui::BeginTabBar("Scene TabBar", tab_bar_flags))
			{
				if (ImGui::BeginTabItem("Scene Objects")){
					vwfw_scene_manager.display_vwfw_tree();
					ImGui::EndTabItem();
				}

				if (ImGui::BeginTabItem("Scene Display")){
					scene_display();
					ImGui::EndTabItem();
				}

				ImGui::EndTabBar();
			}
			ImGui::End();
		}

		if (ImGui::Begin("Components")) {

//printf("vwfw_scene_editor_class : display_scene_objects_panel : component 0000 : %i\n", vwfw_scene_manager.tree_selection.tree_node_selection.size());
			if (vwfw_scene_manager.tree_selection.tree_node_selection.size() > 0) {
//printf("vwfw_scene_editor_class : display_scene_objects_panel : component 1111 : %s\n", vwfw_scene_manager.tree_selection.tree_node_selection[0]->label.c_str());
				if (vwfw_scene_manager.tree_selection.tree_node_selection[0]->tree_node_item_type == afw_tree_node_item_type_enum::tree_leaf) {
//printf("vwfw_scene_editor_class : display_scene_objects_panel : component 2222 : %s\n", vwfw_scene_manager.tree_selection.tree_node_selection[0]->label.c_str());
					vwfw_tree_node_leaf_struct_type* tree_leaf = static_cast<vwfw_tree_node_leaf_struct_type*>(vwfw_scene_manager.tree_selection.tree_node_selection[0]);

					if (tree_leaf) {
//printf("vwfw_scene_editor_class : display_scene_objects_panel : component 3333 : %s : %i \n", tree_leaf->label.c_str(), tree_leaf->scene_object->components.size());
						tree_leaf->scene_object->display_object_ui();
						for (vwfw_component_base_class *componet : tree_leaf->scene_object->components) {
//printf("vwfw_scene_editor_class : display_scene_objects_panel : component AAAA : %s\n",componet->name.c_str());
							componet->display_component_ui();
						}
					}

					
				}

			}
			ImGui::End();//Components
		}
	}

	void render_scene(){
		for (vwfw_object_base_class *scene_object : vwfw_scene_manager.scene_objects) {
//printf("vwfw_scene_editor_class : render_scene 000 %s\n", scene_object->name.c_str());
			if (scene_object->display_object) {
//printf("vwfw_scene_editor_class : render_scene 111 %s\n", scene_object->name.c_str());
				if (scene_object->prepare_to_render_object()) {
//printf("vwfw_scene_editor_class : render_scene 222 %s\n", scene_object->name.c_str());
					if (scene_object->object_shader_program_id > -1) {
//printf("vwfw_scene_editor_class : render_scene 333 %s : %i\n", scene_object->name.c_str(), scene_object->object_shader_program_id);
						vwfw_scene_manager.scene_global_light.update_object_shader_data(scene_object->object_shader_program_id);
//printf("vwfw_scene_editor_class : render_scene 444 %s : %i\n", scene_object->name.c_str(), scene_object->object_shader_program_id);
						vwfw_scene_manager.scene_camera.update_object_shader_data(scene_object->object_shader_program_id);// enable camera details to be accessed by glsl code
//printf("vwfw_scene_editor_class : render_scene 555 %s\n", scene_object->name.c_str());
						scene_object->render_object();
					}
				}
			}
		}
	}

	void scene_display() {
		float x_pos = 10.0f, y_pos = 60.0f;

		text("Scene Display Parameters", x_pos+60, y_pos);

		if (display_crosshairs) {
			y_pos += 40;
			checkbox("###vxhair", "X Hair", x_pos + 100, y_pos, 100, 0, *display_crosshairs);
			ImGui::PushStyleColor(ImGuiCol_Button, xhair_color);// Chanage all the buttons to the grid color until a ImGui::PopStyleColor
			if (ex_button("###plcxh", x_pos + 230, y_pos, 75, 20)) {
				ImGui::OpenPopup("X-Hairs###plcpuxh");
			}
			ImGui::PopStyleColor(1);// This must be present and the number represents the number of previous buttons that have been colored or will have a crash

			if (ImGui::BeginPopup("X-Hairs###plcpuxh")) {
				ImGuiColorEditFlags flags = misc_flags;
				flags |= ImGuiColorEditFlags_NoAlpha; flags |= ImGuiColorEditFlags_NoSidePreview; flags |= ImGuiColorEditFlags_PickerHueWheel;
				ImGui::ColorPicker4("X-Hairs###cpxh", (float*)&xhair_color, flags, ref_color ? &ref_color_v.x : NULL);

				*xhair_color_viewport = ImColor(xhair_color);
				ImGui::EndPopup();
			}
		}

		//x_pos += 100;
		if (display_camera_info) {
			y_pos += 25;
			checkbox("###vcaminfo", "Camera Info", x_pos + 100, y_pos, 100, 0, *display_camera_info);
		}

		if (display_gimbal) {
			y_pos += 25;
			checkbox("###gimbal", "Gimbal", x_pos + 100, y_pos, 100, 0, *display_gimbal);
		}

		y_pos += 50;
		x_pos -= 20;
		text("Viewer Background Color", x_pos + 100, y_pos);

		y_pos += 25;
		x_pos -= 20;

		ImGui::SetCursorPosX(x_pos + 100);
		ImGui::SetCursorPosY(y_pos);
		ImGuiColorEditFlags flags = misc_flags;
		flags |= ImGuiColorEditFlags_NoAlpha; flags |= ImGuiColorEditFlags_NoSidePreview; flags |= ImGuiColorEditFlags_PickerHueWheel;

		if (background_color) {

			ImGui::PushStyleColor(ImGuiCol_Button, { background_color->r,background_color->g,background_color->b,background_color->a });// Chanage all the buttons to the grid color until a ImGui::PopStyleColor
			if (ex_button("###plcvbg", x_pos + 190, y_pos, 75, 20)) {
				ImGui::OpenPopup("Background###plcpubg");
			}
			ImGui::PopStyleColor(1);// This must be present and the number represents the number of previous buttons that have been colored or will have a crash

			if (ImGui::BeginPopup("Background###plcpubg")) {
				ImGuiColorEditFlags flags = misc_flags;
				flags |= ImGuiColorEditFlags_NoAlpha; flags |= ImGuiColorEditFlags_NoSidePreview; flags |= ImGuiColorEditFlags_PickerHueWheel;
				ImGui::ColorPicker4("Background###cpbg", (float*)background_color, flags, ref_color ? &ref_color_v.x : NULL);
				ImGui::EndPopup();
			}
		}
	}

protected:

private:
	bool first_run = true;

	// ********** Color Picker definitions *****************
	bool alpha_preview      = true;
	bool alpha_half_preview = false;
	bool drag_and_drop      = true;
	bool options_menu       = true;
	bool hdr                = false;

	ImGuiColorEditFlags misc_flags = (hdr ? ImGuiColorEditFlags_HDR : 0) | (drag_and_drop ? 0 : ImGuiColorEditFlags_NoDragDrop) | (alpha_half_preview ? ImGuiColorEditFlags_AlphaPreviewHalf : (alpha_preview ? ImGuiColorEditFlags_AlphaPreview : 0)) | (options_menu ? 0 : ImGuiColorEditFlags_NoOptions);

	bool alpha         = true;
	bool alpha_bar     = true;
	bool side_preview  = true;
	bool ref_color     = false;
	ImVec4 ref_color_v = { 1.0f, 0.0f, 1.0f, 0.5f };
	int display_mode   = 0;
	int picker_mode    = 0;


	//int hierarchy_selected_node_ = 0;
	//vwfw_object_base_class    *hierarchy_selected_object_ = nullptr;
	//vwfw_component_base_class *hierarchy_selected_variable_ = nullptr;

	//void display_recursive_scene_object_hierarchyTree(vwfw_object_base_class *scene_object, int* clicked_node)
	//{
	//	if (!scene_object) return;

	//	ImGuiTreeNodeFlags node_flags = ImGuiTreeNodeFlags_OpenOnArrow
	//		| ImGuiTreeNodeFlags_OpenOnDoubleClick
	//		| ((hierarchy_selected_node_ == scene_object->id) ? ImGuiTreeNodeFlags_Selected : 0)
	//		//| ((scene_object->transform()->num_scene_objectren() == 0) ? ImGuiTreeNodeFlags_Leaf : 0)// Consider following if objects can consist of being in a hierachy of parent-scene_object form
	//		| ImGuiTreeNodeFlags_DefaultOpen;

	//	bool node_open = ImGui::TreeNodeEx((void*)(intptr_t)scene_object->id, node_flags, "%s", scene_object->name.c_str());

	//	if (ImGui::IsItemClicked())
	//	{
	//		*clicked_node = scene_object->id;
	//		hierarchy_selected_object_ = scene_object;
	//	}

		// Consider following if objects can consist of being in a hierachy of parent-scene_object form
		//if (node_open)
		//{
		//	for (int i = 0; i < scene_object->scene_objectren.size(); i++)
		//	{
		//		recursiveHierarchyTree(scene_object->scene_objectren(i), clicked_node);
		//	}
		//	ImGui::TreePop();
		//}
	//}

	//void display_recursive_scene_variable_hierarchyTree(vwfw_component_base_class *scene_variable, int* clicked_node)
	//{
	//	if (!scene_variable) return;

	//	ImGuiTreeNodeFlags node_flags = ImGuiTreeNodeFlags_OpenOnArrow
	//		| ImGuiTreeNodeFlags_OpenOnDoubleClick
	//		| ((hierarchy_selected_node_ == scene_variable->id) ? ImGuiTreeNodeFlags_Selected : 0)
	//		//| ((scene_variable->transform()->num_scene_variableren() == 0) ? ImGuiTreeNodeFlags_Leaf : 0)// Consider following if objects can consist of being in a hierachy of parent-scene_variable form
	//		| ImGuiTreeNodeFlags_DefaultOpen;

	//	bool node_open = ImGui::TreeNodeEx((void*)(intptr_t)scene_variable->id, node_flags, "%s", scene_variable->name.c_str());

	//	if (ImGui::IsItemClicked())
	//	{
	//		*clicked_node = scene_variable->id;
	//		hierarchy_selected_variable_ = scene_variable;
	//	}

	//	// Consider following if objects can consist of being in a hierachy of parent-scene_object form
	//	//if (node_open)
	//	//{
	//	//	for (int i = 0; i < scene_object->scene_objectren.size(); i++)
	//	//	{
	//	//		recursiveHierarchyTree(scene_object->scene_objectren(i), clicked_node);
	//	//	}
	//	//	ImGui::TreePop();
	//	//}
	//}

};