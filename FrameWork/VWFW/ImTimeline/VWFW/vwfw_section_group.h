#pragma once

#include "../Timeline.h"

#include "../Core/CoreDefines.h"
#include "../TimelineData/ImDataController.h"
#include "../TimelineViews/INodeView.h"

// Cannot resolve using timeline in the same window as a series of subgroups of timeline class 
// that utilise a collapsing header or not as the drawing routines defined in the addon does not
// recognise the y coordinate of the end of the previous timeline drawlist routines to draw the
// next timeline section and nodes at the correct y coordinate in the display window. Result is
// that it draws timeline sections and node overlapping the first timeline section and nodes.
// 
// Cannot dosplay as a child window as then have problems with the timeline horizontal time
// scroll bar being of length of whole width of display and is of a constant width that cannot 
// be changed. Only resolution is to have each group of timelines to be diaplyed in a seperate
// ImGui window that can be docked. But docking also has problems. 
/*
class vwfw_timeline_section_group_class : public ImTimeline::Timeline {
public:
	vwfw_timeline_section_group_class() {}
	~vwfw_timeline_section_group_class() {}

	int  group_id = -1;
	bool active_group = false;
    bool root_group = false;
	std::string group_name = "group";

    void test_group_init() {
        //group_id = 0;
        //group_name = "test group";

        const int CATEGORY_SWEETS_ID = 0;
        const int CATEGORY_DRINKS_ID = 1;
        const int CATEGORY_FOOD_ID = 2;

        AddNewNode(CATEGORY_SWEETS_ID, 10, 30, "Pudding");
        AddNewNode(CATEGORY_DRINKS_ID, 20, 40, "Coffee");
        AddNewNode(CATEGORY_DRINKS_ID, 45, 60, "Cafe Latte");
        AddNewNode(CATEGORY_FOOD_ID, 25, 70, "Pasta");

        SetTimelineName(CATEGORY_SWEETS_ID, "Sweets");
        SetTimelineName(CATEGORY_FOOD_ID, "Food");
        SetTimelineName(CATEGORY_DRINKS_ID, "Drinks");

    }

    //-----------------------
    void display_timeline_group() {
        ImGui::Begin(group_name.c_str());
                DrawDebugGUI();

                std::string acb = "Active##" + std::to_string(group_id);
                ImGui::Checkbox(acb.c_str(), &active_group);
                hovered_node = nullptr;
                DrawTimeline();

                if (hovered_section && !hovered_node) {
//printf("Section hovered %i, %i\n", hovered_section->timeline_section_hovered, hovered_section->mID);

                    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
                        selected_section = hovered_section;
                        if (selected_section) {
printf("group Selected time line LLL %i\n", selected_section->mID);
                        }
                    }

                    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
                        selected_section = hovered_section;
                        if (selected_section) {
printf("group Selected time line RRR %i\n", selected_section->mID);
                        }
                    }

                }

                if (hovered_node) {
                    //printf("Node hovered %s : %i\n", hovered_node->displayText.c_str(), hovered_node->GetSection());
                    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
                        selected_node = hovered_node;
                        if (selected_node) {
printf("group Selected node LLL %i : %s \n", selected_node->GetSection(), selected_node->displayText.c_str());
                        }

                    }

                    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
                        selected_node = hovered_node;
                        if (selected_node) {
printf("group Selected node RRR %i : %s \n", selected_node->GetSection(), selected_node->displayText.c_str());
                        }
                    }
                }       
            ImGui::End();
    }

protected:

private:
};

id_key_manager_class<unsigned int> timeline_section_group_id_key;// Must have data type unsigned int and defined outside of tree class otherwise node id not assigned correctly 

class vwfw_timeline_section_group_manager_class {
public:
    vwfw_timeline_section_group_manager_class() {}
    ~vwfw_timeline_section_group_manager_class() {}

    std::vector<vwfw_timeline_section_group_class *> vwfw_timeline_groups;

    bool add_new_group(std::string group_name) {
        if (group_exists(group_name)) {
            // error message
            return false;
        }

        vwfw_timeline_section_group_class *new_group = new vwfw_timeline_section_group_class;
        if (!new_group) {
            // error message
            return false;
        }

        new_group->group_id   = timeline_section_group_id_key.get_available_id_key();
        new_group->group_name = group_name;
        vwfw_timeline_groups.push_back(new_group);
        return true;
    }

    // --------------------------

    bool group_exists(std::string group_name) {
        for (vwfw_timeline_section_group_class* vwfw_timeline_group : vwfw_timeline_groups) {
            if (vwfw_timeline_group->group_name == group_name) {
                return true;
            }
        }
        return false;
    }

    vwfw_timeline_section_group_class* get_group(std::string group_name) {
        for (vwfw_timeline_section_group_class* vwfw_timeline_group : vwfw_timeline_groups) {
            if (vwfw_timeline_group->group_name == group_name) {
                return vwfw_timeline_group;
            }
        }
        return nullptr;
    }

    vwfw_timeline_section_group_class* get_group(int group_id) {
        for (vwfw_timeline_section_group_class* vwfw_timeline_group : vwfw_timeline_groups) {
            if (vwfw_timeline_group->group_id == group_id) {
                return vwfw_timeline_group;
            }
        }
        return nullptr;
    }


    bool delete_group(std::string group_name) {
        vwfw_timeline_section_group_class* timeline_section_group = get_group(group_name);
        if (timeline_section_group) {
            timeline_section_group_id_key.assign_free_id_key(timeline_section_group->group_id);
            delete timeline_section_group;
            return true;
        }
        return false;
    }

    bool delete_group(int group_id) {
        vwfw_timeline_section_group_class* timeline_section_group = get_group(group_id);
        if (timeline_section_group) {
            timeline_section_group_id_key.assign_free_id_key(timeline_section_group->group_id);
            delete timeline_section_group;
            return true;
        }
        return false;
    }

    void set_all_groups_timeline_frame(int frame) {
        for (vwfw_timeline_section_group_class *vwfw_timeline_group : vwfw_timeline_groups) {
            vwfw_timeline_group->SetStartFrame(frame);
        }
    }

    void set_all_groups_active() {
        for (vwfw_timeline_section_group_class* vwfw_timeline_group : vwfw_timeline_groups) {
            vwfw_timeline_group->active_group = true;
        }
    }

    void set_all_groups_inactive() {
        for (vwfw_timeline_section_group_class* vwfw_timeline_group : vwfw_timeline_groups) {
            vwfw_timeline_group->active_group = false;
        }
    }

private:
};
*/
// =================================================

