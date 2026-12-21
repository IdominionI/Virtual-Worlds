#pragma once

#include <filesystem>
#include <sys/stat.h>

#include <FrameWork/AFW/Interface/IconsFontAwesome4.h>
#include <FrameWork/AFW/Tools/afw_string_tools.h>

#include <FrameWork/GUI/afw_tree_node.h>

#include "../Object/vwfw_object.h"

#define TREE_NODE_PADDING " "

//enum class object_category_type_enum { undefined, point_cloud,  };

// !!!!!!!!!!!! THESE WILL NEED TO BE MOVED TO WHERE APPROPRIATE !!!!!!!!!!!!!!!!

#define HCP_VOXEL_OBJECT_TYPE_ID      10
#define HEX_SURFACE_OBJECT_TYPE_ID    20
#define MESH_OBJECT_TYPE_ID			  30


//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

class vwfw_tree_class;// Forward declaration
//class vwfw_object_base_class;// Forward declaration
struct vwfw_tree_node_item_struct_type : public afw_tree_node_item_base_struct_type {
	vwfw_tree_class* node_item_tree_branch = nullptr;

	//afw_file_item_category_type_enum afw_file_item_category_type;

	data_type_id tree_item_type_id;
};

struct vwfw_tree_node_leaf_struct_type : public vwfw_tree_node_item_struct_type {
	vwfw_object_base_class *scene_object = nullptr;
};

//enum class tree_leaves_sort_enum {label, size, type, date};

id_key_manager_class<unsigned int> tree_node_id_key;// Must have data type unsigned int and defined outside of tree class otherwise node id not assigned correctly 


struct vwfw_tree_selection_struct_type {
	std::vector<vwfw_tree_node_item_struct_type*> tree_node_selection = {};

	void add_tree_node_selection(vwfw_tree_node_item_struct_type* tree_node) {
		if (is_currently_selected(tree_node)) return;
		//if (is_within_a_currently_selected_directory(tree_node)) {
		//	tree_node->selected = false;
		//	return;
		//}

		if (tree_node->tree_node_item_type == afw_tree_node_item_type_enum::tree_node) {
			remove_current_child_selections(tree_node);
		}

		tree_node->selected = true;
		tree_node_selection.push_back(tree_node);
	}

	void remove_tree_node_selection(vwfw_tree_node_item_struct_type* tree_node_to_remove) {
		for (int i = 0; i < tree_node_selection.size(); i++) {
			if (tree_node_to_remove->tree_node_id == tree_node_selection[i]->tree_node_id) {
				tree_node_to_remove->selected = false;
				tree_node_selection.erase(tree_node_selection.begin() + i);
				break;
			}
		}
	}

	void clear_selection() {
		for (vwfw_tree_node_item_struct_type* tree_node : tree_node_selection) {
			tree_node->selected = false;
		}
		tree_node_selection.clear();
	}

	bool is_currently_selected(vwfw_tree_node_item_struct_type* tree_node) {
		for (vwfw_tree_node_item_struct_type* selected_tree_node : tree_node_selection) {
//printf("is_currently_selected AAA : %s : %s \n", tree_node->item_path.string().c_str(), selected_tree_node->item_path.string().c_str());
			if (selected_tree_node->tree_node_id == tree_node->tree_node_id) {
//printf("is_currently_selected BBB : %i : %i \n", tree_node->tree_node_id, selected_tree_node->tree_node_id);
				return true;
				break;
			}
		}

		return false;
	}

	//bool is_within_a_currently_selected_directory(vwfw_tree_node_item_struct_type* tree_node) {
	//	bool within_a_currently_selected_directory = false;

	//	for (vwfw_tree_node_item_struct_type* selected_tree_node : tree_node_selection) {
	//		std::string tree_node_item_path_s = tree_node->item_path.string();
	//		std::string selected_tree_node_item_path_s = selected_tree_node->item_path.string();

	//		FW::stringtools::replaceInPlace(tree_node_item_path_s, "\\", "/");
	//		FW::stringtools::replaceInPlace(selected_tree_node_item_path_s, "\\", "/");

	//		//printf("tree_selection_struct_type : is_within_a_currently_selected_directory 00 : %s : %s \n", tree_node_item_path_s.c_str(), selected_tree_node_item_path_s.c_str());

	//		if (tree_node_item_path_s.find(selected_tree_node_item_path_s) != std::string::npos) {
	//			//printf("tree_selection_struct_type : is_within_a_currently_selected_directory 01 : %s in direcory %s \n", tree_node_item_path_s.c_str(), selected_tree_node_item_path_s.c_str());
	//			within_a_currently_selected_directory = true;
	//			break;
	//		}
	//	}

