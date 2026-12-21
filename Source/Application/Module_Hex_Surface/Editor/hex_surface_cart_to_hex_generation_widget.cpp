#include "hex_surface_cart_to_hex_generation_widget.h"

#include <filesystem>
//#include <glm/glm.hpp>
//#include <glm/gtc/random.hpp>

//#include <ThirdParty/ImGui/imgui_docking/imgui.h>
//#include <ThirdParty/assimp/Importer.hpp>
//#include <ThirdParty/assimp/postprocess.h>
//#include <ThirdParty/assimp/scene.h>

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <FrameWork/AFW/ImGUI/ImGuiEx/imgui_widgets.h>

#include <FrameWork/AFW/Interface/IconsFontAwesome4.h>
#include <FrameWork/AFW/Tools/afw_dialogs.h>

//#include "../../Object/hex_surface_hex_object.h"

#define CARTESIAN_HEX_SURFACE_GENERATOR_BLOCK_START "#<"
#define CARTESIAN_HEX_SURFACE_GENERATOR_BLOCK_END  ">#"

void cart_to_hex_surface_widget_class::display_ui(bool& update_geometry_data, float x_pos, float y_pos) {
	text("PLY File : ", x_pos, y_pos);

	if (ex_button(cart_to_hex_surface_generator_parameters.ply_file_name + "###ctovb01", x_pos + 120, y_pos, 150, 20))
		get_ply_file();

	y_pos += 25;

	text("X-axis", x_pos, y_pos);
	float_input("###cvxstart", cart_to_hex_surface_generator_parameters.x_start, x_pos + 60, y_pos, 75.0f);
	float_input("###cvxend", cart_to_hex_surface_generator_parameters.x_end, x_pos + 190.0f, y_pos, 75.0f);

	y_pos += 20;
	text("Y-axis", x_pos, y_pos);
	float_input("###cvystart", cart_to_hex_surface_generator_parameters.y_start, x_pos + 60, y_pos, 75.0f);
	float_input("###cvyend", cart_to_hex_surface_generator_parameters.y_end, x_pos + 190.0f, y_pos, 75.0f);

	y_pos += 30;
	text("Scale/radius", x_pos + 30, y_pos);
	float_input("###ctvtrad", cart_to_hex_surface_generator_parameters.ctov_scale, x_pos + 160, y_pos, 75.0f);

	y_pos += 30;
	text("hex_surface Size", x_pos + 30, y_pos);
	float_input("###ctvvsize", cart_to_hex_surface_generator_parameters.hex_size, x_pos + 160, y_pos, 75.0f);

	y_pos += 30;
	if (ex_button("Define Cartesian Data", x_pos + 60, y_pos, 180, 20))
		define_cartesian_data();

	y_pos += 30;
	if (ex_button("Generate Hex Surface", x_pos + 70, y_pos, 150, 20))
		cartesian_to_hex_surface(update_geometry_data);

	y_pos += 30;
	text("Data Range", x_pos, y_pos);
	integer_input("###ctvmindr", cart_to_hex_surface_generator_parameters.min_data_value, x_pos + 100, y_pos, 45.0f);
	integer_input("###ctvmaxdr", cart_to_hex_surface_generator_parameters.max_data_value, x_pos + 190, y_pos, 45.0f);

	y_pos += 30;

	if (ex_button(ICON_FA_UPLOAD " Save###gs", x_pos + 35, y_pos, 100, 20))
		save_cart_to_hex_surface_generation_parameters();

	if (ex_button(ICON_FA_DOWNLOAD " Load" "###gdl", x_pos + 165, y_pos, 100, 20))
		load_cart_to_hex_surface_generation_parameters();
}

void cart_to_hex_surface_widget_class::define_cartesian_data() {
	import_ply_file_to_cartesian_array();
	define_default_hex_surface_limits();
}

