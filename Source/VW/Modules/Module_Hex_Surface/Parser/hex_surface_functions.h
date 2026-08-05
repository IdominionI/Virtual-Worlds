#pragma once

//#include "Source/Cart2D/Objects/cart2D_grid_base.h"
#include "Source/VW/Modules/Module_Hex_surface/Object/hex_surface_object.h"
#include "Source/VW/Parser/functions.h"

// ###### HEXAGONAL GRID CELL PARSER TOKEN DEFINITIONS ######

#define HCP_GRID_NEIGHBOUR_H0  "H0"
#define HCP_GRID_NEIGHBOUR_H1  "H1"
#define HCP_GRID_NEIGHBOUR_H2  "H2"
#define HCP_GRID_NEIGHBOUR_H3  "H3"
#define HCP_GRID_NEIGHBOUR_H4  "H4"
#define HCP_GRID_NEIGHBOUR_H5  "H5"
#define HCP_GRID_NEIGHBOUR_H6  "H6"
//#define HCP_GRID_NEIGHBOUR_H7  "H7"
//#define HCP_GRID_NEIGHBOUR_H8  "H8"
//#define HCP_GRID_NEIGHBOUR_H9  "H9"
//#define HCP_GRID_NEIGHBOUR_H10 "H10"
//#define HCP_GRID_NEIGHBOUR_H11 "H11"
//#define HCP_GRID_NEIGHBOUR_H12 "H12"

class hex_surface_functions_class : public functions_base_class {
public:
    hex_surface_functions_class() {}
    ~hex_surface_functions_class() {}
    // ################ FUNCTIONS TO RETRIEVE HEXAGONAL GRID CELL VALUES ###############

    //template <class T>
    bool get_hex_surface_grid_value(literal_node* dn, hex_surface_object_class *hex_surface_grid, index_data_type hex_surface_index) {

        if (hex_surface_index < 0 || hex_surface_index >= hex_surface_grid->hex_surface_object_data.hex_surface_matrix_data.size()) return false; //hex_surface_index is invalid

        std::string hex_surface_data_token = dn->function_token_definition.second;

		hex_surface_data_type hex_surface_neighbour_index = -1;
        int hex_surface_neighbour_id = -1;

        if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H0)  { hex_surface_neighbour_id = 0; }
        if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H1)  { hex_surface_neighbour_id = 1; }
        if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H2)  { hex_surface_neighbour_id = 2; }
        if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H3)  { hex_surface_neighbour_id = 3; }
        if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H4)  { hex_surface_neighbour_id = 4; }
        if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H5)  { hex_surface_neighbour_id = 5; }
        if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H6)  { hex_surface_neighbour_id = 6; }
        //if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H7)  { hex_surface_neighbour_id = 7; }
        //if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H8)  { hex_surface_neighbour_id = 8; }
        //if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H9)  { hex_surface_neighbour_id = 9; }
        //if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H10) { hex_surface_neighbour_id = 10; }
        //if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H11) { hex_surface_neighbour_id = 11; }
        //if (hex_surface_data_token == HCP_GRID_NEIGHBOUR_H12) { hex_surface_neighbour_id = 12; }

        if (hex_surface_neighbour_id < 0) { return false; } //have invalid hex neighbour token

        hex_surface_neighbour_index = get_hex_surface_neighbour_index(hex_surface_grid, hex_surface_index, hex_surface_neighbour_id);

        if (hex_surface_neighbour_index < 0 || hex_surface_neighbour_index > hex_surface_grid->hex_surface_object_data.hex_surface_matrix_data.size() - 1) { // Neighbour is outside of hex grid bounds and does not exist
//printf("hex_surface_functions_class : get_hex_surface_grid_value : INVALID hex_surface_neighbour_index\n ");
            dn->value.first = grid_value_data_type_enum::nan;// This is to indicate that the neighbour is to be ignored as it does not exist
            return true;
        }

        dn->value.first = hex_surface_grid->hex_surface_object_data.hex_surface_grid_value_data_type;

