#pragma once

#include <string>
#include <vector>

#include "imgui.h"

#include <FrameWork/AFW/Tools/afw_string_tools.h>

class vwfw_text_display_class {
public:
    vwfw_text_display_class() {}
    ~vwfw_text_display_class() {}

    void display_text(std::string header, std::string &text,bool &display_error_log, int error_code = 0) {
        ImGui::SetNextWindowSize(ImVec2(520, 600), ImGuiCond_FirstUseEver);
 //printf("vwfw_text_display_class : display_text 000\n");
        if (!ImGui::Begin("header##dth"))
        {
 //printf("vwfw_text_display_class : display_text 111 : !ImGui::Begin(header##dth)\n");
            ImGui::End();
            return;
        }

       lines.clear();

       lines = FW::stringtools::split(text, '\n');
       line_number = 0;
       
 //printf("vwfw_text_display_class : display_text 222\n");

       ImGui::SetCursorPosX((ImGui::GetWindowWidth())/2.0 );
       if (ImGui::Button("Exit")) {
           display_error_log = false;
       }

       ImGui::Separator();

        ImGui::BeginChild("header##dtc");
//printf("vwfw_text_display_class : display_text 222 %i\n", lines.size());
        for (int i = 0; i < lines.size(); i++) {
            //ImGui::Text("%10i  : %s", i, lines[i].c_str());
            ImGui::Text(lines[i].c_str());
        }

        ImGui::EndChild();
        ImGui::End();
    }

protected:

private:
    std::vector<std::string> lines = {};
    int line_number = -1;

};

