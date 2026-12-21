#pragma once
#include <vector>
#include <string>

#include <glm/gtc/random.hpp>

#include <FrameWork/AFW/ImGUI/ImGuiEx/imgui_widgets.h>

#include <FrameWork/VWFW/Application/vwfw_random_engine.h>
#include <FrameWork/VWFW/Core/vwfw_import_export.h>

#include "../Object/hex_surface_data_storage.h"

#define RANDOM_GENERATOR_BLOCK_START ":<"
#define RANDOM_GENERATOR_BLOCK_END   ">:"

#define DISTRIBUTION_PARAMETER_INPUT_TYPE_SINGLE_ID 1
#define DISTRIBUTION_PARAMETER_INPUT_TYPE_DUAL_ID   2

#define DISTRIBUTION_PARAMETER_DATA_BLOCK_START "|<"
#define DISTRIBUTION_PARAMETER_DATA_BLOCK_END ">|"

#define SHAPE_PARAMETER_DATA_BLOCK_START "(<"
#define SHAPE_PARAMETER_DATA_BLOCK_END   ">)"

class hex_surface_random_generator_widget_class {
public:
	hex_surface_random_generator_widget_class() {}
	~hex_surface_random_generator_widget_class() {}

    float shape_radius = 1.0f;
    float shape_scale  = 1.0f;
    //float voxel_size   = 1.0f;

    int shape_number_points = 100;
    hex_surface_data_type shape_voxel_value = 0;

    hex_surface_object_data_class *hex_surface_object_data = nullptr;

	void display_ui(bool &update_geometry_data, float x_pos = 10.0f, float y_pos = 30.0f) {

        text("Generate Hex Surface Random distribution.", x_pos+20, y_pos);

        y_pos += 30;
        text("Hex Surface Grid Range", x_pos + 100, y_pos);

		y_pos += 20;
		text(" Start               End", x_pos + 80, y_pos);

		x_pos = 20; y_pos += 20;

		text("X-axis", x_pos, y_pos);
		float_input("###gxstart", hex_surface_object_data->x_start, x_pos + 60, y_pos, 75.0f);
		float_input("###gxend", hex_surface_object_data->x_end, x_pos + 190.0f, y_pos, 75.0f);

		y_pos += 20;
		text("Y-axis", x_pos, y_pos);
		float_input("###gystart", hex_surface_object_data->y_start, x_pos + 60, y_pos, 75.0f);
		float_input("###gyend", hex_surface_object_data->y_end, x_pos + 190.0f, y_pos, 75.0f);

        y_pos += 30;
        text("Hex Size", x_pos + 30, y_pos);
        float_input("###randss", hex_surface_object_data->hex_size, x_pos + 160, y_pos, 75.0f);

        y_pos += 30;
	    text("Random Generation Method", x_pos + 35, y_pos);
	    y_pos += 25;
	    text("Distribution", x_pos + 30, y_pos);
        text("shape", x_pos + 180, y_pos);
	    y_pos += 25;

        ImGui::SetCursorPosX(x_pos + 70);
	    ImGui::SetCursorPosY(y_pos);
	    ImGui::RadioButton("###ampcrb", &generation_type, 0);
	    ImGui::SetCursorPosX(x_pos + 190);
	    ImGui::SetCursorPosY(y_pos);
	    ImGui::RadioButton("###amfsrb", &generation_type, 1);

        ImGui::Separator();

        // --------------------------------------------
        if (generation_type == 1) {
            y_pos += 30;
            text("Random Shape Generation", x_pos + 50, y_pos);

            y_pos += 25;
            ImGui::SetCursorPosX(x_pos + 90);
            ImGui::SetCursorPosY(y_pos);
            ImGui::SetNextItemWidth(75);
            ImGui::Combo("###ctovrgen", &random_shape_type, random_items, IM_ARRAYSIZE(random_items), IM_ARRAYSIZE(random_items));

            y_pos += 30;
            text("Shape Radius", x_pos + 30, y_pos);
            float_input("###randsr", shape_radius, x_pos + 160, y_pos, 75.0f);

            y_pos += 30;
            text("Hex Value", x_pos + 30, y_pos);
            float_input("###randsvv", shape_voxel_value, x_pos + 160, y_pos, 75.0f);

            y_pos += 30;
            text("Number of points", x_pos + 30, y_pos);
            integer_input("###randsnp", shape_number_points, x_pos + 160, y_pos, 75.0f);

            y_pos += 30;
            ImGui::SetCursorPosX(x_pos + 30);
            if (ImGui::Button("Generate Random Hex Grid shape")) {// button widget to activate the creation of a random number
                if (random_shape_type > 0) { generate_random_shape(update_geometry_data); }
            }
            ImGui::Separator();
            y_pos += 65;
        }

        // --------------------------------------------
        if (generation_type == 0) {
            ImGui::SetCursorPosY(y_pos + 30.0f);

            display_random_hex_generator(update_geometry_data);
            ImGui::Separator();
            y_pos += 230;
        }

        if (random_engine.rng_use_seed) { y_pos += 40; }

        if (ex_button(ICON_FA_UPLOAD " Save###hexrgs", x_pos + 35, y_pos, 100, 20))
        { save_random_generation_parameters();}

        if (ex_button(ICON_FA_DOWNLOAD " Load" "###hexrgl", x_pos + 165, y_pos, 100, 20))
        {load_random_generation_parameters();}
	}