//printf("functions :: assign_hex_surface_grid_value $$$$$$$$$$$$$ : %i : %i\n", hex_surface_index, hex_surface_neighbour_index);
        switch (hex_surface_grid->hex_surface_object_data.hex_surface_grid_value_data_type) {
			case grid_value_data_type_enum::Boolean: dn->value.second.bvalue = hex_surface_grid->hex_surface_object_data.hex_surface_matrix_data[hex_surface_neighbour_index]; break;
			case grid_value_data_type_enum::Float:   dn->value.second.fvalue = hex_surface_grid->hex_surface_object_data.hex_surface_matrix_data[hex_surface_neighbour_index]; break;
			case grid_value_data_type_enum::Integer: dn->value.second.ivalue = hex_surface_grid->hex_surface_object_data.hex_surface_matrix_data[hex_surface_neighbour_index]; break;
			case grid_value_data_type_enum::Double:  dn->value.second.dvalue = hex_surface_grid->hex_surface_object_data.hex_surface_matrix_data[hex_surface_neighbour_index]; break;

// for testing :: Toggle this with above case statements when not testing
//case hex_surface_grid_value_data_type_enum::Boolean: dn->value.second.bvalue = hex_surface_grid->hex_surface_grid[hex_surface_neighbour_index];printf("Boolean:%i\n", hex_surface_grid->hex_surface_grid[hex_surface_neighbour_index]); break;
//case hex_surface_grid_value_data_type_enum::Float:   dn->value.second.fvalue = hex_surface_grid->hex_surface_grid[hex_surface_neighbour_index]; printf("Float:  %f\n", hex_surface_grid->hex_surface_grid[hex_surface_neighbour_index]); break;
//case hex_surface_grid_value_data_type_enum::Integer: dn->value.second.ivalue = hex_surface_grid->hex_surface_grid[hex_surface_neighbour_index]; printf("Integer:%i\n", hex_surface_grid->hex_surface_grid[hex_surface_neighbour_index]); break;
//case hex_surface_grid_value_data_type_enum::Double:  dn->value.second.dvalue = hex_surface_grid->hex_surface_grid[hex_surface_neighbour_index]; printf("Double: %d\n", hex_surface_grid->hex_surface_grid[hex_surface_neighbour_index]); break;
        }

        return true;
    }

	glm::ivec3 get_hex_surface_neighbour_index_coordinates(size_t neighbour, int x_index, int y_index, int z_index) {
		glm::ivec3 neighbor_index_coordinate = { x_index, y_index, z_index };

		if (neighbour == 0) { // Get grid value of the H0 hex_surface voxel
			return neighbor_index_coordinate;
		}

		if (z_index % 2 == 0) {  // Even Z 
			if (y_index % 2 == 0) { // Even Y 
				switch (neighbour) {
					//case 1: neighbor_index_coordinate.x = x_index;     neighbor_index_coordinate.y = y_index;     neighbor_index_coordinate.z = z_index + 1; break;
					//case 2: neighbor_index_coordinate.x = x_index;     neighbor_index_coordinate.y = y_index - 1; neighbor_index_coordinate.z = z_index + 1; break;
					//case 3: neighbor_index_coordinate.x = x_index - 1; neighbor_index_coordinate.y = y_index;     neighbor_index_coordinate.z = z_index + 1; break;

					case 1: neighbor_index_coordinate.x = x_index;     neighbor_index_coordinate.y = y_index + 1; neighbor_index_coordinate.z = z_index;    break;
					case 2: neighbor_index_coordinate.x = x_index + 1; neighbor_index_coordinate.y = y_index;     neighbor_index_coordinate.z = z_index;    break;
					case 3: neighbor_index_coordinate.x = x_index;     neighbor_index_coordinate.y = y_index - 1; neighbor_index_coordinate.z = z_index;    break;
					case 4: neighbor_index_coordinate.x = x_index - 1; neighbor_index_coordinate.y = y_index - 1; neighbor_index_coordinate.z = z_index;    break;
					case 5: neighbor_index_coordinate.x = x_index - 1; neighbor_index_coordinate.y = y_index;     neighbor_index_coordinate.z = z_index;    break;
					case 6: neighbor_index_coordinate.x = x_index - 1; neighbor_index_coordinate.y = y_index + 1; neighbor_index_coordinate.z = z_index;    break;

					//case 10: neighbor_index_coordinate.x = x_index;     neighbor_index_coordinate.y = y_index;     neighbor_index_coordinate.z = z_index - 1; break;
					//case 11: neighbor_index_coordinate.x = x_index;     neighbor_index_coordinate.y = y_index - 1; neighbor_index_coordinate.z = z_index - 1; break;
					//case 12: neighbor_index_coordinate.x = x_index - 1; neighbor_index_coordinate.y = y_index;     neighbor_index_coordinate.z = z_index - 1; break;
				}
			}
			else {// Odd Y 
				switch (neighbour) {
					//case 1: neighbor_index_coordinate.x = x_index + 1; neighbor_index_coordinate.y = y_index;     neighbor_index_coordinate.z = z_index + 1; break;
					//case 2: neighbor_index_coordinate.x = x_index;     neighbor_index_coordinate.y = y_index - 1; neighbor_index_coordinate.z = z_index + 1; break;
					//case 3: neighbor_index_coordinate.x = x_index;     neighbor_index_coordinate.y = y_index;     neighbor_index_coordinate.z = z_index + 1; break;

					case 1: neighbor_index_coordinate.x = x_index + 1; neighbor_index_coordinate.y = y_index + 1; neighbor_index_coordinate.z = z_index;    break;
					case 2: neighbor_index_coordinate.x = x_index + 1; neighbor_index_coordinate.y = y_index;     neighbor_index_coordinate.z = z_index;    break;
					case 3: neighbor_index_coordinate.x = x_index + 1; neighbor_index_coordinate.y = y_index - 1; neighbor_index_coordinate.z = z_index;    break;
					case 4: neighbor_index_coordinate.x = x_index;     neighbor_index_coordinate.y = y_index - 1; neighbor_index_coordinate.z = z_index;    break;
					case 5: neighbor_index_coordinate.x = x_index - 1; neighbor_index_coordinate.y = y_index;     neighbor_index_coordinate.z = z_index;    break;
					case 6: neighbor_index_coordinate.x = x_index;     neighbor_index_coordinate.y = y_index + 1; neighbor_index_coordinate.z = z_index;    break;

					//case 10:  neighbor_index_coordinate.x = x_index + 1; neighbor_index_coordinate.y = y_index;     neighbor_index_coordinate.z = z_index - 1; break;
					//case 11: neighbor_index_coordinate.x = x_index;     neighbor_index_coordinate.y = y_index - 1; neighbor_index_coordinate.z = z_index - 1; break;
					//case 12: neighbor_index_coordinate.x = x_index;     neighbor_index_coordinate.y = y_index;     neighbor_index_coordinate.z = z_index - 1; break;
				}
			}
		}

		return neighbor_index_coordinate;
	}

	// Determine if hex_surface voxel cell index coordinate voxel_index_coordinate is valid or not
	// Ie if it is outside the volume and limits of the hex_surface voxel matrix 
	bool valid_index_coordinate(hex_surface_object_class* hex_surface_grid, glm::ivec3 voxel_index_coordinate) {
		//QMessageBox::information(0, "get_voxel_neighbour_index_coordinates", "here06", QMessageBox::Ok);

		if (voxel_index_coordinate.z != 0) return false;
		if (voxel_index_coordinate.y < 0 || voxel_index_coordinate.x < 0) return false;

		if (voxel_index_coordinate.z % 2 == 0) {// even z level
			if (voxel_index_coordinate.y > hex_surface_grid->hex_surface_object_data.grid_dimension.y - 1) return false;

			if (voxel_index_coordinate.y % 2 == 0) { // even y coord
				if (voxel_index_coordinate.x > hex_surface_grid->hex_surface_object_data.grid_dimension.x - 1) return false;
			}
			else {
				if (voxel_index_coordinate.x > hex_surface_grid->hex_surface_object_data.grid_dimension.x - 2) return false;
			}
		}
		else {// odd z level
			if (voxel_index_coordinate.y > hex_surface_grid->hex_surface_object_data.grid_dimension.y - 2) return false;

			if (voxel_index_coordinate.y % 2 == 0) {// even y coord
				if (voxel_index_coordinate.x > hex_surface_grid->hex_surface_object_data.grid_dimension.x - 2) return false;
			}
			else {
				if (voxel_index_coordinate.x > hex_surface_grid->hex_surface_object_data.grid_dimension.x - 1) return false;
			}
		}

		//QMessageBox::information(0, "get_voxel_neighbour_index_coordinates", "here06A", QMessageBox::Ok);
		return true;
	}

    index_data_type get_hex_surface_neighbour_index(hex_surface_object_class* hex_surface_grid, index_data_type hex_surface_index, int neighbour_id) {
        if (neighbour_id == 0) { return hex_surface_index; }// hex grid cell self value;

		glm::ivec3 hex_surface_coordinate = hex_surface_grid->hex_surface_object_data.get_matrix_coordinate(hex_surface_index);
//if(hex_surface_index < 500){
//printf("functions :: get_hex_surface_neighbour_index ######### 00000: %i : %i : %i : %i \n", hex_surface_coordinate.x, hex_surface_coordinate.y, hex_surface_coordinate.z, hex_surface_index);
//}
		glm::ivec3 hex_surface_neighbour_coordinate = get_hex_surface_neighbour_index_coordinates(neighbour_id, hex_surface_coordinate.x, hex_surface_coordinate.y, 0);

//if(hex_surface_index < 500){
//printf("functions :: get_hex_surface_neighbour_index ######### 11111: %i : %i : %i : %i\n", hex_surface_neighbour_coordinate.x, hex_surface_neighbour_coordinate.y, hex_surface_neighbour_coordinate.z, hex_surface_index);
//}
        //if (hex_surface_neighbour_coordinate.y < 0 || hex_surface_neighbour_coordinate.y >= hex_surface_grid->hex_surface_object_data.grid_dimension.y) { return -1; }

        //if (hex_surface_neighbour_coordinate.y % 2 == 0) { // Even Y
        //    if (hex_surface_neighbour_coordinate.x < 0 || hex_surface_neighbour_coordinate.x >= hex_surface_grid->hex_surface_object_data.grid_dimension.x) { return -1; }
        //}
        //else {// Odd Y
        //    if (hex_surface_neighbour_coordinate.x < 0 || hex_surface_neighbour_coordinate.x >= hex_surface_grid->hex_surface_object_data.grid_dimension.x - 1) { return -1; }
        //}

		if (!valid_index_coordinate(hex_surface_grid, hex_surface_neighbour_coordinate)) {
//printf("hex_surface_functions_class : get_hex_surface_neighbour_index : !valid_index_coordinate %i : %i : %i \n", hex_surface_neighbour_coordinate.x, hex_surface_neighbour_coordinate.y, hex_surface_neighbour_coordinate.z);
			return -1;
		}

        index_data_type hex_surface_neighbour_index = hex_surface_grid->hex_surface_object_data.get_index_value(hex_surface_neighbour_coordinate.x, hex_surface_neighbour_coordinate.y, 0);

 //printf("hex_surface_functions_class :: get_hex_surface_neighbour_index VALID coordinate ######### : %i : %i : %i: %i\n", hex_surface_neighbour_coordinate.x, hex_surface_neighbour_coordinate.y, hex_surface_neighbour_coordinate.z, hex_surface_neighbour_index);

        return hex_surface_neighbour_index;
    }

private:
};


