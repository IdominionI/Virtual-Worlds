#pragma once

#include <fstream>
#include <string>

#include <vector>

#include <FrameWork/AFW/Tools/afw_string_tools.h>
#include <FrameWork/AFW/Tools/afw_file_tools.h>
#include <FrameWork/AFW/Tools/afw_dialogs.h>

#define OVER_WRITE_FUNCTION_FILE    100
#define READ_FUNCTION_FILE          101

#define BLOCK_START "["
#define BLOCK_END   "]"



class vwfw_import_export_class {
public:
	vwfw_import_export_class() {}
	~vwfw_import_export_class() {}

	std::fstream stream;
	std::string  input_line;

	std::vector<std::string> lines = {};
	int line_number = -1;

	int error_code = 0;

	bool  open_file_stream(std::string filename, int write_mode) {
		if (write_mode == OVER_WRITE_FUNCTION_FILE) {
			stream.open(filename, std::ios::out | std::ios::trunc);// open for output (std::ios::out) and overwrite (std::ios::trunc)

			if (!stream) return false;// Must have QIODevice::Text or ENDL newline not written !!
		}
		else
			if (!stream.is_open()) return false;

		return true;
	}

	void close_file_stream() {
		stream.close();
	}

	bool import_file(std::string file_pathname) {
		if (file_pathname.size() == 0) {
			vwDialogs::display_error_message("Import File", "ERROR :\n No file name defined to import data from \n Import File \n" + file_pathname + "\naborted");
			return false;
		}

		std::fstream working_model_file(file_pathname, std::ios::in);

		if (!working_model_file) {
			std::string error_message = "ERROR :\n Could not read Import voxel generation file \n" + file_pathname;
			vwDialogs::display_error_message("Import voxel generation model", error_message);
			return false;
		}

		std::string working_model_string = FW::filetools::read_all(working_model_file);

		clear_lines();

		lines = FW::stringtools::split(working_model_string, '\n');
		line_number = 0;
		error_code = 0;

		return true;
	}

	void clear_lines() {
		lines.clear();
		lines.shrink_to_fit();
		line_number = -1;
	}

protected:

private:
};