    void animation_action(bool& update_geometry_data, int animaton_frame, float animation_time) {
        // Random number animation does not depend upon frame or time.
        // A new grid is generated on each animation call so if want only one random numner generation
        // performed have a timeline interval of only one frame 

        if (generation_type == 0) {
            if (!hex_surface_object_data) {
                vwDialogs::display_error_message("Display random HCP generator", " HCP voxel object data is not defined.");
                return;
            }

            if (!hex_surface_object_data->create_hex_grid(0)) {
                vwDialogs::display_error_message("Display random HCP generator", " Could not create the HCP voxel object matrix.");
                return;
            }

            random_engine.define_random_engine(); // Define the random engine input data to generate a randome number

            generate_random_hex_grid();
            update_geometry_data = true;
        }
        else {
            if (random_shape_type > 0) { generate_random_shape(update_geometry_data); }
        }
    }

    bool generate_random_shape( bool &update_geometry_data) {
printf("hex_surface_random_generator_widget_class : Generate Random shape 000 %i :\n", random_shape_type);

        vwDialogs::display_error_message("Generate Random Shape", "INFO : Not Yet Available.\n");
/*
        if(!hex_surface_object_data){
            vwDialogs::display_error_message("Generate Random Shape", "ERROR : Hex suface grid data not defied.\n");
            return false;
        }

        if (shape_number_points <= 0) {
            vwDialogs::display_error_message("Generate Random Shape", "ERROR : Number of points to generate randome shape needs to be greater than zero\n");
            return false;
        }

        if (shape_radius <= 0.0f) {
            vwDialogs::display_error_message("Generate Random Shape", "ERROR : Radius to generate randome shape needs to be greater than zero\n");
            return false;
        }

        if (shape_radius <= hex_surface_object_data->hex_size) {
            vwDialogs::display_error_message("Generate Random Shape", "ERROR : Radius to generate randome shape needs to be greater than the size of the Hex suface\n");
            return false;
        }

        float x_range = hex_surface_object_data->x_end - hex_surface_object_data->x_start;
        float y_range = hex_surface_object_data->y_end - hex_surface_object_data->y_start;

//printf("hex_surface_random_generator_widget_class : Generate Random shape 111 : %f : %f :%f  :\n",x_range, y_range,z_range);

        if (x_range == 0 || y_range == 0 ) {
            vwDialogs::display_error_message("Generate Random Shape", "ERROR : Invalid range of voxel grid to generate a random shape \n");
            return false;
        }

//printf("hex_surface_random_generator_widget_class : Generate Random shape 222 : \n");
       // if (!hex_surface_object_data->create_voxel_matrix(0)) {
        if (!hex_surface_object_data->create_hex_grid(0)) {
            vwDialogs::display_error_message("Generate Random Shape", "ERROR : Could not create a voxel grid to generate a random shape \n");
            return false;
        }
//printf("hex_surface_random_generator_widget_class : Generate Random shape 333 : \n");
        glm::vec3 r_coord;

        //cartesian_point_data.reset();

// folowing for testing only
//for (int i = -10; i < 10; i++) {
//        int inc = 2;
//        for (int w = 0; w < inc; w++) {
//            r_coord.x = float(i) + float(w)/float(inc);
//            r_coord.y = 0.0;
//            r_coord.z = 0.0;
//            cartesian_point_data.add_coordinate(r_coord);
//        }
//}


        // use srand() for different outputs
        srand(int(time(0)));

        for (int i = 0; i < shape_number_points; i++) {
            switch (random_shape_type) {
                case 0:  r_coord = glm::ballRand(shape_radius);      break;
                case 1:  r_coord = glm::sphericalRand(shape_radius); break;
                default: r_coord = glm::ballRand(shape_radius);		 break;
            }

            //index_data_type hex_index = hex_surface_object_data->index_of_voxel_cell_with_cartesian_coord(r_coord.x, r_coord.y, r_coord.z);
            index_data_type hex_index = hex_surface_object_data->index_of_hex_cell_with_cartesian_coord(r_coord.x, r_coord.y);
//printf("hex_surface_random_generator_widget_class : Generate Random Shape : ZZZZ : %i : %f : %f :%f \n",hex_index, r_coord.x, r_coord.y, r_coord.z);
            hex_surface_object_data->hex_surface_matrix_data[hex_index] = shape_voxel_value;
        }

        update_geometry_data = true;
        return true;
*/
        return false;

    }

