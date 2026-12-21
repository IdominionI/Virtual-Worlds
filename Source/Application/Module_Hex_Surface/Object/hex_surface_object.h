#pragma once

#include <FrameWork/VWFW/Geometry/vwfw_point_cloud.h>

#include <FrameWork/VWFW/Object/vwfw_object.h>
//#include <FrameWork/VWFW/Editor/vwfw_shader_code_editor.h>

//#include "imgui.h"

#include "hex_surface_data_storage.h" // Have this incuded here so folowing includes have hex_surface_object_data_class defined

#include "../Components/hex_surface_generation_component.h"
#include "../Components/hex_surface_shader_component.h"
#include "../Components/hex_surface_automata_component.h"

#define hex_surface_OBJECT_DATA_TYPE_ID 1000

class hex_surface_object_class : public vwfw_object_base_class {
public:
	hex_surface_object_class() {}
	~hex_surface_object_class() {}

	point_cloud3D_class *point_cloud = nullptr;

	hex_surface_object_data_class           *hex_surface_object_data = nullptr;
	oglfw_entity_object_geometry_base_class *geometry = nullptr;

	//int min_voxel_value = INVALID_VOXEL_VALUE, max_voxel_value = INVALID_VOXEL_VALUE;

	bool initialise_object() override {
		object_data_type = hex_surface_OBJECT_DATA_TYPE_ID;

		name        = "Hex Surface Object";
		description = "Hex Surface Object";

		hex_surface_object_data = new hex_surface_object_data_class;

		if (!hex_surface_object_data) {
			vwDialogs::display_error_message("HCP Object", " HCP voxel object is not defined.\n EXITED APPLICATION WITHOUT SAVING CHANGES!!!!");
			//afw_globalc::get_current_logger()->log(LogLevel::INFO, "EXITED APPLICATION WITHOUT SAVING CHANGES!!!!\n");
			return false;
		}

		point_cloud = new point_cloud3D_class;
		geometry = point_cloud;

		if (!geometry) {
			delete hex_surface_object_data;
			delete point_cloud;
			return false;
		}

		geometry->shader = new oglfw_shader_class;
		if (!geometry->shader) {
			delete hex_surface_object_data;
			delete point_cloud;
			delete geometry;
			return false;
		}
		geometry->initialise_geometry_data();

		hex_surface_generator_component = new hex_surface_generator_component_class;
		if (!hex_surface_generator_component) {
			//afw_globalc::get_current_logger()->log(LogLevel::INFO, "EXITED APPLICATION WITHOUT SAVING CHANGES!!!!\n");

			delete hex_surface_object_data;
			delete point_cloud;
			delete geometry;

			return false;
		}

		hex_surface_shader_component = new hex_surface_shader_component_class;
		if (!hex_surface_shader_component) {
			delete hex_surface_object_data;
			delete point_cloud;
			delete geometry;
			delete hex_surface_generator_component;
			//afw_globalc::get_current_logger()->log(LogLevel::INFO, "EXITED APPLICATION WITHOUT SAVING CHANGES!!!!\n");
			return false;
		}

		hex_surface_automata_component = new hex_surface_automata_component_class;
		if (!hex_surface_automata_component) {
			delete hex_surface_object_data;
			delete point_cloud;
			delete geometry;
			delete hex_surface_generator_component;
			delete hex_surface_shader_component;
			//afw_globalc::get_current_logger()->log(LogLevel::INFO, "EXITED APPLICATION WITHOUT SAVING CHANGES!!!!\n");
			return false;
		}

		hex_surface_generator_component->initialise_hex_surface_generator_component(hex_surface_object_data);
		hex_surface_shader_component->initialise_hex_surface_shader_component(hex_surface_object_data);
		hex_surface_automata_component->initialise_hex_surface_autmata_component(hex_surface_object_data);
//
////printf("hex_surface_object_class : initialise_object  %s :  %s \n", hex_surface_generator_component->name.c_str(), hex_surface_shader_component->name.c_str());
//
		add_component(hex_surface_generator_component);
		add_component(hex_surface_shader_component);
		add_component(hex_surface_automata_component);
//
////printf("hex_surface_object_class : initialise_object  %i :  %i \n", hex_surface_generator_component->id, hex_surface_shader_component->id);
//
		hex_surface_shader_component->update_hex_shaders();

		initialised = true;
		return true;
	}

	void delete_object() {
		for (int i = components.size() - 1; i >= 0; i--) {
			delete components[i];
			components.erase(components.begin() + 1);
		}
		delete hex_surface_object_data;
		delete point_cloud;
		delete geometry;
		geometry = nullptr;
		point_cloud = nullptr;
	}

	bool render_object() override {
		geometry->render_geometry();
		return true;
	}

	//************
	bool prepare_object_shader() {
		if (!hex_surface_shader_component) {
			printf("hex_surface_object_class : prepare_object_shader : shader undefined\n");
			return false;
		}

		geometry->shader = hex_surface_shader_component->get_shader();

		if (!geometry->shader) {
			//printf("hex_surface_object_class : prepare_object_shader : shader undefined\n");
			return false;
		}

		object_shader_program_id = geometry->shader->get_program();
		if (object_shader_program_id < 0) {
			//printf("hex_surface_object_class : prepare_object_shader : could not get shader program\n");
			return false;
		}

		////Testing only Delete or comment out when finished
		geometry->shader->set_f1(object_shader_program_id, hex_surface_object_data->min_hex_value, "min_surface_display_value");
		geometry->shader->set_f1(object_shader_program_id, hex_surface_object_data->max_hex_value, "max_surface_display_value");
		geometry->shader->set_vec2(object_shader_program_id, hex_surface_object_data->grid_origin, "origin");

		geometry->shader->use();
		return true;
	}

