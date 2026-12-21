#pragma once

#include <FrameWork/VWFW/Geometry/vwfw_point_cloud.h>

#include <FrameWork/VWFW/Object/vwfw_object.h>
//#include <FrameWork/VWFW/Editor/vwfw_shader_code_editor.h>

//#include "imgui.h"

#include "hcp_voxel_data_storage.h" // Have this incuded here so folowing includes have hcp_voxel_object_data_class defined

#include "../Components/hcp_voxel_generation_component.h"
#include "../Components/hcp_voxel_shader_component.h"
#include "../Components/hcp_voxel_automata_component.h"

#define HCP_VOXEL_OBJECT_DATA_TYPE_ID 1000

class hcp_voxel_object_class: public vwfw_object_base_class{
public:
	hcp_voxel_object_class() {}
	~hcp_voxel_object_class() {}

	point_cloud3D_class    *point_cloud = nullptr;

	hcp_voxel_object_data_class             *hcp_voxel_object_data = nullptr;
	oglfw_entity_object_geometry_base_class *geometry = nullptr;

	//int min_voxel_value = INVALID_VOXEL_VALUE, max_voxel_value = INVALID_VOXEL_VALUE;

	bool initialise_object() override {
		object_data_type = HCP_VOXEL_OBJECT_DATA_TYPE_ID;

		name = "HCP Object";
		description = "HCP Object";

		hcp_voxel_object_data = new hcp_voxel_object_data_class;

		if (!hcp_voxel_object_data) {
			vwDialogs::display_error_message("HCP Object", " HCP voxel object is not defined.\n EXITED APPLICATION WITHOUT SAVING CHANGES!!!!");
//afw_globalc::get_current_logger()->log(LogLevel::INFO, "EXITED APPLICATION WITHOUT SAVING CHANGES!!!!\n");
			return false;
		}

		point_cloud = new point_cloud3D_class;
		geometry = point_cloud;

		if (!geometry) { 
			delete hcp_voxel_object_data;
			delete point_cloud;
			return false; 
		}

		geometry->shader = new oglfw_shader_class;
		if (!geometry->shader) {
			delete hcp_voxel_object_data;
			delete point_cloud;
			delete geometry;
			return false;
		}
		geometry->initialise_geometry_data();

		hcp_voxel_generator_component = new hcp_voxel_generator_component_class;
		if (!hcp_voxel_generator_component) {
//afw_globalc::get_current_logger()->log(LogLevel::INFO, "EXITED APPLICATION WITHOUT SAVING CHANGES!!!!\n");

			delete hcp_voxel_object_data;
			delete point_cloud;
			delete geometry;

			return false;
		}

		hcp_voxel_shader_component = new hcp_voxel_shader_component_class;
		if (!hcp_voxel_shader_component) {
			delete hcp_voxel_object_data;
			delete point_cloud;
			delete geometry;
			delete hcp_voxel_generator_component;
//afw_globalc::get_current_logger()->log(LogLevel::INFO, "EXITED APPLICATION WITHOUT SAVING CHANGES!!!!\n");
			return false;
		}

		hcp_voxel_Automata_component = new hcp_voxel_automata_component_class;
		if (!hcp_voxel_Automata_component) {
			delete hcp_voxel_object_data;
			delete point_cloud;
			delete geometry;
			delete hcp_voxel_generator_component;
			delete hcp_voxel_shader_component;
//afw_globalc::get_current_logger()->log(LogLevel::INFO, "EXITED APPLICATION WITHOUT SAVING CHANGES!!!!\n");
			return false;
		}


		hcp_voxel_generator_component->initialise_hcp_voxel_generator_component(hcp_voxel_object_data);
		hcp_voxel_shader_component->initialise_hcp_voxel_shader_component(hcp_voxel_object_data);
		hcp_voxel_Automata_component->initialise_hcp_voxel_autmata_component(hcp_voxel_object_data);

//printf("hcp_voxel_object_class : initialise_object  %s :  %s \n", hcp_voxel_generator_component->name.c_str(), hcp_voxel_shader_component->name.c_str());

		add_component(hcp_voxel_generator_component);
		add_component(hcp_voxel_shader_component);
		add_component(hcp_voxel_Automata_component);

//printf("hcp_voxel_object_class : initialise_object  %i :  %i \n", hcp_voxel_generator_component->id, hcp_voxel_shader_component->id);

		hcp_voxel_shader_component->update_voxel_shaders();

		initialised = true;
		return true;
	}

	void delete_object() {
		for (int i = components.size() - 1; i >= 0; i--) {
			delete components[i];
			components.erase(components.begin() + 1);
		}
		delete hcp_voxel_object_data;
		delete point_cloud;
		delete geometry;
		geometry = nullptr;
		point_cloud = nullptr;
	}

	bool render_object() override {
		geometry->render_geometry();
		return true;
	}