#include "../Core/ImTimelineUtility.h"
#include "../TimelineCore/TimelinePlayer.h"

id_key_manager_class<unsigned int> timeline_group_id_key;// Must have data type unsigned int and defined outside of tree class otherwise node id not assigned correctly 
id_key_manager_class<unsigned int> timeline_section_id_key;// Must have data type unsigned int and defined outside of tree class otherwise node id not assigned correctly 
//id_key_manager_class<unsigned int> timeline_node_id_key;// Must have data type unsigned int and defined outside of tree class otherwise node id not assigned correctly 

class vwfw_timeline_group_class : public ImTimeline::Timeline {
public:
    vwfw_timeline_group_class() {}
    ~vwfw_timeline_group_class() {}

    int  group_id = -1;
    bool active_group = false;
    std::string group_name = "group";

    std::vector<vwfw_timeline_group_class*> timeline_subgroups = {};

    void test_group_init() {
        group_id = 0;
        group_name = "test group";

        const int CATEGORY_SWEETS_ID = 0;
        const int CATEGORY_DRINKS_ID = 1;
        const int CATEGORY_FOOD_ID = 2;

        AddNewNode(CATEGORY_SWEETS_ID, 10, 30, "Pudding");
        AddNewNode(CATEGORY_DRINKS_ID, 20, 40, "Coffee");
        AddNewNode(CATEGORY_DRINKS_ID, 45, 60, "Cafe Latte");
        AddNewNode(CATEGORY_FOOD_ID, 25, 70, "Pasta");

        SetTimelineName(CATEGORY_SWEETS_ID, "Sweets");
        SetTimelineName(CATEGORY_FOOD_ID, "Food");
        SetTimelineName(CATEGORY_DRINKS_ID, "Drinks");

        add_subgroup("Test subgroup0");
        vwfw_timeline_group_class* sg0 = get_subgroup("Test subgroup0");
        sg0->group_id = 1;
        add_subgroup("Test subgroup1");
        vwfw_timeline_group_class* sg1 = get_subgroup("Test subgroup1");
        sg1->group_id = 2;

//        if (sg) {
//printf("vwfw_timeline_section_group_class : test_group_init 00000 sg found \n");
            sg0->add_new_node(0, "test sg section0", "sg node test0", 50, 80);
            sg0->GetTimelineSection(0).group_id = sg0->group_id;
            sg0->GetTimelineSection(0).mID = 0;

            sg1->add_new_node(0, "test sg section1", "sg node test1", 20, 40);
            sg1->GetTimelineSection(0).group_id = sg1->group_id;
            sg1->GetTimelineSection(0).mID = 0;

            sg1->add_subgroup("sg1 subgroup");
            vwfw_timeline_group_class* sg1sg = sg1->get_subgroup("sg1 subgroup");
            sg1sg->group_id = 3;
            sg1sg->add_new_node(0, "test sg1sg section1", "sg1sg node test", 10, 40);
            sg1sg->GetTimelineSection(0).group_id = sg1sg->group_id;
            sg1sg->GetTimelineSection(0).mID = 0;

            sg1sg->add_subgroup("sg1sg subgroup");
            vwfw_timeline_group_class* sg1sgsg = sg1sg->get_subgroup("sg1sg subgroup");
            sg1sgsg->group_id = 4;
            sg1sgsg->add_new_node(0, "test sg1sgsg section1", "sg1sgsg node test", 10, 40);
            sg1sgsg->GetTimelineSection(0).group_id = sg1sgsg->group_id;
            sg1sgsg->GetTimelineSection(0).mID = 0;

    }

