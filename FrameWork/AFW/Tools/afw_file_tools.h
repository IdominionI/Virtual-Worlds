#pragma once

#include <fstream>
#include <sstream>
#include <filesystem>
#include <string>
#include <sys/stat.h>

#include <iostream>
#include <algorithm>

#include "afw_string_tools.h"
// Essential to have functions defined as inline functions

namespace FW {
    namespace filetools {

        inline bool define_prefered_file_pathname(std::string& file_pathname) {
            //printf("FW::filetools :: define_prefered_file_pathname 000 %s\n", file_pathname.c_str());

            if (FW::stringtools::contains(file_pathname, "\\")) {
                std::replace(file_pathname.begin(), file_pathname.end(), '\\', '/');
                FW::stringtools::replace(file_pathname, "//", "/");
                //printf("FW::filetools :: define_prefered_file_pathname 1111 changed %s\n", file_pathname.c_str());
                return true;
            }

            //printf("FW::filetools :: define_prefered_file_pathname 2222 unchanged %s\n", file_pathname.c_str());
            return false;
        }

        inline std::string read_all(std::fstream& stream) { // need this variable to be referened
            std::string file_text(std::istreambuf_iterator<char>{stream}, {});
            return file_text; // Cannot return above directly
        }

        inline std::string read_all(std::string fullPath) {
            std::ifstream f(fullPath.c_str());
            if (!f) {
                std::cout << "ERROR : FW::filetools::read_all : could not open/read file " << fullPath << std::endl;
                //printf("ERROR : FW::filetools::read_all : could not open/read file %s \n", fullPath.c_str());
                return "";
            }
            std::ostringstream ss;
            ss << f.rdbuf();
            //printf("########::filetools::read_all : !!!!!!  %s \n",ss.str());
            return ss.str();
        }

        inline bool directory_exists(std::string dir_pathname) {
            struct stat buffer;
            return (stat(dir_pathname.c_str(), &buffer) == 0);
        }

        inline bool file_exists(std::string file_pathname) {
            return std::filesystem::exists(file_pathname);
            //return false;
        }

    }
}// end of namespace FW