	bool prepare_object_shader() {
		if (!hcp_voxel_shader_component) {
			printf("hcp_voxel_object_class : prepare_object_shader : shader undefined\n");
			return false;
		}

		geometry->shader = hcp_voxel_shader_component->get_shader();

		if (!geometry->shader) {
//printf("hcp_voxel_object_class : prepare_object_shader : shader undefined\n");
			return false;
		}

		object_shader_program_id = geometry->shader->get_program();
		if (object_shader_program_id < 0) {
//printf("hcp_voxel_object_class : prepare_object_shader : could not get shader program\n");
			return false;
		}

		//Testing only Delete or comment out when finished
		geometry->shader->set_f1(object_shader_program_id, hcp_voxel_object_data->min_voxel_value, "voxel_min_surface_display_value");
		geometry->shader->set_f1(object_shader_program_id, hcp_voxel_object_data->max_voxel_value, "voxel_max_surface_display_value");
		geometry->shader->set_vec3(object_shader_program_id, hcp_voxel_object_data->matrix_origin, "voxel_origin");

		geometry->shader->use();
		return true;
	}

	bool prepare_to_render_object() override {
		//printf("vwfw_plane_object_class : prepare_to_render_object 000\n");
		if (!prepare_object_shader()) { return false; }

		for (vwfw_component_base_class *component : components) {
			if (component->get_update_geometry_data_flag_status()) {
				define_geometry_data();
				component->set_update_geometry_data_flag_status(false);
			}
		}


		return true;
	}

	bool copy_object(vwfw_object_base_class* object_to_copy) override {
		if (!object_to_copy) {
			//afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add duplicate object : Object to duplicate undefined\n");
			return false;
		}

//		if (object_to_copy->object_data_type != VWFW_TEST_OBJECT_DATA_TYPE_ID) {
//			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add duplicate object : Object to duplicate is of incompatible data type\n");
//			return false;
//		}
//
//		if (!initialised) { initialise_object(); }
//
//		vwfw_test_object* dpo = static_cast<vwfw_test_object*>(object_to_copy);
//
//		for (size_t i = 0; i < components.size(); i++) {
//			components[i]->copy_component_data(dpo->get_component(components[i]->name));
//		}
//
//		printf("vwfw_test_object :: copy_object 000 %s \n", dpo->name.c_str());
//		//std::string new_name = dpo->name;
//		//new_name.append("_");
//		//new_name.append("_");
////printf("vwfw_test_object :: copy_object 111 %s \n", new_name.c_str());
//		//name.resize(new_name.size());
//		//name = new_name;
//
//		name = dpo->name;
//		name.append("_");
//		printf("vwfw_test_object :: copy_object 222 %i :  %s \n", name.size(), name.c_str());
//
//		return true;
	}

	bool display_object_ui() override {

		//for (vwfw_component_base_class* component : components) {
		//	//if (ImGui::CollapsingHeader(component->name.c_str())) {
		//		//component->display_component_ui();
		//	//}
		//}

		hcp_voxel_generator_component->object_name = name;

		return true;
	};

	void set_voxel_value_range(int _min_voxel_value, int  _max_voxel_value) {
		hcp_voxel_object_data->min_voxel_value = _min_voxel_value;
		hcp_voxel_object_data->max_voxel_value = _max_voxel_value;
	}