    int define_new_group_section_id() {
        return timeline_section_id_key.get_available_id_key();
    }

    int define_new_group_section(std::string section_name) {
        int section_id = timeline_section_id_key.get_available_id_key();

        if (HasSection(section_id)){
            // error message
            return -1;
        }

        InitializeTimelineSection(section_id, section_name);

        return section_id;
    }


    void add_new_node(int section_id, std::string section_name, std::string node_name, int start_frame, int end_frame) {
        if (!HasSection(section_id)) {
            AddNewNode(section_id, start_frame, end_frame, node_name);
            SetTimelineName(section_id, section_name);
        } else {
            AddNewNode(section_id, start_frame, end_frame, node_name);
        }
    }

    // --------------------------

    bool subgroup_exists(std::string subgroup_name) {
        for (vwfw_timeline_group_class*timeline_section_subgoup : timeline_subgroups) {
            if (timeline_section_subgoup->group_name == subgroup_name) {
                return true;
            }
        }
        return false;
    }

   //int 

    // Pre-order recursive search
    vwfw_timeline_group_class *find_subgroup(int group_id) {
        for (int i = 0; i < timeline_subgroups.size(); i++) {
//printf("vwfw_timeline_group_class : find_subgroup %i : %i : %i\n",i, timeline_subgroups, group_id);
            if (timeline_subgroups[i]->group_id == group_id) {
                return timeline_subgroups[i];
            }

            vwfw_timeline_group_class *subgroup = timeline_subgroups[i]->find_subgroup(group_id);
            if (subgroup) { return subgroup; }
        }

        return nullptr;
    }

    vwfw_timeline_group_class *get_subgroup(std::string subgroup_name) {
        for (vwfw_timeline_group_class* timeline_section_subgoup : timeline_subgroups) {
            if (timeline_section_subgoup->group_name == subgroup_name) {
                return timeline_section_subgoup;
            }
        }
        return nullptr;
    }

    vwfw_timeline_group_class *get_subgroup(int subgroup_id) {
        for (vwfw_timeline_group_class* timeline_section_subgoup : timeline_subgroups) {
            if (timeline_section_subgoup->group_id == subgroup_id) {
                return timeline_section_subgoup;
            }
        }
        return nullptr;
    }

    int get_subgroup_index(std::string subgroup_name) {
        for (int i = 0; i < timeline_subgroups.size();i++) {
            if (timeline_subgroups[i]->group_name == subgroup_name) {
                return i;
            }
        }
        return -1;
    }

    int get_subgroup_index(int subgroup_id) {
        for (int i = 0; i < timeline_subgroups.size();i++) {
            if (timeline_subgroups[i]->group_id == subgroup_id) {
                return i;
            }
        }
        return -1;
    }

    int add_subgroup(std::string subgroup_name) {
        if (subgroup_exists(subgroup_name)) {
            return -1;
        }

        vwfw_timeline_group_class*timeline_section_subgroup = new vwfw_timeline_group_class;
        if (!timeline_section_subgroup) { return -1; }

        timeline_section_subgroup->group_name = subgroup_name;
        timeline_section_subgroup->group_id = timeline_group_id_key.get_available_id_key();
        timeline_subgroups.push_back(timeline_section_subgroup);

        return timeline_section_subgroup->group_id;
    }