void cart_to_hex_surface_widget_class::import_ply_file_to_cartesian_array() {
	if (std::filesystem::exists(cart_to_hex_surface_generator_parameters.ply_file_pathname)) {
		if (!import_file(cart_to_hex_surface_generator_parameters.ply_file_pathname.string())) {
			////if (log_panel != NULL) log_panel->application_log.AddLog("ERROR : Could not import file %s\n", cart_to_hex_surface_generator_parameters.ply_file_pathname);
			return;
		}
		else {
			//if (log_panel != NULL) log_panel->application_log.AddLog("INFO : File %s imported successfuly\n", cart_to_hex_surface_generator_parameters.ply_file_pathname);
		}
	}
	else {
		printf("File of path %s does not exist\n", cart_to_hex_surface_generator_parameters.ply_file_pathname.c_str());
	}
}

void cart_to_hex_surface_widget_class::define_default_hex_surface_limits() {
	cart_to_hex_surface_generator_parameters.x_start = cartesian_point_data.min_x, cart_to_hex_surface_generator_parameters.x_end = cartesian_point_data.max_x;
	cart_to_hex_surface_generator_parameters.y_start = cartesian_point_data.min_y, cart_to_hex_surface_generator_parameters.y_end = cartesian_point_data.max_y;
}


void cart_to_hex_surface_widget_class::define_generation_parameters() {
	hex_surface_object_data->x_start = cart_to_hex_surface_generator_parameters.x_start;
	hex_surface_object_data->x_end   = cart_to_hex_surface_generator_parameters.x_end;
	hex_surface_object_data->y_start = cart_to_hex_surface_generator_parameters.y_start;
	hex_surface_object_data->y_end   = cart_to_hex_surface_generator_parameters.y_end;

	hex_surface_object_data->hex_size = cart_to_hex_surface_generator_parameters.hex_size;
}

void cart_to_hex_surface_widget_class::animation_action(bool& update_geometry_data, int animation_frame, int animation_time) {
	// load mesh animation does not depend upon frame or time.
	// A new grid is generated on each animation call so if want only one mesh generation
	// performed have a timeline interval of only one frame

	define_cartesian_data();
	cartesian_to_hex_surface(update_geometry_data, false);
}

void cart_to_hex_surface_widget_class::cartesian_to_hex_surface(bool& update_geometry_data, bool notification) {
//	printf("cart_to_hex_surface_widget_class :: in cartesian_to_hex_surface\n");

	if (hex_surface_object_data == NULL) {
		//std::cout << "cart_to_hex_surface_widget_class :: hex_surface_hex_object_to_execute == NULL #####\n";
		//if (log_panel != NULL) log_panel->application_log.AddLog("ERROR : Could not perform hex_surface generation. No entity selected.\n");
		return;
	}

	define_generation_parameters();
	//hex_surface_object_data->create_hex_surface_matrix();
	hex_surface_object_data->create_hex_grid();
	int matrix_size = int(hex_surface_object_data->hex_surface_matrix_data.size());

	glm::ivec3 matrix_dimension = hex_surface_object_data->grid_dimension; // testing only
//std::cout << "cart_to_hex_surface_widget_class :: cartesian_to_hex_surface :" <<  matrix_dimension.x << ":" << matrix_dimension.y << ":" << matrix_dimension.z =  ;
	for (glm::vec3 coordinate : cartesian_point_data.coordinates) {
		//int index = hex_surface_object_data->index_of_hex_surface_cell_with_cartesian_coord(coordinate.x, coordinate.y, coordinate.z);
		int index = hex_surface_object_data->index_of_hex_cell_with_cartesian_coord(coordinate.x, coordinate.y);

//std::cout << "cart_to_hex_surface_widget_class :: INDEX !!!!  :" <<index =  ;
		if (index > -1 && index < matrix_size) {
			hex_surface_object_data->hex_surface_matrix_data[index]++;// add one to number of points in the hex_surface cell
		}
	}
//printf("cart_to_hex_surface_widget_class :: execute_hex_surface_function 3333\n");

	update_geometry_data = true;

//printf("cart_to_hex_surface_widget_class :: execute_hex_surface_function 4444\n");

	if (notification) {
		vwDialogs::display_error_message("INFO :","hex_surface Creation From Function Completed.\n");
	}

}