	bool prepare_to_render_object() override {
		//printf("vwfw_plane_object_class : prepare_to_render_object 000\n");
		if (!prepare_object_shader()) { return false; }

		for (vwfw_component_base_class* component : components) {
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

		//hex_surface_generator_component->object_name = name;

		return true;
	};

	void set_voxel_value_range(int _min_voxel_value, int  _max_voxel_value) {
		hex_surface_object_data->min_hex_value = _min_voxel_value;
		hex_surface_object_data->max_hex_value = _max_voxel_value;
	}

	bool add_hex_surface_vbo_vertex(int index) {
		float x, y, z;

		glm::vec3 vertex;

		glm::vec3                     hex_surface_cartesian_coord;
		hex_surface_data_type         surface_data;
		hex_surface_object_data_class *hex_data = hex_surface_object_data;

		surface_data = hex_data->hex_surface_matrix_data[index];

		glm::ivec3 iv = hex_surface_object_data->get_matrix_coordinate(index);

		hex_surface_cartesian_coord = hex_surface_object_data->get_hex_surface_cartesian_coordinate(iv);
		x = hex_surface_object_data->grid_origin.x + hex_surface_cartesian_coord.x;
		y = hex_surface_object_data->grid_origin.y + hex_surface_cartesian_coord.y;
		z = surface_data;

		vertex = { x,y,z };

		point_cloud->VBC::add_vertex(vertex);

		return true;
	}

	bool define_geometry_data() {
			hex_surface_index_data_type i, j;
			int n = 0, hex_index = 0;

			hex_surface_object_data_class *hex_data = hex_surface_object_data;

//QMessageBox::information(NULL, "","hex_surface_object_class :: define_vbo_vertices00 :"+QString::number(point_cloud.vertices.size()), QMessageBox::Ok);
//if (log_panel != NULL) {
//	//log_display.dialog = true;
//	log_panel->log_message(log_display, log_message_type_enum_type::debug, "hex_surface_object_class :: define_vbo_vertices00 :"+QString::number(point_cloud.vertices.size()));
//}

			//point_cloud.vertices.delete_geometry(true);// +++
			point_cloud->delete_geometry();// +++
			point_cloud->delete_values();

//if (log_panel != NULL) {
//	log_panel->log_message(log_display, log_message_type_enum_type::debug, "define_vbo_vertices 00 : " + QString::number(min_hex_surface_value) + " : " + QString::number(max_hex_surface_value));
//}

//QMessageBox::information(NULL, "vertices","define_cubic_hex_surface_cloudA "+QString::number(hex_data.hex_surface_matrix_data.size()), QMessageBox::Ok);
//QMessageBox::information(NULL, "vertices","define_cubic_hex_surface_cloudB "+QString::number(hex_data.hex_surface_object_data[0].size()), QMessageBox::Ok);
//QMessageBox::information(NULL, "vertices","define_cubic_hex_surface_cloudC "+QString::number(hex_data.hex_surface_object_data[0][0].size()), QMessageBox::Ok);

			hex_surface_index_data_type  dim_x, dim_y;

			dim_y = hex_data->grid_dimension.y;
//QMessageBox::information(NULL, "vertices","Number_vertices : "+ QString::number(cloud->vertices.size()), QMessageBox::Ok);
			for (j = 0; j < dim_y && n < MAX_HEX_SURFACE_VERTICES; j++) { // y axix integer block  of 32 integer bit nodes
				dim_x = (j + 1) % 2 * hex_data->grid_dimension.x + (j % 2) * (hex_data->grid_dimension.x - 1);
				for (i = 0; i < dim_x && n < MAX_HEX_SURFACE_VERTICES; i++) {// x axis integer
//if(hex_surface_index > hex_data.hex_surface_matrix_data.size()){
//	QMessageBox::information(NULL, "hexBS01","hexBS01 :"+ QString::number(i)+" : "+QString::number(j)+" : "+QString::number(k)+" : "+QString::number(hex_surface_index), QMessageBox::Ok);
//return false;	
//}
					add_hex_surface_vbo_vertex(hex_index);

					hex_index++;

				}
			}

//QMessageBox::information(NULL, "","hex_surface_object_class:: define_vbo_vertices05 :"+QString::number(point_cloud.vertices.size()), QMessageBox::Ok);
//if (log_panel != NULL) {
//	//log_display.dialog = true;
//	log_panel->log_message(log_display, log_message_type_enum_type::debug, "hex_surface_object_class :: define_vbo_vertices05 :" + QString::number(point_cloud.vertices.size()));
//}
		//if (point_cloud.n_vertices() < 1)
		//	return false; // need better handling here
		//else

			point_cloud->update_buffers();

			//update_bounding_area();

			return true;
	}


	// ---------------------------------------------
	bool add_object_to_animation_timline(vwfw_animation_timeline_base_class& vwfw_animation_timeline) override {
		if (!vwfw_animation_timeline.add_animation_object_link(this)) {
			afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add hex surface object " + name + " to animation timeline\n");
			return false;
		}

		// Add components
		for (vwfw_component_base_class* component : components) {
			if (!vwfw_animation_timeline.add_animation_object_component_link(this, component)) {
				afw_globalc::get_current_logger()->log(LogLevel::_ERROR, "Could not add hex surface object component " + component->name + " to animation timeline for hex surface object " + name + "\n");
			}
		}

		return true;
	}

protected:

private:
	bool initialised = false;

	hex_surface_generator_component_class *hex_surface_generator_component = nullptr;
	hex_surface_shader_component_class    *hex_surface_shader_component = nullptr;
	hex_surface_automata_component_class  *hex_surface_automata_component = nullptr;
};