    // Needs to be tested
    bool delete_subgroup(int subgroup_id) {
        int subgroup_to_delete_index = get_subgroup_index(subgroup_id);
        if (subgroup_to_delete_index > -1) {
            for (int i = timeline_subgroups[subgroup_to_delete_index]->timeline_subgroups.size() - 1; i > -1; i--) {
                delete_child_subgroups(timeline_subgroups[subgroup_to_delete_index]->timeline_subgroups[i]);
            }

            delete_subgroup_sections(timeline_subgroups[subgroup_to_delete_index]);

            timeline_group_id_key.assign_free_id_key(timeline_subgroups[subgroup_to_delete_index]->group_id);
            delete timeline_subgroups[subgroup_to_delete_index];
            timeline_subgroups[subgroup_to_delete_index] = nullptr;

            timeline_subgroups.erase(timeline_subgroups.begin() + subgroup_to_delete_index);

            return true;
        }

        return false;
    }

    // Need to test this recursive delete function
    void delete_child_subgroups(vwfw_timeline_group_class *child_subgroup_to_delete) {
        
        for (int i = child_subgroup_to_delete->timeline_subgroups.size()-1; i > -1; i--) {
            int free_id = child_subgroup_to_delete->timeline_subgroups[i]->group_id;
            delete_child_subgroups(child_subgroup_to_delete->timeline_subgroups[i]);
            timeline_group_id_key.assign_free_id_key(free_id);
        }

        delete_subgroup_sections(child_subgroup_to_delete);

        timeline_group_id_key.assign_free_id_key(child_subgroup_to_delete->group_id);
        delete child_subgroup_to_delete;
        child_subgroup_to_delete = nullptr;
    }

    void delete_subgroup_sections(vwfw_timeline_group_class* subgroup_to_delete) {
        for (auto& timeline : subgroup_to_delete->mTimelines) {
            timeline_section_id_key.assign_free_id_key(timeline.second.mID);
            DeleteSection(timeline.second.mID);
        }
    }

    int get_subgroup_section(std::string section_name) {
        for (TimelineDataMap::const_iterator it = mTimelines.begin(); it != mTimelines.end(); ++it) {
            if (it->second.mProps.mSectionName == section_name) {
                return it->first;
            }
        }
        return -1;
    }

    sTimelineSection get_timeline_section(int section_id) {
        for (TimelineDataMap::const_iterator it = mTimelines.begin(); it != mTimelines.end(); ++it) {
            if (it->second.mID == section_id) {
                return it->second;
            }
        }
        return sTimelineSection();
    }

    // =====================================

    // Pre-order recursive action :- needs testing
    void set_all_groups_timeline_frame(int frame) {
        for (int i = 0; i < timeline_subgroups.size(); i++) {
            timeline_subgroups[i]->SetStartFrame(frame);
            timeline_subgroups[i]->set_all_groups_timeline_frame(frame);
        }
    }

    void set_all_groups_active() {
        for (int i = 0; i < timeline_subgroups.size(); i++) {
            timeline_subgroups[i]->active_group = true;
            timeline_subgroups[i]->set_all_groups_active();
        }
    }

    void set_all_groups_inactive() {
        for (int i = 0; i < timeline_subgroups.size(); i++) {
            timeline_subgroups[i]->active_group = false;
            timeline_subgroups[i]->set_all_groups_active();
        }
    }

    bool in_node_time_interval(int frame, sTimelineSection timeline) {
        if (timeline.mNodeView) {
//printf("Timeline::DrawTimeline : Section hovered 1111 %i, %i\n", timeline.second.timeline_section_hovered, timeline.second.mID);
            ImDataController* item_list = timeline.mNodeData;
            s32 index = 0;
            item_list->iterate([&](TimelineNode& node) {
                index++;

                if (node.start <= frame && node.end >= frame) {
                    return true;
                }
            });
        }

        return false;
    }

    //bool delete_all_section_nodes(sTimelineSection section) {
    //    DeleteItem(section.mID, 0, mTimelines[section.mID].mProps.mEndTimestamp);
    //}

    void delete_all_section_nodes(int section_id) {
        DeleteItem(section_id, 0, mTimelines[section_id].mProps.mEndTimestamp);
    }

    // -=---------------------------------------------------

