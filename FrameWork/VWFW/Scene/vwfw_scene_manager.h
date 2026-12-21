#pragma once

#include "../Tree/vwfw_tree.h"

#include <FrameWork/AFW/ImGUI/ImGuiEx/imgui_widgets.h>

#include "../Animation/vwfw_group_timeline_widget.h"

class vwfw_scene_manager_class : public vwfw_scene_class {
public:
	vwfw_scene_manager_class() {}
	~vwfw_scene_manager_class() {}

	vwfw_tree_class vwfw_tree;

	vwfw_tree_selection_struct_type    tree_selection = {};

	//vwfw_animation_timeline_base_class *vwfw_animation_timeline; // +++++++++++
	vwfw_animation_timeline_group_widget_class vwfw_animation_timeline_widget;

	bool create_vwfw_tree(std::string label) {
//printf("vwfw_scene_manager_class : create_vwfw_tree 000\n");
		if (!vwfw_tree.create_root_tree(label)) {
//printf("vwfw_scene_manager_class : create_vwfw_tree 000\n");
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not initialise scene : Could not create application root tree.\n");
			return false;
		}

//printf("vwfw_scene_manager_class : create_vwfw_tree 000\n");
		if (!initialise_mandatory_scene_objects()) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not define mandatory scene objects.\n");
		}

		return true;
	}

	//void  create_animation_timeline() {
	//	vwfw_animation_timeline = new vwfw_animation_timeline_base_class;
	//	if (!vwfw_animation_timeline) {
	//		afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not initialise objects animation timeline.\n");
	//	}
	//}

	bool initialise_mandatory_scene_objects() {
		if (!add_scene_mandatory_camera_object()) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not initialise scene : Could not add scene camera.\n");
		}

		if (!add_scene_mandatory_global_light_object()) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not initialise scene : Could not add scene light.\n");
		}

		if (!add_scene_mandatory_reference_grid()) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not initialise scene : Could not add scene reference grid.\n");
		}


		// Add other default scene objects and parameters here.


		return true;
	}

	void delete_scene_mandatory_objects() {
		vwfw_tree_class *root_tree_node = vwfw_tree.get_tree_root_node(&vwfw_tree);

		for (int i = root_tree_node->leaves.size() - 1; i >= 0; i--) {
			if (root_tree_node->leaves[i]->scene_object->mandatory_scene_object) {
				vwfw_tree.delete_branch_leaf( root_tree_node, root_tree_node->leaves[i]->tree_node_id, false);
				delete_scene_object(scene_objects[i]);
			}
		}
	}

	bool add_scene_mandatory_camera_object() {
		scene_camera.name = "Camera";
		scene_camera.initialise_object();
		if (!add_scene_object(&scene_camera)) { return false; }
		if (!vwfw_tree.add_scene_object_leaf(&scene_camera, vwfw_tree.get_tree_root_node(&vwfw_tree))) { return false;}

		return true;
	}

	bool add_scene_mandatory_global_light_object() {
		scene_global_light.name = "Global Light";
		scene_global_light.initialise_object();
		if (!add_scene_object(&scene_global_light)) { return false; }
		if (!vwfw_tree.add_scene_object_leaf(&scene_global_light, vwfw_tree.get_tree_root_node(&vwfw_tree))) { return false; }

		return true;
	}

	bool add_scene_mandatory_reference_grid() {
		reference_grid_glsl.name = "Reference Grid";
		reference_grid_glsl.initialise_object();
		if (!add_scene_object(&reference_grid_glsl)) { return false; }
		if (!vwfw_tree.add_scene_object_leaf(&reference_grid_glsl, vwfw_tree.get_tree_root_node(&vwfw_tree))) { return false; }


		//reference_grid_glsl.vw_scene = vw_scene;
		//if (!reference_grid_glsl.create_scene_ref_grid_object()) {
		//	afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "run_loop :Reference grid object could not be created. !!!!");
		//	// exit(0);
		//}
		//else {
		//	afw_globalc::get_current_logger()->log(LogLevel::INFO, "run_loop :Reference grid object created. ????? !!!!");
		//	//parameter_panel.viewport_properties_widget.reference_grid = reference_grid_glsl.ref_grid;
		//}

		return true;
	}

	void delete_vwfw_tree(bool delete_disc_directory) {
		afw_globalc::get_current_logger()->log(LogLevel::INFO, "#### DELETING WEB SITE DATA #####\n");
		vwfw_tree.delete_vwfw_tree(delete_disc_directory);
		afw_globalc::get_current_logger()->log(LogLevel::INFO, "#### WEB SITE DATA DELETED #####\n");
	}

	bool display_vwfw_tree() {
		if (vwfw_tree.tree_node_item_type != afw_tree_node_item_type_enum::root_tree_node) {
			afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "display_root_tree ::  Root tree item type not valid");
			return false;
		}

		std::string label = vwfw_tree.label;

		if (ImGui::TreeNode(label.c_str())) {
			display_tree_branch(&vwfw_tree);
			ImGui::TreePop();
		}

		return true;
	}

	bool display_tree_branch(vwfw_tree_class* tree_branch) {
		if (!tree_branch) {
			afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "display_tree_branch ::  Tree branch not defined ie nullptr.");
			return false;
		}

		if (tree_branch->tree_node_item_type == afw_tree_node_item_type_enum::undefined) {
			afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "display_tree_branch ::  Tree Branch item type not defined");
			return false;
		}

		if (tree_branch->tree_node_item_type == afw_tree_node_item_type_enum::root_tree_node) {
			if (ImGui::GetIO().KeyCtrl && ImGui::IsItemClicked(ImGuiMouseButton_Right)) {
printf("display_tree_branch :move to root tree branch: %s %i \n", tree_branch->label.c_str(),tree_branch->tree_item_type_id);
				//vwfw_tree.perform_selection_move(tree_branch, tree_selection); // testing only : in future will have menu selection to move, delete, copy, paste rename and other tasks
				tree_selection.clear_selection();
			}
		}