	//	//printf("tree_selection_struct_type : is_within_a_currently_selected_directory 02 not found in directory %s\n", tree_node->item_path.string().c_str());

	//	return within_a_currently_selected_directory;
	//}

	void remove_current_child_selections(vwfw_tree_node_item_struct_type* tree_node) {
		//if (tree_node->tree_node_item_type != afw_tree_node_item_type_enum::tree_node) {
		//	return;
		//}

		//std::vector<vwfw_tree_node_item_struct_type*> tree_nodes_to_remove = {};

		//bool within_a_currently_selected_directory = false;

		//for (size_t i = 0; i < tree_node_selection.size(); i++) {
		//	vwfw_tree_node_item_struct_type* selected_tree_node = tree_node_selection[i];
		//	std::string tree_node_item_path_s = tree_node->item_path.string();
		//	std::string selected_tree_node_item_path_s = selected_tree_node->item_path.string();

		//	FW::stringtools::replaceInPlace(tree_node_item_path_s, "\\", "/");
		//	FW::stringtools::replaceInPlace(selected_tree_node_item_path_s, "\\", "/");

		//	//printf("remove_current_child_selections :  00 : %s in %s :: %i :: %i\n", tree_node_item_path_s.c_str(), selected_tree_node_item_path_s.c_str(),i, tree_node_selection.size());

		//	if (selected_tree_node_item_path_s.find(tree_node_item_path_s) != std::string::npos) {
		//		//printf("remove_current_child_selections : 01 : %s in selection %s \n", tree_node_item_path_s.c_str(), selected_tree_node_item_path_s.c_str());
		//		selected_tree_node->selected = false;
		//		tree_nodes_to_remove.push_back(selected_tree_node);
		//	}
		//}

		//for (size_t i = 0; i < tree_nodes_to_remove.size(); i++) {
		//	remove_tree_node_selection(tree_nodes_to_remove[i]);
		//}

		//tree_nodes_to_remove.clear();
	}
};

class vwfw_tree_class :public  vwfw_tree_node_item_struct_type {
public:
	vwfw_tree_class() {}
	~vwfw_tree_class() {
		//std::cout << "vwfw_tree_class delete_vwfw_tree destructor call : \n";
		delete_vwfw_tree(false);
	}

	//std::string window_label = "Window Label";

	vwfw_tree_class* parent_branch = nullptr;

	std::vector<vwfw_tree_node_leaf_struct_type*> leaves = {};
	std::vector<vwfw_tree_class*>				  branches = {};

	bool create_root_tree(std::string root_label) {
		if (label.empty()) {
			//afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "create_root_tree :: Tree root label not defined");
			return false;
		}

		parent_branch = nullptr;	  // to make sure root has no parent

		label = TREE_NODE_PADDING + root_label;
		icon_id = ICON_FA_FOLDER;
		tree_node_item_type = afw_tree_node_item_type_enum::root_tree_node;
		tree_node_id = tree_node_id_key.get_available_id_key();
		node_item_tree_branch = this;

printf("create_root_tree tree_node_id %s : %i \n", label.c_str(), tree_node_id);
		return true;
	}

	vwfw_tree_class* create_tree_branch(vwfw_tree_class* parent_node, std::string label, int tree_branch_item_type) {
		vwfw_tree_class* tree_branch = new vwfw_tree_class;

		if (!tree_branch) {
			afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "create_tree_branch :: Unable to create new tree branch");
			return nullptr;
		}

		if (label.empty()) {
			afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "create_tree_branch :: Tree branch label not defined");
			return nullptr;
		}

		//if (tree_branch_item_type_exists(tree_branch_item_type)) {
		//	afw_globalc::get_current_logger()->log(LogLevel::CRITICAL, "create_tree_branch ::  Tree branch parent not defined");
		//	return nullptr;
		//}

		tree_branch->label = TREE_NODE_PADDING + label;
		tree_branch->icon_id = ICON_FA_FOLDER;
		tree_branch->tree_node_item_type = afw_tree_node_item_type_enum::tree_node;
		tree_branch->tree_node_id = tree_node_id_key.get_available_id_key();
		tree_branch->tree_item_type_id = tree_branch_item_type;

		tree_branch->node_item_tree_branch = tree_branch;
		tree_branch->parent_branch = parent_node;