    bool draw_group_timeline()
    {
        ImGuiIO& io = ImGui::GetIO();
        CollectInputData(mInputData, io.DeltaTime);
        updateTimelinePlayer(io.DeltaTime);

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImVec2 canvas_pos = ImGui::GetCursorScreenPos();
        ImVec2 canvas_size = ImGui::GetContentRegionAvail();
        int frameCount = ImMax(mFrameMax - mFrameMin, 1);

        // zoom in/out
        mVisibleFrameCount = (int)floorf((canvas_size.x - mStyle.LegendWidth) / mZoom);
        mStartFrame += mInputData.MouseScrollVertical * mInputData.ScrollDirection * mInputData.ScrollSpeed;
        mStartFrame = ImClamp(mStartFrame, mFrameMin, mFrameMax - mVisibleFrameCount);
        mZoom = ImLerp(mZoom, mZoomLerpTarget, 0.10f);

        if (mVisibleFrameCount >= frameCount && mStartFrame)
            mStartFrame = mFrameMin;

        //This Causes unwanted x scrolling problems
        //if (IsDragging())
        //{
        //    ImGuiIO& io = ImGui::GetIO();
        //    updateSideDragLogic(io.DeltaTime);
        //}

        if (mStartFrame + mVisibleFrameCount > mFrameMax)
        {
            mFrameMax = mStartFrame + mVisibleFrameCount;
        }

        if (mStartFrame < 0)
        {
            mStartFrame = 0;
        }

        //
        for (auto& timeline : mTimelines) {
            if (timeline.second.mNodeView) {
                timeline.second.mNodeView->PreDraw(); // TODO add deltatime
            }
        }

        // TODO Header draw in INodeView
        ImRect headerRect;
        headerRect.Min = canvas_pos;
        headerRect.Max = ImVec2(canvas_pos.x + canvas_size.x, canvas_pos.y + mStyle.HeaderHeight);
        DrawHeader(headerRect);

        ImVec2 childFrameSize(canvas_size.x, canvas_size.y - 8.f - headerRect.GetHeight() - (mStyle.HasScrollbar ? static_cast<int>(mStyle.ScrollbarThickness) : 0.f));

        ImGui::PushStyleColor(ImGuiCol_FrameBg, 0);

        ImGui::BeginChild(889, childFrameSize, ImGuiChildFlags_FrameStyle);

        ImVec2 contentMin = ImGui::GetItemRectMin();
        ImVec2 contentMax = ImGui::GetItemRectMax();
        ImRect contentRect(contentMin, contentMax);
        mContentAreaRect = contentRect;

        draw_list->PushClipRect(contentMin, contentMax, true);

        size_t customHeight = 0;
        
        // ++++++++++v
        size_t collapsing_header_padding = 0;
        mhovered_section = nullptr;
        hovered_node = nullptr;
        float  scroll_y = 0.0f;// +++++ To take care of vertical scroll offset
        display_child_group(timeline_subgroups, customHeight, collapsing_header_padding, contentMin, contentMax, canvas_pos, canvas_size, draw_list, contentRect, scroll_y);
        // ++++++++++^

        
        if (mStyle.HasSeekbar) {
            //drawSeekbarUI();
            draw_seekbar_UI(scroll_y);
        }

        ImGui::EndChild();
        ImGui::PopStyleColor();

        if (mStyle.HasScrollbar) {
            //DrawScrollbar();
            draw_scrollbar(scroll_y, customHeight);
        }

        return true;
    }

    void display_child_group(std::vector<vwfw_timeline_group_class*> &timeline_subgroups, size_t &customHeight,size_t &collapsing_header_padding, ImVec2 &contentMin, ImVec2 &contentMax, ImVec2 &canvas_pos, ImVec2 &canvas_size, ImDrawList* draw_list, ImRect &contentRect, float &scroll_y) {
        float offset = 7.0;
        for (vwfw_timeline_group_class* timeline_subgoup : timeline_subgroups) {
            std::string cht = timeline_subgoup->group_name + "##" + std::to_string(timeline_subgoup->group_id);

            ImGui::SetCursorPosX(collapsing_header_padding);
            if (ImGui::CollapsingHeader(cht.c_str())) {
                customHeight += 20 + offset;
                offset = 0.0;
                display_group_timeline_data(timeline_subgoup->group_id, timeline_subgoup->active_group, timeline_subgoup->mTimelines, customHeight, contentMin, contentMax, canvas_pos, canvas_size, draw_list, contentRect, scroll_y);
                collapsing_header_padding += 40;
                display_child_group(timeline_subgoup->timeline_subgroups, customHeight, collapsing_header_padding, contentMin, contentMax, canvas_pos, canvas_size, draw_list, contentRect, scroll_y);
                collapsing_header_padding -= 40;
            } else {
                customHeight += 30;
                //draw_list->PopClipRect();// This causes problems in linux version if not commented out. Seems not needed as is probably needed if have recursive child groups beyond 1 depth
            }

            //draw_list->PopClipRect();
        }
    }