//printf("vwfw_scene_manager_class : display_tree_branch : 1111 \n");
		if(tree_branch->tree_node_item_type == afw_tree_node_item_type_enum::root_tree_node){
			if (ImGui::BeginPopupContextItem("Add Object", ImGuiPopupFlags_MouseButtonRight)) {
				if (ImGui::BeginMenu("Object ... ##01")) {
					if (ImGui::BeginMenu("HCP Voxel point cloud ... ##01")) {
						if (ImGui::MenuItem("Add HCP Voxel point cloud")) {
printf("vwfw_scene_manager_class : display_tree_branch : add HCP voxel \n");
							add_new_object_action  = true;
							add_new_object_type_id = HCP_VOXEL_OBJECT_TYPE_ID;
							object_action_branch   = tree_branch;
						}

						if (ImGui::MenuItem("Import HCP Voxel point cloud")) {
printf("vwfw_scene_manager_class : display_tree_branch : import HCP voxel \n");
							//import_new_tree_scene_object(tree_branch, HCP_VOXEL_OBJECT_TYPE_ID);
						}

						// Add others below

						ImGui::EndMenu();
					}

					if (ImGui::BeginMenu("Hex Surface ... ##01")) {

						if (ImGui::MenuItem("Add Hex surface point cloud")) {
printf("vwfw_scene_manager_class : display_tree_branch : add HEX Surface \n");
							add_new_object_action  = true;
							add_new_object_type_id = HEX_SURFACE_OBJECT_TYPE_ID;
							object_action_branch   = tree_branch;
						}

						if (ImGui::MenuItem("Import Hex surface point cloud")) {
printf("vwfw_scene_manager_class : display_tree_branch : Import HEX Surface \n");
							//import_new_tree_scene_object(tree_branch, HEX_SURFACE_OBJECT_TYPE_ID);
						}

						// Add others below

						ImGui::EndMenu();
					}

					if (ImGui::BeginMenu("Mesh Object... ##01")) {
						if (ImGui::MenuItem("Add plane Mesh Object")) {
//printf("vwfw_scene_manager_class : display_tree_branch : add mesh object \n");
							add_new_object_action          = true;
							add_new_object_type_id         = MESH_OBJECT_TYPE_ID;
							add_new_object_category_id     = CATEGORY_TYPE_ID_SCENE_MESH_OBJECT;
							add_new_object_sub_category_id = SUB_CATEGORY_TYPE_ID_SCENE_PLANE_OBJECT;
							object_action_branch           = tree_branch;
						}

						if (ImGui::MenuItem("Import mesh object")) {
printf("vwfw_scene_manager_class : display_tree_branch : import HCP voxel \n");
							//import_new_tree_scene_object(tree_branch, HCP_VOXEL_OBJECT_TYPE_ID);
						}

						// Add others below

						ImGui::EndMenu();
					}

					ImGui::EndMenu();
				}
				ImGui::EndPopup();
			}

			if (add_new_object_action && object_action_branch) {
//printf("define_object_name child AAAA %i :  %s\n", object_name.size(), object_name.c_str());

				if (define_object_name(object_name, add_new_object_action)) {
//printf("define_object_name child BBBB %i :  %s\n", object_name.size(), object_name.c_str());
					add_new_tree_scene_object(object_action_branch, object_name, add_new_object_type_id);
					object_action_branch = nullptr;
					object_name = "Object";
					add_new_object_action = false;
				}
			}

		}


		// Tree branch menus and functions
		for (int i = 0; i < tree_branch->branches.size(); i++) {
			vwfw_tree_class* child_tree_branch = tree_branch->branches[i];
			std::string label = child_tree_branch->icon_id + child_tree_branch->label;

			ImGuiTreeNodeFlags branch_node_flags = branch_base_node_flags;
			if (child_tree_branch->selected) branch_node_flags |= ImGuiTreeNodeFlags_Selected;

			bool node_open = ImGui::TreeNodeEx((void*)(intptr_t)child_tree_branch->tree_node_id, branch_node_flags, label.c_str());
			// ----------------- BRANCH SELECTION --------------
			if (!ImGui::GetIO().KeyCtrl && selected_tree_branch_label()) {
				if (tree_selection.is_currently_selected(child_tree_branch))
					tree_selection.remove_tree_node_selection(child_tree_branch);
				else {
					tree_selection.clear_selection();
					tree_selection.add_tree_node_selection(child_tree_branch);
				}
//printf("display_tree_branch : single selected tree_branch  : %i : %s : %s \n", i , child_tree_branch->label.c_str(),  child_tree_branch->item_path.extension().string().c_str());
			}

			if (ImGui::GetIO().KeyCtrl && selected_tree_branch_label()) {
				if (tree_selection.is_currently_selected(child_tree_branch))
					tree_selection.remove_tree_node_selection(child_tree_branch);
				else
					tree_selection.add_tree_node_selection(child_tree_branch);
//printf("display_tree_branch : multiple selected branch: %s : %i \n", child_tree_branch->label.c_str(), i);
			}
			// -----------------------------------------------------

			std::string tree_branch_popup_id = std::to_string(child_tree_branch->tree_node_id);

			if (ImGui::BeginPopupContextItem(tree_branch_popup_id.c_str(), ImGuiPopupFlags_MouseButtonRight)) {
				selected_menu_branch_index = child_tree_branch->tree_node_id;// Need child_tree_branch->tree_node_id in this to prevent functions being executed for every tree leaf item
				action_tree_node = child_tree_branch;

//printf("display_tree_branch :IsItemClicked: %s : %i \n", child_tree_branch->label.c_str(), i);
				if (ImGui::BeginMenu("Tree branch ...")) {
//printf("display_tree_branch :BeginMenu: %s : %i \n", child_tree_branch->label.c_str(), i);

					if (ImGui::BeginMenu("Object ... ##01")) {
						if (ImGui::MenuItem("Add new object")) {
printf("vwfw_scene_manager_class : display_tree_branch : add HCP voxel \n");
							add_new_object_branch_action = true;
							add_new_object_type_id = child_tree_branch->tree_item_type_id;
						}

						if (ImGui::MenuItem("Import object")) {
printf("vwfw_scene_manager_class : display_tree_branch : add HCP voxel \n");
							//import_object_action = true;
						}

						ImGui::EndMenu();
					}


					if (ImGui::BeginMenu("Select ...")) {
						ImGui::SeparatorText("Selection ");
						if (ImGui::MenuItem("Add branch to selection")) {
//printf("Add Branch :MenuItem: %s : %i \n", child_tree_branch->label.c_str(), i);
							add_branch_to_selection(child_tree_branch);
						}

						if (ImGui::MenuItem("Remove branch from selection")) {
//printf("Remove Branch :MenuItem: %s : %i \n", child_tree_branch->label.c_str(), i);
							remove_branch_from_selection(child_tree_branch);
						}

						// !!!!! Add more file types to select here !!!!!!
						if (ImGui::MenuItem("Invert selected items")) {
//printf("Invert branch items :MenuItem: %s : %i \n", child_tree_branch->label.c_str(), i);
							invert_tree_branch_selection(child_tree_branch);
						}

						if (ImGui::MenuItem("Deselect branch items")) {
//printf("Deselect branch items :MenuItem: %s : %i \n", child_tree_branch->label.c_str(), i);
							deselect_all_branch_items(child_tree_branch);
						}

						if (ImGui::MenuItem("Delete branch selected items")) {
//printf("Delete branch selected items :MenuItem: %s : %i \n", child_tree_branch->label.c_str(), i);
							delete_selected_branch_items(child_tree_branch);
						}

						ImGui::EndMenu();
					}

					ImGui::SeparatorText("Action");

					if (ImGui::MenuItem("Delete Branch")) {
//printf("Delete selected items :MenuItem: %s : %i \n", child_tree_branch->label.c_str(), i);
						perform_delete_branch = true;
					}

					if (ImGui::MenuItem("Delete All Branch Items")) {
//printf("Delete selected items :MenuItem: %s : %i \n", child_tree_branch->label.c_str(), i);
						perform_delete_branch_items = true;
					}

					ImGui::EndMenu();
				}
				ImGui::EndPopup();


			}

			if (perform_selection_move_and_update && selected_menu_branch_index == child_tree_branch->tree_node_id) { // Need i in this to prevent this function being executed for every tree leaf item
//printf("display_tree_branch :move to child branch 000: %s : %i \n", child_tree_branch->label.c_str(), i);
				//vwfw_tree.perform_selection_move(child_tree_branch, tree_selection);
				tree_selection.clear_selection();
				perform_selection_move_and_update = false;
			}

			if (perform_delete_branch && selected_menu_branch_index == child_tree_branch->tree_node_id) { // Need i in this to prevent this function being executed for every tree leaf item
//printf("display_tree_branch :delete selected branch 000: %s : %i : %i \n", child_tree_branch->label.c_str(), i, tree_branch->branches.size());
				delete_scene_branch(child_tree_branch);
				vwfw_tree.delete_vwfw_tree_branch(child_tree_branch, true);
				tree_selection.clear_selection();
				perform_delete_branch = false;
			}

			if (perform_delete_branch_items && selected_menu_branch_index == child_tree_branch->tree_node_id) { // Need i in this to prevent this function being executed for every tree leaf item
//printf("display_tree_branch :delete selected branch 000: %s : %i : %i \n", child_tree_branch->label.c_str(), i, tree_branch->branches.size());
				delete_scene_branch_objects(child_tree_branch);
				vwfw_tree.delete_vwfw_tree_branch_leaves(child_tree_branch);
				tree_selection.clear_selection();
				perform_delete_branch_items = false;
			}
			// !!!!!!!!!!!!!!!!!!!!!!!!!

			if (node_open) {
				display_tree_branch(child_tree_branch);
				ImGui::TreePop();
				//node_open = false;
			}

			if (add_new_object_branch_action && selected_menu_branch_index == child_tree_branch->tree_node_id) {
//printf("define_object_name child Branch AAAA %i :  %s\n", object_name.size(), object_name.c_str());
				if (define_object_name(object_name, add_new_object_branch_action)) {
//printf("define_object_name child branch BBBB %i :  %s\n", object_name.size(), object_name.c_str());
					add_new_tree_scene_object(child_tree_branch, object_name, add_new_object_type_id);
					object_name = "Object";
					add_new_object_branch_action = false;
				}
			}
		}

		// Tree leaf menus and functions
		for (int j = 0; j < tree_branch->leaves.size(); j++) {
			vwfw_tree_node_leaf_struct_type* child_tree_leaf = tree_branch->leaves[j];// Need reference to update child tree leaf to and from links 
			std::string label = child_tree_leaf->icon_id + child_tree_leaf->label;

			ImGuiTreeNodeFlags leaf_node_flags = leaf_base_node_flags;
			if (child_tree_leaf->selected) leaf_node_flags |= ImGuiTreeNodeFlags_Selected;

			ImGui::TreeNodeEx((void*)(intptr_t)child_tree_leaf->tree_node_id, leaf_node_flags, label.c_str());

			// ----------------- LEAF SELECTION --------------

			if (!ImGui::GetIO().KeyCtrl && ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
				if (tree_selection.is_currently_selected(child_tree_leaf))
					tree_selection.remove_tree_node_selection(child_tree_leaf);
				else {
					tree_selection.clear_selection();
					tree_selection.add_tree_node_selection(child_tree_leaf);
				}
//printf("display_tree_branch : single selected leaf  : %s : %i : %s \n", child_tree_leaf->label.c_str(), j, child_tree_leaf->scene_object->name.c_str());
				selected_menu_item_index = -1;
			}

			if (ImGui::GetIO().KeyCtrl && ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
				if (tree_selection.is_currently_selected(child_tree_leaf))
					tree_selection.remove_tree_node_selection(child_tree_leaf);
				else
					tree_selection.add_tree_node_selection(child_tree_leaf);
//printf("display_tree_branch : multiple selected leaf : %s : %i : %s \n", child_tree_leaf->label.c_str(), j, child_tree_leaf->scene_object->name.c_str());
				selected_menu_item_index = -1;
			}
			// -----------------------------------------------------

			std::string tree_item_popup_id = std::to_string(child_tree_leaf->tree_node_id);

			if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {// Must have ImGui::IsItemHovered() or the first leaf of the banch is selected
				tree_selection.clear_selection();
				tree_selection.add_tree_node_selection(child_tree_leaf);
printf("Double click selection 000 : MenuItem: %s : %i \n", child_tree_leaf->label.c_str(), j);
//printf("Double click selection 111 : MenuItem: %s : %i \n", tree_selection.tree_node_selection[0]->label.c_str(), i);
				open_item_application();
				selected_menu_item_index = -1;
				break; // This is needed or will get open_item_application(tree_selection) executed for the number of leaf entries in in the tree branch
			}

			if (ImGui::BeginPopupContextItem(tree_item_popup_id.c_str(), ImGuiPopupFlags_MouseButtonRight)) {
				selected_menu_item_index = child_tree_leaf->tree_node_id;// Need child_tree_leaf->tree_node_id in this to prevent functions being executed for every tree leaf and tree branch item
				action_tree_node = child_tree_leaf;
//printf("display_tree_branch :IsItemClicked: %s : %i \n", child_tree_leaf->label.c_str(), j);
				if (ImGui::BeginMenu("Tree node ...")) {
//printf("display_tree_branch :BeginMenu: %s : %i \n", child_tree_branch->label.c_str(), i);
					ImGui::SeparatorText("Selection");
					if (ImGui::MenuItem("Add to selection")) {
//printf("Add to selection :MenuItem: %s : %i \n", child_tree_leaf->label.c_str(), j);
						tree_selection.add_tree_node_selection(child_tree_leaf);
					}

					if (ImGui::MenuItem("Remove from selection")) {
//printf("Remove from selection :MenuItem: %s : %i \n", child_tree_leaf->label.c_str(), j);
						tree_selection.remove_tree_node_selection(child_tree_leaf);
					}

					//if (tree_selection.tree_node_selection.size() > 0) {
					ImGui::SeparatorText("Action");

					if (ImGui::MenuItem("Add to animation timeline")) {
//printf("Add to animation timeline :MenuItem: %i \n", j);
						add_to_animation_timeline(tree_branch, child_tree_leaf);
//vwfw_tree.delete_branch_leaf(tree_branch, child_tree_leaf->tree_node_id, true);

					}

					if (ImGui::MenuItem("Delete selected item")) {
//printf("Delete selected item :MenuItem: %i \n", j);
						delete_branch_leaf(tree_branch, child_tree_leaf);
						//vwfw_tree.delete_branch_leaf(tree_branch, child_tree_leaf->tree_node_id, true);

					}

					if (ImGui::MenuItem("Rename item")) {
//printf("Rename selected items :MenuItem: %i \n", j);
						open_rename_branch_leaf_popup = true;
					}

					if (ImGui::MenuItem("Duplicate item")) {
//printf("Make a copy of selected items :MenuItem: %i \n",j);
						duplicate_branch_leaf(tree_branch, child_tree_leaf);
						//vwfw_tree.create_copy_of_leaf(tree_branch, child_tree_leaf->tree_node_id);
					}

					if (ImGui::MenuItem("Save item")) {
//printf("Make a copy of selected items :MenuItem: %i \n",j);
						save_leaf_object(tree_branch, child_tree_leaf->tree_node_id);
					}

					ImGui::Separator();

					//std::string extension = FW::stringtools::toLowerCase(child_tree_leaf->item_path.extension().string());




					ImGui::Separator();
					/*
											if (ImGui::BeginMenu("Open With ...")) {
					printf("Open With :Menu: %i \n", i);

												if (ImGui::MenuItem("Test Open Menu Item")) {
					printf("Test Open Menu Item :MenuItem: %i \n", i);
												}

												ImGui::EndMenu();
											}
					*/
					//}


					ImGui::EndMenu();
				}
				ImGui::EndPopup();
			}


			// #################### TESTING BLOCK TO BE INTEGRATED WHEN PROJECT STARTED UP OR UPDATED ######################
			//if (ImGui::GetIO().KeyCtrl && ImGui::IsItemClicked(ImGuiMouseButton_Middle)) { // testing only : in future will have menu selection to move, delete, copy, paste rename and other tasks
			//	define_leaf_html_node_links(tree_branch,child_tree_leaf);
//printf("display_tree_branch html_nodes 00 \n");
//printf("display_tree_branch html_nodes : %i \n", html_nodes.size());
//printf("display_tree_branch html_nodes : %i :: %s\n", html_nodes.size(), html_nodes[0].item_path.string().c_str());

			//}

			if (open_rename_branch_leaf_popup && selected_menu_item_index == child_tree_leaf->tree_node_id) {
//std::cout << "open_rename_branch_leaf_popup && selected_menu_item_index == child_tree_leaf->tree_node_id " << child_tree_leaf->scene_object->name << " : " << child_tree_leaf->tree_node_id << "\n";
				if (define_object_name(child_tree_leaf->scene_object->name, open_rename_branch_leaf_popup)) {
//printf("rename_name child ZZZZ %i :  %s\n", child_tree_leaf->scene_object->name.size(), child_tree_leaf->scene_object->name.c_str());
					child_tree_leaf->label = child_tree_leaf->scene_object->name;
				}

			}
		}

		return true;
	}

	void delete_scene_branch(vwfw_tree_class *tree_branch_to_delete) {
		if (!tree_branch_to_delete) { return; }
		if (tree_branch_to_delete->tree_node_item_type == afw_tree_node_item_type_enum::root_tree_node) { return; }

		for (int i = 0; i < tree_branch_to_delete->branches.size(); i++) {
			delete_scene_branch(tree_branch_to_delete->branches[i]);
		}

		delete_scene_branch_objects(tree_branch_to_delete);
	}

	void delete_scene_branch_objects(vwfw_tree_class *tree_branch_to_delete_objbects_in) {
		if (!tree_branch_to_delete_objbects_in) { return; }

		for (int i = tree_branch_to_delete_objbects_in->leaves.size() - 1; i >= 0; i--) {
//printf("delete_vwfw_tree_branch 111 leaves %s \n", tree_branch_to_delete->leaves[i]->item_path.string().c_str());
			if(!tree_branch_to_delete_objbects_in->leaves[i]->scene_object->mandatory_scene_object)
				{delete_scene_object(tree_branch_to_delete_objbects_in->leaves[i]->scene_object->id);}
		}
	}


	// -------------------------------
	bool define_object_name(std::string &oldname, bool &add_new_object_action) {
//printf("define_object_name !!!!!! 000\n");

		bool name_defined = false;
		std::string old_name = oldname;
		float x_pos = 10.0f;
		float y_pos = 10.0f;

		ImGui::OpenPopup("Define");

		// Always center this window when appearing
		// If do not do this will get this popup not allways appearing on screen 
		// in a position that the user can interact with. CRITICAL !!!!!
		ImVec2 center = ImGui::GetMainViewport()->GetCenter();
		ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

		if (ImGui::BeginPopupModal("Define", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
//printf("define_object_name !!!!!! 111\n");

			ImGui::Text("Enter a name for object");

			ImGui::InputText("Object Name##don", &oldname, ImGuiInputTextFlags_CallbackCharFilter, Input_Filters::name);

			y_pos += 60.0f;

			if (ex_button("Accept##don", x_pos, y_pos, 100.0f, 30.0f)) {
				name_defined = true;
				add_new_object_action = false;
			}

			if (ex_button("Cancel##don", x_pos + 250, y_pos, 100.0f, 30.0f)) {
				oldname = "Object";
				name_defined = false;
				add_new_object_action = false;
			}

//printf("define_object_name !!!!!! 2222\n");
			ImGui::EndPopup();
		}

//		ImGui::EndPopup();
//printf("define_object_name !!!!!! 3333\n");
		return name_defined;
	}


	bool add_new_tree_scene_object(vwfw_tree_class* tree_branch,std::string object_name, data_type_id object_item_type_id) {
		if (!tree_branch) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "#### could not add_scene_object_leaf : tree branch not defined #####\n");
			return false;
		}

		bool tree_branch_exists = false;
		vwfw_tree_class* tree_branch_to_add_to = tree_branch;
		if (tree_branch->tree_node_item_type == afw_tree_node_item_type_enum::root_tree_node) {
			for (vwfw_tree_class* sub_branch : tree_branch->branches) {
				if (sub_branch->tree_item_type_id == object_item_type_id) {
					tree_branch_exists = true;
					tree_branch_to_add_to = sub_branch;
				}
			}

			if (!tree_branch_exists) {
				std::string branch_label = get_scene_object_tree_branch_label(object_item_type_id);
				tree_branch_to_add_to = vwfw_tree.create_tree_branch(tree_branch, branch_label, object_item_type_id);

				if (!tree_branch_to_add_to) {
					afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "#### could not add scene bject : Could not create tree branch to add object to #####\n");
					return false;
				}
			}
		}

		switch (object_item_type_id) {
			//case HCP_VOXEL_OBJECT_TYPE_ID : {add_object<vwfw_test_object>(tree_branch_to_add_to, object_name); break;}
			case HCP_VOXEL_OBJECT_TYPE_ID   : {add_object<hcp_voxel_object_class>(tree_branch_to_add_to, object_name); break;}
			case HEX_SURFACE_OBJECT_TYPE_ID : {add_object<hex_surface_object_class>(tree_branch_to_add_to, object_name); break;}
			case MESH_OBJECT_TYPE_ID        : {add_mesh_object(tree_branch_to_add_to, object_name); break;}
			// Other  item types go below 
		}

		return true;
	}

	//void add_mesh_object(vwfw_tree_class* tree_branch, std::string object_name, data_type_id object_sub_category_id) {
	void add_mesh_object(vwfw_tree_class* tree_branch, std::string object_name) {
		switch (add_new_object_sub_category_id) {
			case SUB_CATEGORY_TYPE_ID_SCENE_PLANE_OBJECT : { add_object<vwfw_plane_object_class>(tree_branch, object_name); break; }
		}

		//if(object_sub_category_id == SUB_CATEGORY_TYPE_ID_SCENE_PLANE_OBJECT) { add_object<vwfw_plane_object_class>(tree_branch, object_name); }

	}

	std::string get_scene_object_tree_branch_label(data_type_id object_item_type_id) {
		switch (object_item_type_id) {
			case HCP_VOXEL_OBJECT_TYPE_ID   : {return "HCP Voxel objects"; break; }
			case HEX_SURFACE_OBJECT_TYPE_ID : {return "Hex Surface objects"; break; }
			case MESH_OBJECT_TYPE_ID	    : {return "Mesh objects"; break; }
			// Other  item types go below
		}
	}

	template <typename T>
	bool add_object(vwfw_tree_class *tree_branch, std::string object_name){
		//vwfw_test_object *to = new vwfw_test_object;
		T *to = new T;
		to->initialise_object();
		to->name = object_name;

		add_scene_object(to);

		vwfw_tree.add_scene_object_leaf(to, tree_branch);

		return true;
	}
	// -------------------------------


	// ============================
	void select_branch_leaf_items(vwfw_tree_class* tree_branch, int item_category, bool add_to_selection = false) {
		if (!add_to_selection) tree_selection.clear_selection();

		for (vwfw_tree_node_leaf_struct_type* leaf : tree_branch->leaves) {
			//printf("display_tree_branch : select_branch_leaf_items : %s  \n", leaf->label.c_str());
			//if(leaf->afw_file_item_category_type == afw_file_item_category_type_enum::image)
			//printf("display_tree_branch : afw_file_item_category_type_enum::image : %s  \n", leaf->label.c_str());

			if (leaf->tree_item_type_id == item_category) { //leaf is of catergory to be selected
				//bool selected = false;
				////if (add_to_selection) { //if adding to selection check not already seleced
				//for (vwfw_tree_node_item_struct_type* selected_item : tree_selection.tree_node_selection) {
				//	if (selected_item->item_path == leaf->item_path) {
				//		selected = true;
				//		break;
				//	}
				//}
				////}
				//if (!selected) tree_selection.add_tree_node_selection(leaf);

				tree_selection.add_tree_node_selection(leaf);
			}
		}

		// !!!!!!!!! RECURSIVE ALGOROTHIM TO ADD ALL SUB BRANCH TREE ITEMS SHOULD LOOK LIKE THIS !!!!!!!!!!
		//for (vwfw_tree_class* child_tree_branch : tree_branch->branches) {
		//	select_branch_leaf_items(child_tree_branch,item_category, true);
		//}
	}

	void duplicate_branch_leaf(vwfw_tree_class* tree_branch, vwfw_tree_node_leaf_struct_type* child_tree_leaf) {
		vwfw_object_base_class *duplicate_object = duplicate_scene_object(child_tree_leaf->scene_object->id);
		if (duplicate_object) {
			vwfw_tree.add_scene_object_leaf(duplicate_object, tree_branch);
		}
	}

	void add_to_animation_timeline(vwfw_tree_class* tree_branch, vwfw_tree_node_leaf_struct_type* child_tree_leaf) {
printf("vwfw_scene_manager_class : add_to_animation_timeline : 000 \n");
		child_tree_leaf->scene_object->add_object_to_animation_timline(vwfw_animation_timeline_widget);

	}

	void delete_branch_leaf(vwfw_tree_class* tree_branch, vwfw_tree_node_leaf_struct_type* child_tree_leaf) {
//printf("vwfw_scene_manager_class : delete_branch_leaf : 000 \n");
		if (delete_scene_object(child_tree_leaf->scene_object->id)) {
//printf("vwfw_scene_manager_class : delete_branch_leaf : 111 \n");
			tree_selection.remove_tree_node_selection(child_tree_leaf);
			vwfw_tree.delete_branch_leaf(tree_branch, child_tree_leaf->tree_node_id, true);
//printf("vwfw_scene_manager_class : delete_branch_leaf : 222 \n");
		}

	}

	void deselect_all_branch_items(vwfw_tree_class* tree_branch) {
		for (vwfw_tree_node_leaf_struct_type* leaf : tree_branch->leaves) {
			tree_selection.remove_tree_node_selection(leaf);
		}

		// !!!!!!!!! RECURSIVE ALGOROTHIM TO ADD ALL SUB BRANCH TREE ITEMS SHOULD LOOK LIKE THIS !!!!!!!!!!
		//for (vwfw_tree_class* child_tree_branch : tree_branch->branches) {
		//	deselect_all_branch_items(child_tree_branch);
		//}
	}

	void delete_selected_branch_items(vwfw_tree_class* tree_branch) {
		for (int leafi = tree_branch->leaves.size() - 1; leafi > -1; leafi--) {
			vwfw_tree_node_leaf_struct_type* leaf = tree_branch->leaves[leafi];
			if (leaf->selected) {
				vwfw_tree.delete_branch_leaf(tree_branch, leaf->tree_node_id, true);
				//vwfw_tree.delete_branch_leaf(tree_branch, leaf->tree_node_id, false);
				tree_selection.remove_tree_node_selection(leaf);
			}
		}
	}

	void invert_tree_branch_selection(vwfw_tree_class* tree_branch) {
		vwfw_tree_selection_struct_type branch_tree_invert_selection;

		// Create list of unselected items  in branch
		for (vwfw_tree_node_leaf_struct_type* leaf : tree_branch->leaves) {
			if (!leaf->selected) {
				branch_tree_invert_selection.add_tree_node_selection(leaf);
			}
		}

		// Remove currently selected branch items from selection list
		for (vwfw_tree_node_leaf_struct_type* leaf : tree_branch->leaves) {
			for (int i = tree_selection.tree_node_selection.size() - 1; i > -1; i--) {
				if (leaf->tree_node_id == tree_selection.tree_node_selection[i]->tree_node_id) {
//printf("invert_tree_branch_selection :: %s : %s \n", leaf->item_path.string().c_str(), tree_selection.tree_node_selection[i]->item_path.string().c_str());
					if (leaf->selected) {
//printf("invert_tree_branch_selection AAAA:: %s : %s \n", leaf->item_path.string().c_str());
						tree_selection.remove_tree_node_selection(leaf);
					}
				}
			}
		}

		// Add unselected branch items to selection list
		for (int i = 0; i < branch_tree_invert_selection.tree_node_selection.size(); i++) {
//printf("invert_tree_branch_selection 000 :: %s  \n", branch_tree_invert_selection.tree_node_selection[i]->item_path.string().c_str());
			tree_selection.add_tree_node_selection(branch_tree_invert_selection.tree_node_selection[i]);
//printf("invert_tree_branch_selection 000AAA :: %i  \n", tree_selection.tree_node_selection.size());
		}

	//printf("invert_tree_branch_selection 111!!!! :: \n");
	//printf("invert_tree_branch_selection 111AAA :: %i  \n", tree_selection.tree_node_selection.size());
	//
	//		for (int i = 0; i< tree_selection.tree_node_selection.size(); i++) {
	//printf("invert_tree_branch_selection 111 :: %s  \n", tree_selection.tree_node_selection[i]->item_path.string().c_str());
	//		}

	}

	void add_branch_to_selection(vwfw_tree_class* tree_branch) {
		if (!tree_selection.is_currently_selected(tree_branch)) tree_selection.add_tree_node_selection(tree_branch);
		printf("display_tree_branch : add_branch_to_selection : %s  \n", tree_branch->label.c_str());
	}

	void remove_branch_from_selection(vwfw_tree_class* tree_branch) {
		if (tree_selection.is_currently_selected(tree_branch)) tree_selection.remove_tree_node_selection(tree_branch);
printf("display_tree_branch : remove_branch_from_selection : %s  \n", tree_branch->label.c_str());
	}

	// ------------------------------------------------------------------------------
	//void perform_create_vwfw_tree_branch(vwfw_tree_class* parent_branch) {
	//	if (!parent_branch) return;

		//if (ImGui::Begin("Create file Directory", nullptr, ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoCollapse)) {
		//	//printf("rename_tree_branch !!!!!! 111\n");

		//	float x_pos = 10.0f;
		//	float y_pos = 40.0f;
		//	int   name_length = 100;

		//	ascii_text_input("New Directory Name", new_dir_name_s, x_pos, y_pos, name_length);

		//	y_pos += 60.0f;

		//	if (ex_button("Create##ctbcb", x_pos, y_pos, 100.0f, 30.0f)) {
		//		std::string new_branch_name = new_dir_name_s.c_str();
		//		//std::cout << "perform_create_ws_tree_branch : " << parent_branch->item_path.string() << " : " << new_branch_name << "\n";
		//		ws_tree.create_ws_tree_branch(parent_branch, new_branch_name);

		//		perform_create_branch = false;
		//	}

		//	if (ex_button("Cancel##ctbnb", x_pos + 250, y_pos, 100.0f, 30.0f)) {
		//		perform_create_branch = false;
		//	}
		//	//printf("rename_tree_branch !!!!!! EEEEE\n");
		//	ImGui::End();
		//}

	//}

	//bool add_new_tree_branch_object(vwfw_tree_class *tree_branch) {
	//	if (!tree_branch) {
	//		afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "add_new_tree_branch_object :: Unable to add new tree branch - tree branch undefined");
	//		return false;
	//	}

	//	switch (tree_branch->tree_item_type_id) {
	//		case HCP_VOXEL_OBJECT_TYPE_ID: {add_hcp_voxel_object(tree_branch);break;}
	//								 // Other  item types go below
	//	}
	//}

	bool save_leaf_object(vwfw_tree_class *branch, data_type_id tree_node_id) {
		for (vwfw_tree_node_leaf_struct_type* leaf : branch->leaves) {
			if (leaf->tree_node_id == tree_node_id) {
				leaf->scene_object->save_object();
				return true;
			}
		}
		return false;
	}

	bool import_leaf_object(vwfw_tree_class *tree_branch, data_type_id object_item_type_id) {
		switch (object_item_type_id) {
			case HCP_VOXEL_OBJECT_TYPE_ID: { 
				//if(!vwfw_hcp_voxel_object_class.import_object()){ return false;}
				//if(!add_scene_object(vwfw_hcp_voxel_object_class)) {return false;}
				//if(!add_hcp_voxel_object(vwfw_tree_class *tree_branch,vwfw_hcp_voxel_object_class){ delete scene_object(vwfw_hcp_voxel_object_class); return false;}
				//return true;
				break; 
			}
			// Other  item types go below
		}
		return false;
	}