void cart_to_hex_surface_widget_class::execute_hex_surface_function(bool notification) {
	printf("cart_to_hex_surface_widget_class :: in execute_hex_surface_function\n");

}

//------------------------------------------------------------
void cart_to_hex_surface_widget_class::get_ply_file() {
	char const* patterns[] = { "*.ply","*.obj","*.stl" };
	char const* file_pathname = vwDialogs::open_file(nullptr, patterns, 1);

	if (file_pathname == nullptr) {
		//if (log_panel != NULL) log_panel->application_log.AddLog("ERROR : No .ply file selected to perform hex_surface generation\n");
		return;
	}
	else
		printf("expression_file_pathname != NULL %s \n", file_pathname);

	std::filesystem::path relative_file_pathname = std::filesystem::relative(file_pathname);

	//cart_to_hex_surface_generator_parameters.ply_file_pathname = relative_file_pathname.string();
	cart_to_hex_surface_generator_parameters.ply_file_pathname = relative_file_pathname;


	std::filesystem::path file_path = file_pathname;

	//printf("cart_to_hex_surface_widget_class::get_ply_file() : %s ", cart_to_hex_surface_generator_parameters.ply_file_pathname);
	cart_to_hex_surface_generator_parameters.ply_file_name = file_path.stem().string();// File name without file extension

	//cart_to_hex_surface_generator_parameters.ply_file_name = vwDialogs::get_filename(file_pathname, "\\");
}

// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

bool cart_to_hex_surface_widget_class::import_file(const std::string& filepath) {
	const uint32_t cMeshImportFlags =
		aiProcess_CalcTangentSpace |
		aiProcess_Triangulate |
		aiProcess_SortByPType |
		aiProcess_GenNormals |
		aiProcess_GenUVCoords |
		aiProcess_OptimizeMeshes |
		aiProcess_ValidateDataStructure;

	Assimp::Importer Importer;

	const aiScene* pScene = Importer.ReadFile(filepath.c_str(), cMeshImportFlags);

	if (pScene && pScene->HasMeshes())
	{
		cartesian_point_data.reset();

		auto* mesh = pScene->mMeshes[0];

		for (uint32_t i = 0; i < mesh->mNumVertices; i++)
		{
			glm::vec3 mPos;
			mPos = { mesh->mVertices[i].x * cart_to_hex_surface_generator_parameters.ctov_scale, mesh->mVertices[i].y * cart_to_hex_surface_generator_parameters.ctov_scale ,mesh->mVertices[i].z * cart_to_hex_surface_generator_parameters.ctov_scale };

			cartesian_point_data.add_coordinate(mPos);
		}
		return true;
	}

	return false;
}

bool cart_to_hex_surface_widget_class::save_cart_to_hex_surface_generation_parameters() {
//printf("save button clicked\n");// replace with clear variables
	char const* patterns[] = { "*.hgc" };
	char const* file_pathname = vwDialogs::save_file(nullptr, patterns, 1);

	if (file_pathname == nullptr) {
		//if (log_panel != NULL) log_panel->application_log.AddLog("ERROR : No file defined to save hex_surface generation parameter data to\n");
		return false;
	}
	if (!vwfw_import_export.open_file_stream(file_pathname, OVER_WRITE_FUNCTION_FILE)) {
		vwDialogs::display_error_message("Export File", "ERROR : Could not open stream to save Hex Cartesian to hex_surface data to file " + std::string(file_pathname) + "\n");
		return false;
	}

	export_cart_to_hex_surface_data(vwfw_import_export.stream);
	vwfw_import_export.close_file_stream();

	return true;
}