    // mTimelines must be referenced or application will crash
    void display_group_timeline_data(int group_id,bool &active_group, TimelineDataMap &mTimelines, size_t &customHeight, ImVec2 &contentMin, ImVec2 &contentMax, ImVec2 &canvas_pos, ImVec2 &canvas_size, ImDrawList *draw_list, ImRect &contentRect, float& scroll_y) {

        // +++++++v
        std::string acb = "Active##ag" + std::to_string(group_id);
        ImGui::PushStyleColor(ImGuiCol_FrameBg, { 0.5f,0.5f,0.5f,1.0f });// Need this or do not get inactive box visable
        ImGui::Checkbox(acb.c_str(), &active_group);
        ImGui::PopStyleColor();
        customHeight += 20;

        scroll_y = ImGui::GetScrollY();// +++++ To take care of vertical scroll offset
//printf("Cursor pos BBB %f | %f : %f | %f\n", scroll_y, cbscreenpos.y, cbcurspos.y, contentMin.y);
//frame_bb.Max.y = window->DC.CursorPos.y + (text_offset_y - padding.y) + frame_height;

        // Need to test if y scroll bar is active so as to prevent nodes being incorrectly designnated 
        // as being hovered over and to be dragged.
        ImGuiID active_id = ImGui::GetActiveID();
        ImGuiID ysbactive_id = ImGui::GetWindowScrollbarID(ImGui::GetCurrentWindow(), ImGuiAxis_Y);
        ImGuiID xsbactive_id = ImGui::GetWindowScrollbarID(ImGui::GetCurrentWindow(), ImGuiAxis_X);

        bool y_scrollbar_active = false;
        bool x_scrollbar_active = false;
        if (active_id == ysbactive_id) { y_scrollbar_active = true; }
        if (active_id == xsbactive_id) { x_scrollbar_active = true; }
//printf("Active y scroll %i : %i | %i\n", active_id, ysbactive_id, y_scrollbar_active);
        // +++++++^

        for (auto& timeline : mTimelines) {
            f32 timeline_spacing = 5.0f;

            size_t localCustomHeight = timeline.second.mProps.mDisplayProperties.mHeight;
            ImVec2 pos = ImVec2(contentMin.x, contentMin.y + 1 + customHeight - scroll_y);// +++++ To take care of vertical scroll offset
            ImVec2 sz = ImVec2(canvas_size.x + canvas_pos.x, pos.y + localCustomHeight);
            ImRect lcontentRect = ImRect(pos, sz);

            customHeight += localCustomHeight + timeline_spacing;

            if (timeline.second.mNodeView) {
                timeline.second.mNodeView->DrawNodeView(lcontentRect, timeline.second, this);

                //++++++++++++++v
                if (!y_scrollbar_active && !x_scrollbar_active) {
//printf("Timeline::DrawTimeline : Section hovered 0000 %i, %i\n", timeline.second.timeline_section_hovered, timeline.second.mID);
                    if (timeline.second.timeline_section_hovered) {
                        mhovered_section = &timeline.second;
//printf("Timeline::DrawTimeline : Section hovered 1111 %i, %i\n", timeline.second.timeline_section_hovered, timeline.second.mID);
                        ImDataController* item_list = timeline.second.mNodeData;
                        s32 index = 0;
                        hovered_node = nullptr;
                        item_list->iterate([&](TimelineNode& node) {
                            index++;

                            if (node.timeline_node_hovered) {
                                hovered_node = &node;
//printf("Node hovered %s : %i\n", node.displayText.c_str(),node.GetSection());
                            }

                            });

                    }
                } else{
                    mhovered_section = nullptr;
                    hovered_node     = nullptr;
                }
                //++++++++++++++^
            }
        }

        //++++++++++++++v
        hovered_section = mhovered_section;
        //++++++++++++++^

        if (!y_scrollbar_active && !x_scrollbar_active) {
            if (IsDragging() && mSelectedNode != nullptr) {
                s32 mouseTimestamp = GetTimestampAtPixelPosition(mInputData.MousePos.x);

                if (mDragData.DragStartTimestamp == -1)
                    mDragData.DragStartTimestamp = mouseTimestamp - mSelectedNode->start;

                mDragData.DragNode.start = mouseTimestamp - mDragData.DragStartTimestamp;
                f32 nodeWith = mSelectedNode->end - mSelectedNode->start;
                mDragData.DragNode.end = mDragData.DragNode.start + nodeWith;
                mDragData.DragNode.displayProperties.mBackgroundColor = mSelectedNode->displayProperties.mBackgroundColor + 0x00301000;

                if (mInputData.LeftMouseDown == false) {
                    mDragData.DragState = eDragState::DragNodeEnd;
                }

                if (mDragData.DragState == eDragState::DragNodeEnd) {

                    if (mSelectedTimelineIndex >= 0)
                    {
                        MoveNode(mSelectedNode, mDragData.DragNode.start, mSelectedTimelineIndex);
                    }

                    mDragData.DragState = eDragState::None;
                    mDragData.DragStartTimestamp = -1;
                }
            }

            if (IsDragging()) {
                f32 width = mDragData.DragRect.GetWidth();
                f32 height = mDragData.DragRect.GetHeight();
                ImVec2 slotP1(mInputData.MousePos.x - mDragData.DragStartMouseDelta.x, mInputData.MousePos.y - mDragData.DragStartMouseDelta.y);
                ImVec2 slotP2(slotP1.x + width, slotP1.y + height);

                // background drop shadow
                ImVec2 slotP3 = slotP2;
                slotP3.x = slotP2.x + 20;
                slotP3.y = slotP2.y + contentRect.GetHeight();
                ImRect bgRect = ImRect(slotP1, slotP3);
                draw_list->AddRectFilled(slotP1, slotP3, ImTimelineUtility::Color::Black);

                ImVec2 slotP2Node(slotP1.x + width / 2, slotP1.y + height / 2);

                TimelineSectionProperties props = mTimelines[mDragData.DragNode.GetSection()].mProps;
                if (mTimelines[mDragData.DragNode.GetSection()].mNodeView) {
                    mTimelines[mDragData.DragNode.GetSection()].mNodeView->defaultNodeDraw(ImRect(slotP1, slotP2), mDragData.DragNode, this);
                }
            }
        }

        //draw_list->PopClipRect(); // this may be needed so is kept as commented out

    }

