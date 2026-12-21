#pragma once

#include "vwfw_object.h"

#define VWFW_TEST_OBJECT_DATA_TYPE_ID 1000

class vwfw_test_object : public vwfw_object_base_class {
public:
	vwfw_test_object() {}
	~vwfw_test_object() {}

	bool initialise_object() override {
		object_data_type = VWFW_TEST_OBJECT_DATA_TYPE_ID;

		vwfw_testi_component_class *v = new vwfw_testi_component_class;

		//v->assign_value<int>(24, DATA_TYPE_ID_INT);
		//int i2 = v->get_value<int>();
		//v->name = "int var";
		//printf("Main : test01  %i : value %i \n", i2, v->get_value<int>());

		v->assign_value(24, DATA_TYPE_ID_INT);
		int i2 = v->get_value();
		v->name = "int var";

		printf("Main : test01  %i : value %i \n", i2, v->get_value());

		vwfw_testf_component_class *f = new vwfw_testf_component_class;

		//f->assign_value<float>(0.54f, DATA_TYPE_ID_FLOAT);
		//float f2 = f->get_value<float>();
		//f->name = "float var";

		//printf("Main : test02  %f : value %f \n", f2, f->get_value<float>());

		f->assign_value(0.54f, DATA_TYPE_ID_FLOAT);
		float f2 = f->get_value();
		f->name = "float var";

		printf("Main : test02  %f : value %f \n", f2, f->get_value());

		vwfw_translate_component_class *tc = new vwfw_translate_component_class;

		tc->name = "Test trans comp";

		add_component(v);
		add_component(f);
		add_component(tc);
		name = "test object00";

		//to->name = hcp_voxel_object_name;
		initialised = true;
		return true;
	}

	bool copy_object(vwfw_object_base_class *object_to_copy) override {
		if (!object_to_copy) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add duplicate object : Object to duplicate undefined\n");
			return false;
		}

		if (object_to_copy->object_data_type != VWFW_TEST_OBJECT_DATA_TYPE_ID) {
			afw_globalc::get_current_logger()->log(LogLevel::INFO, "Could not add duplicate object : Object to duplicate is of incompatible data type\n");
			return false;
		}

		if (!initialised) { initialise_object(); }

		vwfw_test_object *dpo = static_cast<vwfw_test_object*>(object_to_copy);
		
		for (size_t i = 0; i < components.size();i++) {
			components[i]->copy_component_data(dpo->get_component(components[i]->name));
		}

printf("vwfw_test_object :: copy_object 000 %s \n", dpo->name.c_str());
		//std::string new_name = dpo->name;
		//new_name.append("_");
		//new_name.append("_");
//printf("vwfw_test_object :: copy_object 111 %s \n", new_name.c_str());
		//name.resize(new_name.size());
		//name = new_name;

		name = dpo->name;
		name.append("_");
printf("vwfw_test_object :: copy_object 222 %i :  %s \n",name.size(), name.c_str());

		return true;
	}

	bool display_object_ui() override { 
		
		for (vwfw_component_base_class* component : components) {
			
			
		}


		return true; 
	};



protected:

private:
	bool initialised = false;

};