    bool save_random_generation_parameters() {
        char const* patterns[] = { "*.hgr" };
        char const* file_pathname = vwDialogs::save_file(nullptr, patterns, 1);

        if (file_pathname == nullptr) {
            vwDialogs::display_error_message("Export File", "ERROR : No file defined to save Hex suface random generation component data to\n");
            return false;
        }
        //else
        //	std::cout << "Opened stream to saved Hex shader component data to file " << file_pathname << "\n";

        if (!vwfw_import_export.open_file_stream(file_pathname, OVER_WRITE_FUNCTION_FILE)) {
            vwDialogs::display_error_message("Export File", "ERROR : Could not open stream to save Hex suface random generation  component data to file " + std::string(file_pathname) + "\n");
            return false;
        }

        export_random_generator_data(vwfw_import_export.stream);
        vwfw_import_export.close_file_stream();

        return true;

    }

    void export_random_generator_data(std::fstream& stream) {
        stream << RANDOM_GENERATOR_BLOCK_START << std::endl;

        stream << hex_surface_object_data->x_start << std::endl;
        stream << hex_surface_object_data->x_end   << std::endl;
        stream << hex_surface_object_data->y_start << std::endl;
        stream << hex_surface_object_data->y_end   << std::endl;

        stream << hex_surface_object_data->hex_size << std::endl;
        stream << generation_type << std::endl;

        // Random generation type distribution data
        stream << DISTRIBUTION_PARAMETER_DATA_BLOCK_START << std::endl;
        stream << random_engine.rng_add_to_existing_grid  << std::endl;
        stream << random_engine.random_generator_index    << std::endl;
        stream << random_engine.rng_use_seed              << std::endl;
        stream << random_engine.seed_type_rb              << std::endl;
        stream << random_engine.rng_seed                  << std::endl;
        stream << random_engine.machine_seed_type_rb      << std::endl;
        stream << random_engine.random_distribution_index << std::endl;

        distribution_parameter_input_struct_type& dpi = random_engine.random_distribution_input_parameters[random_engine.random_distribution_index];
        if (dpi.input_type == distribution_parameter_input_type_enum::single) {
            if (dpi.parameter_1.data_type == distribution_parameter_data_type_enum::Integer) {
                stream << dpi.parameter_1.value.integer_p << std::endl;
            } else {
                stream << dpi.parameter_1.value.float_p << std::endl;
            }
        } else {
            if (dpi.parameter_1.data_type == distribution_parameter_data_type_enum::Integer) {
                stream << dpi.parameter_1.value.integer_p << std::endl;
                stream << dpi.parameter_2.value.integer_p << std::endl;
            } else {
                stream << dpi.parameter_1.value.float_p << std::endl;
                stream << dpi.parameter_2.value.float_p << std::endl;
            }
        }
        stream << DISTRIBUTION_PARAMETER_DATA_BLOCK_END << std::endl;

        // Random generation type shape data
        stream << SHAPE_PARAMETER_DATA_BLOCK_START << std::endl;
        stream << random_shape_type   << std::endl;
        stream << shape_radius        << std::endl;
        stream << shape_voxel_value   << std::endl;
        stream << shape_number_points << std::endl;
        stream << SHAPE_PARAMETER_DATA_BLOCK_END << std::endl;

        stream << RANDOM_GENERATOR_BLOCK_END << std::endl;
    }

