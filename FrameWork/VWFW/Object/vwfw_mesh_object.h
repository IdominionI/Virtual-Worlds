#pragma once

#include "vwfw_object.h"
#include <FrameWork/OGLFW/Geometry/oglfw_entity_object_geometry.h>
#include <FrameWork/OGLFW/Memory/oglfw_EBO_base.h>
#include <FrameWork/OGLFW/Memory/oglfw_texture.hpp>

#include <FrameWork/AFW/Geometry/afw_vertex.h>
#include <FrameWork/AFW/Geometry/afw_vertex_indices.h>

#define MESH_ENTITY_OBJECT_DATA_TYPE_ID 30
//#define MESH_ENTITY_OBJECT_DATA_TYPE_ID 30

class vwfw_mesh_object_base_class : public vwfw_object_base_class {
public:
	vwfw_mesh_object_base_class() {}
	~vwfw_mesh_object_base_class() {}

	oglfw_entity_object_geometry_base_class *geometry = nullptr;
	oglfw_shader_class *shader = nullptr;
	//GLuint              shader_program = -1;

	bool initialise_object() override {
		OBJECT_ENTITY_ID_DATA_TYPE object_data_type         = MESH_ENTITY_OBJECT_DATA_TYPE_ID;
		OBJECT_ENTITY_ID_DATA_TYPE object_category_type     = CATEGORY_TYPE_ID_SCENE_MESH_OBJECT;
		OBJECT_ENTITY_ID_DATA_TYPE object_sub_category_type = INVALID_ID;

		// Components needed here
		// translation component
		// shader component

		return true;
	}

	bool display_object_ui() override {
		ImGui::Text("Test Mesh translate");

		for (vwfw_component_base_class* component : components) {


		}

		return true;
	};

protected:

private:

};