//printf("create_tree_branch tree_node_id %s : %i \n", tree_branch->item_path.string().c_str(), tree_branch->tree_node_id);

		parent_node->branches.push_back(tree_branch);

		return tree_branch;
	}

	bool add_tree_leaf() {

	}

	//vwfw_tree_node_item_struct_type *child_tree_leaf = tree_branch->leaves[j];// Need reference to update child tree leaf to and from links 
	//vwfw_tree.update_edited_html_file_leaf_links(child_tree_leaf);//+++++

	std::string get_icon_id(int tree_item_type) {
		//std::string extension = FW::stringtools::toLowerCase(file_extension);

//std::cout<< "get_icon_id 000 : " << extension << "\n";

		return ICON_FA_FILE;

		/*
		#define ICON_FA_FILE_PDF_O "\xef\x87\x81"	// U+f1c1
		#define ICON_FA_FILE_WORD_O "\xef\x87\x82"	// U+f1c2
		#define ICON_FA_FILE_EXCEL_O "\xef\x87\x83"	// U+f1c3
		#define ICON_FA_FILE_POWERPOINT_O "\xef\x87\x84"	// U+f1c4
		#define ICON_FA_FILE_IMAGE_O "\xef\x87\x85"	// U+f1c5
		#define ICON_FA_FILE_ARCHIVE_O "\xef\x87\x86"	// U+f1c6
		#define ICON_FA_FILE_AUDIO_O "\xef\x87\x87"	// U+f1c7
		#define ICON_FA_FILE_VIDEO_O "\xef\x87\x88"	// U+f1c8
		#define ICON_FA_FILE_CODE_O "\xef\x87\x89"	// U+f1c9
		*/
	}


	// ------------------------------------------------------------------------------
	bool add_scene_object_leaf(vwfw_object_base_class *scene_object, vwfw_tree_class *tree_branch) {
		if (!scene_object) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "#### could not add_scene_object_leaf : scene_object not defined #####\n");
			return false;
		}

		if (leaf_exists_in_branch(scene_object, tree_branch)) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "#### could not add_scene_object_leaf : object already defined #####\n");
			return false;
		}

		//if (tree_branch->tree_node_item_type == afw_tree_node_item_type_enum::root_tree_node) {
			// find tree branch of category of scene object
			// if  category of scene object not found {
			//	create tree branch of  category of scene object
			//  assign tree branch to created branch of  category of scene object
			//}

		//}

afw_globalc::get_current_logger()->log(LogLevel::INFO, "#### vwfw_tree_class add_scene_object_leaf 0000\n");
		vwfw_tree_node_leaf_struct_type *scene_object_leaf = new vwfw_tree_node_leaf_struct_type;

		scene_object_leaf->scene_object = scene_object;
		scene_object_leaf->label = scene_object->name;
		scene_object_leaf->tree_node_item_type = afw_tree_node_item_type_enum::tree_leaf;
		scene_object_leaf->tree_node_id = tree_node_id_key.get_available_id_key();
		scene_object_leaf->node_item_tree_branch = tree_branch;

		tree_branch->leaves.push_back(scene_object_leaf);