    bool load_random_generation_parameters() {
        //std::cout <<"load button clicked\n");// replace with clear variables
        char const* patterns[] = { "*.hgr" };
        char const* file_pathname = vwDialogs::open_file(nullptr, patterns, 1);

        if (file_pathname == nullptr) {
            vwDialogs::display_error_message("Import File", "ERROR : No file defined to import Hex suface shader component data from\n");
            return false;
        }

        if (!vwfw_import_export.import_file(file_pathname)) {
            vwDialogs::display_error_message("Import File", "ERROR : Could not define buffer to import Hex suface shader component\n");
            return false;
        }

        int line_number = vwfw_import_export.line_number;
        std::vector<std::string> lines = vwfw_import_export.lines;

        return import_random_generator_data(lines,line_number);
    }

    bool import_random_generator_data(std::vector<std::string>& lines, int& line_number) {
        std::string line;

        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        //std::cout << "voxel_function_import_export_class: read_expression_into_voxel_generator_parameters 1111 : " << line_number << ":" << lines[line_number] << std::endl;
        if (!FW::stringtools::contains(lines[line_number], RANDOM_GENERATOR_BLOCK_START)) { // The first line must be the randome generator  block start flag
            vwDialogs::display_error_message("Read Hex suface shader component parameters", "ERROR :\n Could not find random generator start data block flag at line " + std::to_string(line_number) + "\n");
            return false;
        }

        // next eight lines read in order and of datatype of values that was exported
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        hex_surface_object_data->x_start = stof(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        hex_surface_object_data->x_end   = stof(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        hex_surface_object_data->y_start = stof(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        hex_surface_object_data->y_end   = stof(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        hex_surface_object_data->hex_size = stof(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        generation_type = stoi(line);
    
        line_number++;
        if (!FW::stringtools::contains(lines[line_number], DISTRIBUTION_PARAMETER_DATA_BLOCK_START)) { // The next line must be the random generator distribution data block start flag
            vwDialogs::display_error_message("Read Hex suface shader component parameters", "ERROR :\n Could not find random generator distribution data start data block flag at line "+ std::to_string(line_number) + " \n");
            return false;
        }

        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        random_engine.rng_add_to_existing_grid  = stoi(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        random_engine.random_generator_index    = stoi(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        random_engine.rng_use_seed              = stoi(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        random_engine.seed_type_rb              = stoi(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        random_engine.rng_seed                  = stoi(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        random_engine.machine_seed_type_rb      = stoi(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        random_engine.random_distribution_index = stoi(line);

        distribution_parameter_input_struct_type& dpi = random_engine.random_distribution_input_parameters[random_engine.random_distribution_index];
        if (dpi.input_type == distribution_parameter_input_type_enum::single) {

            if (dpi.parameter_1.data_type == distribution_parameter_data_type_enum::Integer) {
                line_number++;
                line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
                dpi.parameter_1.value.integer_p = stoi(line);
            }
            else {
                line_number++;
                line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
                dpi.parameter_1.value.float_p = stof(line);
            }
        }
        else {
            if (dpi.parameter_1.data_type == distribution_parameter_data_type_enum::Integer) {

                line_number++;
                line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
                dpi.parameter_1.value.integer_p = stoi(line);
                line_number++;
                line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
                dpi.parameter_2.value.integer_p = stoi(line);
            }
            else {
                line_number++;
                line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
                dpi.parameter_1.value.float_p = stoi(line);
                line_number++;
                line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
                dpi.parameter_2.value.float_p = stoi(line);
            }
        }

        line_number++;
        if (!FW::stringtools::contains(lines[line_number], DISTRIBUTION_PARAMETER_DATA_BLOCK_END)) { // The next line must be the random generator distribution data block start flag
            vwDialogs::display_error_message("Read Hex suface shader component parameters", "ERROR :\n Could not find random generator distribution data start data block flag at line " + std::to_string(line_number) + " \n");
            return false;
        }

        line_number++;
        if (!FW::stringtools::contains(lines[line_number], SHAPE_PARAMETER_DATA_BLOCK_START)) { // The next line must be the random generator distribution data block start flag
            vwDialogs::display_error_message("Read Hex suface shader component parameters", "ERROR :\n Could not find random generator distribution data start data block flag at line " + std::to_string(line_number) + " \n");
            return false;
        }

        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        random_shape_type = stoi(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        shape_radius = stof(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        shape_voxel_value = stoi(line);
        line_number++;
        line = lines[line_number]; line = FW::stringtools::truncate(line, line.size());
        shape_number_points = stoi(line);

        line_number++;
        if (!FW::stringtools::contains(lines[line_number], SHAPE_PARAMETER_DATA_BLOCK_END)) { // The next line must be the random generator distribution data block start flag
            vwDialogs::display_error_message("Read Hex suface shader component parameters", "ERROR :\n Could not find random generator distribution data start data block flag at line " + std::to_string(line_number) + " \n");
            return false;
        }

        line_number++;
        if (!FW::stringtools::contains(lines[line_number], RANDOM_GENERATOR_BLOCK_END)) { // The next line must be the random generator distribution data block start flag
            vwDialogs::display_error_message("Read Hex suface shader component parameters", "ERROR :\n Could not find random generator distribution data start data block flag at line " + std::to_string(line_number) + " \n");
            return false;
        }

        return true;
    }


	// Display the random number generator and distribution ImGui widgets to select the random number generator
    // and number ditribution function and enter the parameter data required to generate a random number and
    // generate the random number.
    void display_random_hex_generator(bool &update_geometry_data){
        random_engine.display_generation_inputs();

        ImGui::SetCursorPosX(100);
        if (ImGui::Button("Generate Random Hex Grid")) {// button widget to activate the creation of a random number
//printf("hex_grid : display_random_hex_generator 0000 \n");

            if(!hex_surface_object_data){
                vwDialogs::display_error_message("Display random Hex generator", " Hex suface object data is not defined.");
                return;
            }

            if (!hex_surface_object_data->create_hex_grid(0)) {
                vwDialogs::display_error_message("Display random Hex generator", " Could not create the Hex suface object matrix.");
                return;
            }
          
            random_engine.define_random_engine(); // Define the random engine input data to generate a randome number

            // Following testing only: Comment out or delete when finished
            //for (int i = 0; i < 20; i++) {
            //    random_engine.uniform_int_distribution.generate_random_number();
//printf("random_engine_class : generate_random_value gen_number : %i\n", uniform_int_distribution.generated_number_value.integer_p);
            //    printf("hex_grid_class : display_random_hex_generator random number : %i\n", random_engine.uniform_int_distribution.generated_number_value);
            //}

//printf("hex_surface_random_generator_widget_class: display_random_hex_generator 1111 : %i \n", random_engine.random_distribution_index);
            generate_random_hex_grid();
            update_geometry_data = true;
           // update_hex_grid_colors();

// Following testing only: Comment out or delete when finished
//for (int i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
    //random_engine.uniform_int_distribution.generate_random_number();
 //   printf("hex_surface_random_generator_widget_class : display_random_hex_generator 2222 gen_number : %i\n", hex_surface_object_data->hex_surface_matrix_data[i]);
 //   printf("hex_grid_class : display_random_hex_generator random number : %i\n", random_engine.uniform_int_distribution.generated_number_value);
//}

        }

    }

    // CRITICAL : The random_distribution_index assignment must match the index of the random_distributions array list that
    //            the user has selected in the ImGui combo widget of random number distributions.
    // Generate a random number for every hex grid cell based upon the selections made in the random engine GUI
    // One function exists for each possible number distribution type.
    void generate_random_hex_grid() {
         switch (random_engine.random_distribution_index) {
            case 0:  { uniform_int_distribution_hex_grid_random_generation(); break; }
            case 1:  { uniform_real_distribution_hex_grid_random_generation(); break; }
            case 2:  { bernoulli_distribution_hex_grid_random_generation(); break; }
            case 3:  { binomial_distribution_hex_grid_random_generation(); break; }
            case 4:  { geometric_distribution_hex_grid_random_generation(); break; }
            case 5:  { negative_binomial_distribution_hex_grid_random_generation(); break; }
            case 6:  { poisson_distribution_hex_grid_random_generation(); break; }
            case 7:  { exponential_distribution_hex_grid_random_generation(); break; }
            case 8:  { gamma_distribution_hex_grid_random_generation(); break; }
            case 9:  { weibull_distribution_hex_grid_random_generation(); break; }
            case 10: { extreme_value_distribution_hex_grid_random_generation(); break; }
            case 11: { normal_distribution_hex_grid_random_generation(); break; }
            case 12: { lognormal_distribution_hex_grid_random_generation(); break; }
            case 13: { chi_squared_distribution_hex_grid_random_generation(); break; }
            case 14: { cauchy_distribution_hex_grid_random_generation(); break; }
            case 15: { fisher_f_distribution_hex_grid_random_generation(); break; }
            case 16: { student_t_distribution_hex_grid_random_generation(); break; }
        }
    }


    // ##################################################################
    // ## Functions to generate a random number for each hex grid cell ##
    // ## One function is defined for each number ditribution type     ##

    // NOTE : The
    // if (random_engine.rng_add_to_existing_grid) {
    //      rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
    // }
    // to add random distribution numbers to the existing grid may not
    // be appropriate for all random distributons and has only been tested
    // for the bernoulli distribution. Use With Caution.

    void uniform_int_distribution_hex_grid_random_generation() {

        //for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.uniform_int_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type) random_engine.uniform_int_distribution.generated_number_value;
            
            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;

            // following for testing only commant out or delete when no longer used!!!!!!
//printf("hex_grid_class : uniform_int_distribution_hex_grid_random_generation random number : %i\n", random_engine.uniform_int_distribution.generated_number_value);
            //if(rn > 50)
            //     hex_surface_object_data->hex_surface_matrix_data[i] = 1;
            //else
            //    hex_surface_object_data->hex_surface_matrix_data[i] = 0;
        }
    }

    void uniform_real_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.uniform_real_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.uniform_real_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void bernoulli_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.bernoulli_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.bernoulli_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
//printf("hex_grid : bernoulli_distribution_hex_grid_random_generation : %i \n", hex_surface_object_data->hex_surface_matrix_data[i]);
        }
    }
    void binomial_distribution_hex_grid_random_generation() {
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.binomial_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.binomial_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void geometric_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.geometric_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.geometric_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void negative_binomial_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.negative_binomial_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.negative_binomial_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void poisson_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.poisson_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.poisson_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void exponential_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.exponential_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.exponential_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void gamma_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.gamma_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.gamma_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void weibull_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.weibull_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.weibull_distribution.generated_number_value;
            
            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void extreme_value_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.extreme_value_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.extreme_value_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void normal_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.normal_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.normal_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void lognormal_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.lognormal_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.lognormal_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void chi_squared_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.chi_squared_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.chi_squared_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void cauchy_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.cauchy_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.cauchy_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void fisher_f_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.fisher_f_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.fisher_f_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }
    void student_t_distribution_hex_grid_random_generation(){
        for (size_t i = 0; i < hex_surface_object_data->hex_surface_matrix_data.size(); i++) {
            random_engine.student_t_distribution.generate_random_number();

            hex_surface_data_type rn = (hex_surface_data_type)random_engine.student_t_distribution.generated_number_value;

            if (random_engine.rng_add_to_existing_grid) {
                rn = hex_surface_object_data->hex_surface_matrix_data[i] + rn;
            }

            hex_surface_object_data->hex_surface_matrix_data[i] = rn;
        }
    }


protected:

private:
	random_engine_class random_engine;

    const char* random_items[3] = { "None", "circle", "disc" };// This cannot be defined outside this function	
    //std::vector <std::string> random_items = { "None","Ball", "Sphere" };// This cannot be defined outside this function	= { "Ball", "Sphere" };// This cannot be defined outside this function	
    int random_shape_type = 0;

    int generation_type = 0;

    vwfw_import_export_class vwfw_import_export;

};