void cart_to_hex_surface_widget_class::export_cart_to_hex_surface_data(std::fstream& stream) {
	stream << CARTESIAN_HEX_SURFACE_GENERATOR_BLOCK_START << std::endl;

	stream << cart_to_hex_surface_generator_parameters.ply_file_pathname.string() << std::endl;
	stream << cart_to_hex_surface_generator_parameters.ply_file_name  << std::endl;
	stream << cart_to_hex_surface_generator_parameters.x_start        << std::endl;
    stream << cart_to_hex_surface_generator_parameters.x_end          << std::endl;
    stream << cart_to_hex_surface_generator_parameters.y_start        << std::endl;
    stream << cart_to_hex_surface_generator_parameters.y_end          << std::endl;
    stream << cart_to_hex_surface_generator_parameters.ctov_scale     << std::endl;
	stream << cart_to_hex_surface_generator_parameters.hex_size     << std::endl;
	stream << cart_to_hex_surface_generator_parameters.min_data_value << std::endl;
	stream << cart_to_hex_surface_generator_parameters.max_data_value << std::endl;

	stream << CARTESIAN_HEX_SURFACE_GENERATOR_BLOCK_END << std::endl;
}

bool cart_to_hex_surface_widget_class::load_cart_to_hex_surface_generation_parameters() {
//printf("load button clicked\n");// replace with clear variables

	char const* patterns[] = { "*.hgc" };
	char const* file_pathname = vwDialogs::open_file(nullptr, patterns, 1);

	if (file_pathname == nullptr) {
		//if (log_panel != NULL) log_panel->application_log.AddLog("ERROR : No compute expresion file defined to import hex_surface generation parameter data from.\n");
		return false;
	}

	if (!vwfw_import_export.import_file(file_pathname)) {
		vwDialogs::display_error_message("Import File", "ERROR : Could not define buffer to import Hex Cartesian to hex_surface data file\n");
		return false;
	}

	int line_number = vwfw_import_export.line_number;
	std::vector<std::string> lines = vwfw_import_export.lines;

	return import_cart_to_hex_surface_data(lines, line_number);

	return true;
}

bool cart_to_hex_surface_widget_class::import_cart_to_hex_surface_data(std::vector<std::string>& lines, int& line_number) {
	std::string line;

	line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
	//std::cout << "hex_surface_function_import_export_class: read_expression_into_hex_surface_generator_parameters 1111 : " << line_number << ":" << lines[line_number] << std::endl;
	if (!FW::stringtools::contains(lines[line_number], CARTESIAN_HEX_SURFACE_GENERATOR_BLOCK_START)) { // The first line must be the randome generator  block start flag
		vwDialogs::display_error_message("Read Hex Cartesian to hex_surface", "ERROR :\n Could not find Cartesian to hex_surface start data block flag at line " + std::to_string(line_number) + "\n");
		return false;
	}

	line_number++;
	line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
	// Need this to deal with file paths created in the windows file system
	FW::filetools::define_prefered_file_pathname(line);
	cart_to_hex_surface_generator_parameters.ply_file_pathname = line;
	line_number++;
	line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
	cart_to_hex_surface_generator_parameters.ply_file_name = line;
	line_number++;
	line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
	cart_to_hex_surface_generator_parameters.x_start        = stof(line);
	line_number++;
	line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
	cart_to_hex_surface_generator_parameters.x_end          = stof(line);
	line_number++;
	line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
	cart_to_hex_surface_generator_parameters.y_start        = stof(line);
	line_number++;
	line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
	cart_to_hex_surface_generator_parameters.y_end          = stof(line);
	line_number++;
	line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
	cart_to_hex_surface_generator_parameters.ctov_scale     = stof(line);
	line_number++;
	line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
	cart_to_hex_surface_generator_parameters.hex_size     = stof(line);
	line_number++;
	line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
	cart_to_hex_surface_generator_parameters.min_data_value = stoi(line);
	line_number++;
	line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
	cart_to_hex_surface_generator_parameters.max_data_value = stoi(line);

	line_number++;
	line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
	//std::cout << "voxel_function_import_export_class: read_expression_into_voxel_generator_parameters 1111 : " << line_number << ":" << lines[line_number] << std::endl;
	if (!FW::stringtools::contains(lines[line_number], CARTESIAN_HEX_SURFACE_GENERATOR_BLOCK_END)) { // The first line must be the randome generator  block start flag
		vwDialogs::display_error_message("Read Hex Cartesian to hex_surface", "ERROR :\n Could not find Cartesian to hex surface end data block flag at line " + std::to_string(line_number) + "\n");
		return false;
	}

	return true;
}