afw_globalc::get_current_logger()->log(LogLevel::INFO, "#### vwfw_tree_class add_scene_object_leaf 1111\n");
		return true;
	}

	bool leaf_exists_in_branch(vwfw_object_base_class *scene_object, vwfw_tree_class *tree_branch) {
		for (vwfw_tree_node_leaf_struct_type *branch_leaf :tree_branch->leaves) {
			if (branch_leaf->scene_object->name == scene_object->name) {
				return true;
			}
		}
		return false;
	}

	id_type find_tree_leaf(id_type tree_node_id, vwfw_tree_class* vwfw_tree_class) {

		//printf("find_tree_leaf : tree_node_id to find vwfw_tree_class->leaves.size() %i : \n", vwfw_tree_class->leaves.size());

		for (int i = 0; i < vwfw_tree_class->leaves.size(); i++) {
			if (vwfw_tree_class->leaves[i]->tree_node_id == tree_node_id) {
				//printf("find_tree_leaf : tree_node_id to find %i :  tree_node_id %i \n", tree_node_id, vwfw_tree_class->leaves[i]->tree_node_id);
				return i;
			}
		}

		return -1;
	}


	id_type find_tree_branch(id_type tree_node_id, vwfw_tree_class* vwfw_tree_class) {
		for (int i = 0; i < vwfw_tree_class->branches.size(); i++) {
			if (vwfw_tree_class->branches[i]->tree_node_id == tree_node_id)
				return i;
		}

		return -1;
	}

	vwfw_tree_class* get_tree_root_node(vwfw_tree_class* vwfw_tree) {
		vwfw_tree_class* root = nullptr;

		if (vwfw_tree->tree_node_item_type != afw_tree_node_item_type_enum::root_tree_node) {
			root = get_tree_root_node(vwfw_tree->parent_branch);
		}
		else
			root = vwfw_tree;
		//printf("get_tree_root_node root %s \n", root->tree_node.item_path.string().c_str());

		return root;
	}



	// ----------------------------------------------------------------------------------------------------------------------------------

	// Yet to be tested
	void delete_vwfw_tree(bool delete_disc_directory) {
		//std::cout << "delete_vwfw_tree 00 :" << branches.size() << " : " << leaves.size() << "\n";
		for (int i = branches.size() - 1; i > 0; i--) {
			//for (int i = branches.size() - 1; i >= 0; i--) { // should it be this ?????? Above line seems to work to reatine top most tree node
			id_type free_id = branches[i]->tree_node_id;
			delete_vwfw_tree_branch(branches[i], delete_disc_directory);
			tree_node_id_key.assign_free_id_key(free_id);
		}
		//std::cout << "delete_vwfw_tree 11 : \n";
		for (int i = 0; i < leaves.size(); i++) {
			tree_node_id_key.assign_free_id_key(leaves[i]->tree_node_id);
		}
		//std::cout << "delete_vwfw_tree 22 : \n";
		leaves.clear();
		branches.clear();

		//printf("delete_vwfw_tree root %s \n", (tree_node.item_path.parent_path().string() + "/" + tree_node.item_path.filename().string()).c_str());
	}

	void delete_vwfw_tree_branch(vwfw_tree_class* tree_branch_to_delete, bool delete_disc_directory) {
		vwfw_tree_class* parent_branch = tree_branch_to_delete->parent_branch;
		//printf("delete_vwfw_tree_branch 000 parent_branch %s \n", parent_branch->item_path.string().c_str());

				//for (int i = 0; i < tree_branch_to_delete->branches.size(); i++) {
		for (int i = tree_branch_to_delete->branches.size() - 1; i >= 0; i--) {
			delete_child_branch(tree_branch_to_delete->branches[i], delete_disc_directory);
		}

		//for (int i = 0; i < tree_branch_to_delete->leaves.size(); i++) {
		for (int i = tree_branch_to_delete->leaves.size() - 1; i >= 0; i--) {
			//printf("delete_vwfw_tree_branch 111 leaves %s \n", tree_branch_to_delete->leaves[i]->item_path.string().c_str());
			delete_branch_leaf(tree_branch_to_delete, tree_branch_to_delete->leaves[i]->tree_node_id, delete_disc_directory);
		}

		tree_branch_to_delete->leaves.clear();
		tree_branch_to_delete->branches.clear();

		if (parent_branch != nullptr) {
			//printf("delete_vwfw_tree_branch 222AA branches %s \n", parent_branch->item_path.string().c_str());
						//for (int i = 0; i < parent_branch->branches.size(); i++) {
			for (int i = parent_branch->branches.size() - 1; i >= 0; i--) {
				//printf("delete_vwfw_tree_branch 222BB branches %s \n", parent_branch->branches[i]->item_path.string().c_str());
				if (parent_branch->branches[i]->tree_node_id == tree_branch_to_delete->tree_node_id) {
					parent_branch->branches.erase(parent_branch->branches.begin() + i);
					break;
				}
			}
		}

		//printf("delete_vwfw_tree_branch 333 leaves %s \n", tree_branch_to_delete->item_path.string().c_str());

		//printf("delete_vwfw_tree_branch 444 leaves %s \n", tree_branch_to_delete->item_path.string().c_str());
		delete(tree_branch_to_delete);
		//printf("delete_vwfw_tree_branch 555 leaves %s \n", tree_branch_to_delete->item_path.string().c_str());

	}

	void delete_vwfw_tree_branch_leaves(vwfw_tree_class *tree_branch) {
		if (!tree_branch) { return; }

		for (int i = tree_branch->leaves.size() - 1; i >= 0; i--) {
			//printf("delete_vwfw_tree_branch 111 leaves %s \n", tree_branch_to_delete->leaves[i]->item_path.string().c_str());
			delete_branch_leaf(tree_branch, tree_branch->leaves[i]->tree_node_id,false);
		}
	}

	void delete_child_branch(vwfw_tree_class* tree_branch_to_delete, bool delete_disc_directory) {
		//printf("delete_child_branch 000 child_branch %s \n", tree_branch_to_delete->item_path.parent_path().string().c_str());

		for (int i = tree_branch_to_delete->branches.size() - 1; i >= 0; i--) {
			//printf("delete_vwfw_tree_branch  %i : %s \n", i, (tree_branch_to_delete->branches[i]->item_path.string().c_str() + '/' + tree_branch_to_delete->branches[i]->item_path.filename().string()).c_str());

			id_type free_id = tree_branch_to_delete->branches[i]->tree_node_id;
			delete_child_branch(tree_branch_to_delete->branches[i], delete_disc_directory);
			tree_node_id_key.assign_free_id_key(free_id);
		}

		//for (int i = 0; i < tree_branch_to_delete->leaves.size(); i++) {
		for (int i = tree_branch_to_delete->leaves.size() - 1; i >= 0; i--) {
			delete_branch_leaf(tree_branch_to_delete, tree_branch_to_delete->leaves[i]->tree_node_id, delete_disc_directory);
		}

		tree_branch_to_delete->leaves.clear();
		tree_branch_to_delete->branches.clear();

		//printf("vwfw_tree_branch deleted %s deleted \n", (tree_branch_to_delete->item_path.string().c_str() + '/' + tree_branch_to_delete->item_path.filename().string()).c_str());
		tree_node_id_key.assign_free_id_key(tree_branch_to_delete->tree_node_id);

		//std::filesystem::remove_all(tree_branch_to_delete->item_path);// delete directory but suspect not needed here as delete is performed in delete_vwfw_tree_branch : Uncomment when want to implement

		delete tree_branch_to_delete;
	}

	// !!!!!!!!!!!!!!! TO DO :: ADD AUTOMATIC UPDATE OF LINKS OF HTML FILES LINKED FROM AND TO DELETED BRANCH LEAF FLIE !!!!!!!!

	void delete_branch_leaf(vwfw_tree_class* branch, unsigned int leaf_id, bool delete_item_from_disc) {
		//std::cout << "delete_branch_leaf 00 : "<< branch->item_path.string() << " : " << leaf_id << " : \n";

		for (int i = 0; i < branch->leaves.size(); i++) {
			vwfw_tree_node_leaf_struct_type* branch_tree_leaf = branch->leaves[i];

			//std::cout << "delete_branch_leaf 11 : "<< branch_tree_leaf->item_path.string() << " : " << branch_tree_leaf->tree_node_id << " : \n";

			if (branch_tree_leaf->tree_node_id == leaf_id) {

				tree_node_id_key.assign_free_id_key(branch->leaves[i]->tree_node_id);
				delete(branch->leaves[i]);
				branch->leaves.erase(branch->leaves.begin() + i);

				//vwfw_tree_node_item_struct_type *child_tree_leaf = tree_branch->leaves[j];// Need reference to update child tree leaf to and from links 
				//vwfw_tree.update_edited_html_file_leaf_links(child_tree_leaf);//+++++
				break;

				//std::cout << "delete_branch_leaf 33END: \n";
			}
		}
	}

	bool create_copy_of_leaf(vwfw_tree_class* branch, unsigned int leaf_id) {

		for (int i = 0; i < branch->leaves.size(); i++) {
			vwfw_tree_node_item_struct_type* branch_tree_leaf = branch->leaves[i];

			if (branch_tree_leaf->tree_node_id == leaf_id) {

				// Have file delete function here
				vwfw_tree_node_leaf_struct_type* tree_leaf_to_copy = static_cast<vwfw_tree_node_leaf_struct_type*>(branch_tree_leaf);

				vwfw_tree_node_leaf_struct_type* tree_leaf_copy = new vwfw_tree_node_leaf_struct_type;


				tree_leaf_copy->label = TREE_NODE_PADDING + tree_leaf_copy->label;
				tree_leaf_copy->tree_node_id = tree_node_id_key.get_available_id_key();
				tree_leaf_copy->icon_id = tree_leaf_to_copy->icon_id;
				tree_leaf_copy->tree_item_type_id = tree_leaf_to_copy->tree_item_type_id;
				tree_leaf_copy->tree_node_item_type = tree_leaf_to_copy->tree_node_item_type;
				tree_leaf_copy->node_item_tree_branch = tree_leaf_to_copy->node_item_tree_branch;


				//std::cout << "create_copy_of_leaf 66: \n";


				branch->leaves.push_back(tree_leaf_copy);

				break;
			}
		}

		return true;
	}


	// --------------------------------------------------------------------------------------------------------------------------------


	afw_file_item_category_type_enum get_item_category_type(std::string extension) {

	}

protected:

private:


};