    void draw_seekbar_UI(float scroll_y)
    {
        if (mMainPlayer.get() == nullptr) {
            return;
        }
        f32 current_timestamp = mMainPlayer->GetCurrentTimestamp();

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImVec2 canvas_pos = ImGui::GetCursorScreenPos();
        ImVec2 canvas_size = ImGui::GetContentRegionAvail();

        //float  scroll_y = ImGui::GetScrollY();// +++++ To take care of vertical scroll offset

        f32 x = getSeekbarPositionX();
        f32 y = mContentAreaRect.Min.y;

        f32 x2 = x + mStyle.SeekbarWidth;
        f32 y2 = mContentAreaRect.Max.y;
        y2 = canvas_pos.y + canvas_size.y + scroll_y;

        // don't draw the seekbar when it goes out of view (when the start position shifts)
        if (current_timestamp >= mStartFrame && current_timestamp <= mFrameMax) {
//printf("draw_seekbar_UI %f : %f \n", y,y2);
            draw_list->AddRectFilled(ImVec2(x, y), ImVec2(x2, y2), mStyle.SeekbarColor, 0);
        }

        // timestamp text
        if (current_timestamp >= mStartFrame && current_timestamp <= mFrameMax) {
            std::string seekbarLabel;
            //ImTimelineUtility::sprint_f(seekbarLabel, "%d", static_cast<s32>(current_timestamp));
            seekbarLabel = std::to_string(static_cast<s32>(current_timestamp));// +++++
            draw_list->AddText(ImVec2(x + 10, y + 2), mStyle.SeekbarColor, seekbarLabel.c_str());
        }
    }

