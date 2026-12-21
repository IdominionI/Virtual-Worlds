#pragma once

// This include of glew must be performed before anything else so as 
// to prevent the error GL.h included before glew error.
// Why on earth have not the authors of glew not taken account of this
// in writting their glew code to avoid this most common of compilatioon
// errors in dealing with glew and glfw that both use gl.h ????????????????? !!!!!!!!!!!!
//#define GLEW_STATIC
//#include <GL/glew.h>

//#include <FrameWork/VW_framework/Types/vw_type_definitions.h>
//
#include <FrameWork/AFW/Tools/afw_id_key_manager.h>
//
//#include <Universal_FW/ImNodes/Kernal/node.h>
//
//#include "../3D/vw_camera.h" // ++++++++
//#include <FrameWork/OGLFW/Objects/oglfw_camera_base.h> // ++++++++

// Singleton class to store global variables and functions
// to be used through out the application

#include "../Editor/vwfw_log_panel.h"

//#include <imgui.h>// ++++++

class vwfw_globalc {
public:
	vwfw_globalc(const vwfw_globalc&) = delete;

	static vwfw_globalc& get() {
		static vwfw_globalc instance;
		return instance;
	}

	static log_panel_class* get_app_logger() { return get().app_logger; }
	static void set_app_logger(log_panel_class* n) { get().app_logger = n; }

	//static log_panel_class* get_code_logger() { return get().code_logger; }
	//static void set_code_logger(log_panel_class* n) { get().code_logger = n; }


private:
	vwfw_globalc() {};

	log_panel_class *app_logger = nullptr;
	//log_panel_class *code_logger = nullptr;

	//ImDrawList *current_ImGui_DrawList = nullptr;


};