protected:

	bool selected_tree_branch_label() {
		if (ImGui::IsItemClicked() && (ImGui::GetMousePos().x - ImGui::GetItemRectMin().x) > ImGui::GetTreeNodeToLabelSpacing())
			return true;
		else
			return false;
	}

	void open_item_application() {

	}

private:
	//bool add_hcp_voxel_object_action = false;
	bool add_new_object_action = false;
	bool add_new_object_branch_action = false;
	bool import_object_action = false;

	data_type_id add_new_object_type_id = INVALID_ID;
	data_type_id add_new_object_category_id = INVALID_ID;
	data_type_id add_new_object_sub_category_id = INVALID_ID;

	std::string object_name = "Object";
	vwfw_tree_class *object_action_branch = nullptr;

	int selected = -1;

	//tree_selection_struct_type    tree_selection = {};
	vwfw_tree_node_item_struct_type drop_selection;

	bool drag_drop_source_file = false;// Flag to indicate if tree item selecected to drag and drop is a file.
	bool drag_drop_source_dir = false;// Flag to indicate if tree item selecected to drag and drop is a file.

	ImGuiTreeNodeFlags branch_base_node_flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_SpanLabelWidth;
	ImGuiTreeNodeFlags leaf_base_node_flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_SpanLabelWidth | ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

	bool open_external_links_list_popup = false;
	bool open_internal_from_links_list_popup = false;
	bool open_internal_to_links_list_popup = false;
	bool open_broken_links_list_popup = false;
	bool open_rename_branch_leaf_popup = false;

	bool perform_selection_move_and_update = false;
	bool perform_rename_branch = false;
	bool perform_refresh_branch = false;
	//bool perform_create_branch = false;
	bool perform_delete_branch = false;
	bool perform_delete_branch_items = false;

	bool exit_create_root_tree = false;

	int selected_menu_branch_index = -1;
	int selected_menu_item_index = -1;

	std::filesystem::path selected_dir_pathname = "";

	std::string new_filename_s = "";
	std::string new_dirname_s = "";


	std::string new_dir_name_s = "directory";

	bool change_filename = true;
	bool change_dirname = true;

	vwfw_tree_node_item_struct_type* action_tree_node = nullptr;
};