	bool define_geometry_data() {
		index_data_type i, j, k;
		int n = 0, voxel_index = 0;
		float x, y, z;

		hcp_voxel_object_data_class *voxel_data = hcp_voxel_object_data;
		voxel_data_type         volume_data;

		glm::vec3  vertex;

		if (hcp_voxel_object_data->min_voxel_value == hcp_voxel_object_data->max_voxel_value) return false;

		//point_cloud.vertices.delete_geometry(); // +++
		point_cloud->delete_geometry();
		point_cloud->delete_values();

//printf("voxel_hcp_object_class : define_vbo_vertices 000 : %i\n", voxel_data->voxel_matrix_data.size());
//printf("voxel_hcp_object_class : define_vbo_vertices 111 : %f %f %f\n", voxel_object_data.matrix_origin.x, voxel_object_data.matrix_origin.y, voxel_object_data.matrix_origin.z);

		//QMessageBox::information(NULL, "vertices","define_cubic_voxel_cloudA "+QString::number(voxel_data->voxel_matrix_data.size()), QMessageBox::Ok);
		//QMessageBox::information(NULL, "vertices","define_cubic_voxel_cloudB "+QString::number(voxel_data->voxel_object_data[0].size()), QMessageBox::Ok);
		//QMessageBox::information(NULL, "vertices","define_cubic_voxel_cloudC "+QString::number(voxel_data->voxel_object_data[0][0].size()), QMessageBox::Ok);

		bool even_z_level;
		index_data_type  dim_x, dim_y;

		voxel_element_data_type lower_range = voxel_element_data_type(hcp_voxel_object_data->min_voxel_value), upper_range = voxel_element_data_type(hcp_voxel_object_data->max_voxel_value);

		if (lower_range == INVALID_VOXEL_VALUE || lower_range < MIN_VOXEL_VALUE) lower_range = MIN_VOXEL_VALUE;
		if (upper_range == INVALID_VOXEL_VALUE || upper_range > MAX_VOXEL_VALUE) upper_range = MAX_VOXEL_VALUE;

		// Iterate through each voxel matrix by  layer (k) row (j)  and column (i)

		for (k = 0; k < voxel_data->matrix_dimension.z && n < MAX_VOXEL_VERTICES; k++) {
			if (k % 2 == 0)
				even_z_level = true;
			else
				even_z_level = false;

			dim_y = ((k + 1) % 2) * voxel_data->matrix_dimension.y + (k % 2) * (voxel_data->matrix_dimension.y - 1);
//QMessageBox::information(NULL, "vertices","Number_vertices : "+ QString::number(cloud->vertices.size()), QMessageBox::Ok);
			for (j = 0; j < dim_y && n < MAX_VOXEL_VERTICES; j++) { // y axix integer block  of 32 integer bit nodes
				if (even_z_level) {
					dim_x = (j + 1) % 2 * voxel_data->matrix_dimension.x + (j % 2) * (voxel_data->matrix_dimension.x - 1);
				}
				else {
					dim_x = (j + 1) % 2 * (voxel_data->matrix_dimension.x - 1) + (j % 2) * voxel_data->matrix_dimension.x;
				}

				for (i = 0; i < dim_x && n < MAX_VOXEL_VERTICES; i++) {// x axis integer
					volume_data = voxel_data->voxel_matrix_data[voxel_index];
//printf("voxel_hcp_object_class : define_vbo_vertices 222 : %i : %i : %i : %i\n", i, j,k, volume_data_value);

					if (volume_data > INVALID_VOXEL_VALUE && volume_data <= MAX_VOXEL_VALUE) {
						// HCP voxel creation

						glm::vec3 voxel_cartesian_coord = hcp_voxel_object_data->get_voxel_cartesian_coordinate({ i,j,k });

						x = hcp_voxel_object_data->matrix_origin.x + voxel_cartesian_coord.x;
						y = hcp_voxel_object_data->matrix_origin.y + voxel_cartesian_coord.y;
						z = hcp_voxel_object_data->matrix_origin.z + voxel_cartesian_coord.z;

//QMessageBox::information(NULL, "Generate Voxel function", "define_vbo_vertices 00:" + QString::number(x)+" : "+ QString::number(y) + " : " + QString::number(z), QMessageBox::Ok);

						if (n < MAX_VOXEL_VERTICES && volume_data >= lower_range && volume_data <= upper_range) {
							vertex = { x,y,z };// volume data passed as a float value stored in a vec4 .w variable // ******
//printf("define_vbo_vertices : define_vbo_vertices 444 %f : %f : % f :: %i\n", x,y,z, volume_data_value);
							point_cloud->add_vertex(vertex, volume_data);
							n++;
						}
					}

//if(vbo_vertices.size()<1)
//QMessageBox::information(NULL, "voxelBS03", "vbo_vertices.size()<1"+ QString::number(n)+" : "+ QString::number(offset)+" : "+QString::number(x)+"::"+QString::number(y)+"::"+QString::number(z), QMessageBox::Ok);
//QMessageBox::information(NULL, "voxelBS03", "voxelBS03C :"+ QString::number(n)+" : "+ QString::number(offset)+" : "+QString::number(vbo_vertices[0].x())+"::"+QString::number(vbo_vertices[0].y())+"::"+QString::number(vbo_vertices[0].z()), QMessageBox::Ok);
//QMessageBox::information(NULL, "voxelBS04","voxelBS04 :"+ QString::number(offset)+" : "+QString::number(cloud->vertices[n].world_location.y())+" : "+QString::number(cloud->vertices[n].world_location.z()), QMessageBox::Ok);

					voxel_index++;

				}
			}
		}

//printf("hcp_voxel_object_class : define_geometry_data 555 : %i\n", point_cloud->get_number_of_vertices());

		point_cloud->update_buffers();

		///update_boundary_limits();

		return true;
	}


	// ---------------------------------------------
	bool add_object_to_animation_timline(vwfw_animation_timeline_base_class &vwfw_animation_timeline) override {
		if (!vwfw_animation_timeline.add_animation_object_link(this)) {
			afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add HCP voxel object " + name + " to animation timeline\n");
			return false;
		}

		// Add components
		for (vwfw_component_base_class *component : components) {
			if (!vwfw_animation_timeline.add_animation_object_component_link(this, component)) {
				afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add HCP voxel object component " + component->name + " to animation timeline for HCP voxel object " + name + "\n");
			}
		}

		return true;
	}

protected:

private:
	bool initialised = false;

	hcp_voxel_generator_component_class *hcp_voxel_generator_component = nullptr;
	hcp_voxel_shader_component_class    *hcp_voxel_shader_component    = nullptr;
	hcp_voxel_automata_component_class  *hcp_voxel_Automata_component  = nullptr;
};