    void draw_scrollbar(float scroll_y, size_t customHeight)
    {
        if (mStyle.HasScrollbar == false)
            return;

        ImDrawList* draw_list = ImGui::GetWindowDrawList();

        ImVec2 canvas_size = ImGui::GetContentRegionAvail();
        ImVec2 scrollBarSize(canvas_size.x, 12.f);
        int frameCount = ImMax(mFrameMax - mFrameMin, 1);

        const float barWidthRatio = ImMin(mVisibleFrameCount / (float)frameCount, 1.f);
        const float barWidthInPixels = barWidthRatio * (canvas_size.x - mStyle.LegendWidth);

        ImGui::InvisibleButton("scrollBar", scrollBarSize);
        ImVec2 scrollBarMin = ImGui::GetItemRectMin();
        ImVec2 scrollBarMax = ImGui::GetItemRectMax();

        // ++++++++++++++v
        //scrollBarMin.y -= customHeight;
        //scrollBarMax.y -= customHeight;
        
        // ++++++++++++++^

        // ratio = number of frames visible in control / number to total frames

        float startFrameOffset = ((float)(mStartFrame - mFrameMin) / (float)frameCount) * (canvas_size.x - mStyle.LegendWidth);
//printf("draw_scrollbar %f : %f : %f : %f : %f \n", scrollBarMin.x, scrollBarMin.y, scrollBarMax.x, scrollBarMax.y, startFrameOffset);
        ImVec2 scrollBarA(scrollBarMin.x + mStyle.LegendWidth, scrollBarMin.y - 2);
        ImVec2 scrollBarB(scrollBarMin.x + canvas_size.x, scrollBarMax.y - 1);
        draw_list->AddRectFilled(scrollBarA, scrollBarB, 0xFF222222, 0);

        ImRect scrollBarRect(scrollBarA, scrollBarB);
        bool inScrollBar = scrollBarRect.Contains(mInputData.MousePos);

        draw_list->AddRectFilled(scrollBarA, scrollBarB, 0xFF101010, 8);

        ImVec2 scrollBarC(scrollBarMin.x + mStyle.LegendWidth + startFrameOffset, scrollBarMin.y);
        ImVec2 scrollBarD(scrollBarMin.x + mStyle.LegendWidth + barWidthInPixels + startFrameOffset, scrollBarMax.y - 2);
        draw_list->AddRectFilled(scrollBarC, scrollBarD, (inScrollBar || mInputData.IsMovingScrollBar) ? 0xFF606060 : 0xFF505050, 6);

        ImRect barHandleLeft(scrollBarC, ImVec2(scrollBarC.x + 14, scrollBarD.y));
        ImRect barHandleRight(ImVec2(scrollBarD.x - 14, scrollBarC.y), scrollBarD);

        bool onLeft = barHandleLeft.Contains(mInputData.MousePos);
        bool onRight = barHandleRight.Contains(mInputData.MousePos);

        static bool sizingRBar = false;
        static bool sizingLBar = false;

        draw_list->AddRectFilled(barHandleLeft.Min, barHandleLeft.Max, (onLeft || sizingLBar) ? 0xFFAAAAAA : 0xFF666666, 6);
        draw_list->AddRectFilled(barHandleRight.Min, barHandleRight.Max, (onRight || sizingRBar) ? 0xFFAAAAAA : 0xFF666666, 6);

        ImRect scrollBarThumb(scrollBarC, scrollBarD);

        if (mInputData.IsMovingScrollBar) {
            if (mInputData.LeftMouseDown == false) {
                mInputData.IsMovingScrollBar = false;
            }
            else {
                float framesPerPixelInBar = barWidthInPixels / (f32)mVisibleFrameCount;
                mStartFrame = int((mInputData.MousePos.x - mPanningData.panningViewSource.x) / framesPerPixelInBar) - mPanningData.panningViewFrame;
                mStartFrame = ImClamp(mStartFrame, mFrameMin, ImMax(mFrameMax - mVisibleFrameCount, mFrameMin));
            }
        }
        else {
            if (scrollBarThumb.Contains(mInputData.MousePos) && ImGui::IsMouseClicked(0)) {
                mInputData.IsMovingScrollBar = true;
                mPanningData.panningViewSource = mInputData.MousePos;
                mPanningData.panningViewFrame = -mStartFrame;
            }

            if (!sizingRBar && onRight && ImGui::IsMouseClicked(0)) {
                sizingRBar = true;
            }

            if (!sizingLBar && onLeft && ImGui::IsMouseClicked(0)) {
                sizingLBar = true;
            }
        }

    }

protected:
    sTimelineSection *mhovered_section = nullptr;
private:
};

//class vwfw_timeline_group_manager_class {
//    vwfw_timeline_group_manager_class() {}
//    ~vwfw_timeline_group_manager_class() {}
//
//    vwfw_timeline_group_class vwfw_timeline_groups;
//
//    bool define_new_group(std::string group_name) {
//       vwfw_timeline_groups.add_subgroup(group_name);
//    }
//
//
//
//};