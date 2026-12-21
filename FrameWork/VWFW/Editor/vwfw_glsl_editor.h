#pragma once

#include <filesystem>

#include "imgui.h"

#include <FrameWork/AFW/Tools/afw_dialogs.h>

#include <ThirdParty/ImGui/ImGui-IDE/TextEditor.h>

#include "../Core/vwfw_data_types.h"

#define SHORTCUT "Ctrl-"

class vwfw_glsl_editor_class {
public:
	vwfw_glsl_editor_class() {}
	~vwfw_glsl_editor_class() {}

	shader_file_type_enum file_type = shader_file_type_enum::undefined;
	//file_type_enum file_type = file_type_enum::pixel_shader;

	//std::filesystem::path  file_pathname = "./unnamed.txt";
	std::filesystem::path  file_pathname{ "./unnamed.txt" };

	void initialise(shader_file_type_enum defined_file_type, std::string defined_filename = "untitled") {
		file_type = defined_file_type;

		filename = defined_filename ;

		text_editor.SetLanguage(TextEditor::Language::Glsl());
		

		// For now it is decided to leave the auto complete feature
		// out of this cut down version of ImGui-IDE even though it is
		// a useful and desirable, it is not that critical to the
		// functionality of this editor and could create too many problems
		buildAutocompleteTrie();
		//configureTabAutocomplete(*tabs.back());
	}

	// The trie.clear(); function can crash the application
	// due to compilor undefined behaviour Need to keep an eye
	// and dissable if problems that cannot be resolved occur

	void buildAutocompleteTrie()
	{
		//ScopedTimer _t("buildAutocompleteTrie");
printf("vwfw_glsl_editor_class::buildAutocompleteTrie 000\n");
		trie.clear();
printf("vwfw_glsl_editor_class::buildAutocompleteTrie 111\n");
		auto language = text_editor.GetLanguage();
printf("vwfw_glsl_editor_class::buildAutocompleteTrie 222\n");
		if (language)
		{
printf("vwfw_glsl_editor_class::buildAutocompleteTrie 333\n");
			for (auto& word : language->keywords)
				trie.insert(word);
			for (auto& word : language->declarations)
				trie.insert(word);
			for (auto& word : language->identifiers)
				trie.insert(word);
		}

		text_editor.IterateIdentifiers([&](const std::string& id) { trie.insert(id); });
printf("vwfw_glsl_editor_class::buildAutocompleteTrie 444\n");

	}


	bool display_glsl_editor(){
		ImGui::SetNextWindowSize(ImVec2(500,1000), ImGuiCond_FirstUseEver);
		ImGui::Begin(file_pathname.string().c_str());
		//ImGui::Begin("Edit File");

		bool do_not_end_editing = true;

		ImVec2 editorSize = ImGui::GetContentRegionAvail();
		//if (editorSize.y > 1000) { editorSize.y = 1000; }

		text_editor.Render("Test text editor", editorSize, true);
		//text_editor.Render("Test text editor", { 400,600 }, true);
		std::string fm_id = "##glsl" + std::to_string(id);
		if (ImGui::BeginPopupContextItem(fm_id.c_str(), ImGuiPopupFlags_MouseButtonRight)) {
			if (!text_editor.GetCurrentSelectionText().empty())
			{
				if (ImGui::MenuItem("Copy", "Ctrl-C"))
				{
					text_editor.Copy();
				}
				if (ImGui::MenuItem("Cut", "Ctrl-X"))
				{
					text_editor.Cut();
				}
				if (ImGui::MenuItem("Paste", "Ctrl-V"))
				{
					text_editor.Paste();
				}
				if (ImGui::MenuItem("Select All", "Ctrl-A"))
				{
					text_editor.SelectAll();
				}
			}

			if (text_editor.GetCurrentSelectionText().empty())
			{
				if (ImGui::MenuItem("Open file...", SHORTCUT "Shift+O"))
				{
					import_file();
				}
				if (ImGui::MenuItem("Save", SHORTCUT "S", nullptr, file_pathname.has_filename()))
				{
					save_file(file_pathname);
				}
				if (ImGui::MenuItem("Save As...", SHORTCUT "Shift+S"))
				{
					save_file_as();
				}
				if (ImGui::MenuItem("Close file", SHORTCUT "Shift+S"))
				{
					do_not_end_editing = false;
				}
			}


			ImGui::EndPopup();
		}
		//ImGui::PopStyleVar();

		ImGui::End();
		return do_not_end_editing;
	}

	void save_file_as() {
		std::string pattern_types = "*.txt";

		switch (file_type) {
			case shader_file_type_enum::vertex_shader:   { pattern_types = "*vert.txt"; break; }
			case shader_file_type_enum::geometry_shader: { pattern_types = "*geo.txt"; break; }
			case shader_file_type_enum::pixel_shader:	  { pattern_types = "*pixel.txt"; break; }
			case shader_file_type_enum::compute_shader:  { pattern_types = "*comp.txt"; break; }
		}

		char const* patterns[] = { pattern_types.c_str()};
		char const* file_pathname_s = vwDialogs::save_file(nullptr, patterns, 1);

		if (file_pathname_s == nullptr) {
			vwDialogs::display_error_message("Save Hex Grid Brush", "ERROR : \n No file defined to save to\nSave file aborted");
			return;
		}
	
		file_pathname = file_pathname_s;

		save_file(file_pathname);

	}

	bool import_file() {
		std::string pattern_types = "*.txt";

		switch (file_type) {
			case shader_file_type_enum::vertex_shader:   { pattern_types = "*vert.txt"; break; }
			case shader_file_type_enum::geometry_shader: { pattern_types = "*geo.txt"; break; }
			case shader_file_type_enum::pixel_shader:	  { pattern_types = "*pixel.txt"; break; }
			case shader_file_type_enum::compute_shader:  { pattern_types = "*comp.txt"; break; }
		}

		char const* patterns[] = { pattern_types.c_str()};
		char const* file_pathname_s = vwDialogs::open_file(nullptr, patterns, 1);

		if (file_pathname_s == nullptr) {
			vwDialogs::display_error_message("Save Hex Grid Brush", "ERROR : \n No file defined to save to\nSave file aborted");
			return false;
		}
	
		file_pathname = file_pathname_s;

		return load_file(file_pathname);

		//return true;
	}

	bool save_file(std::filesystem::path file_pathname)
	{
		if (file_pathname.empty() || !file_pathname.has_filename()) {
			//error message
			printf("Could not save file : File path name is undefined\n");
			return false;
		}

		// save active document under a new path; auto-detect language if unset
		try
		{
			text_editor.StripTrailingWhitespaces();
			std::ofstream stream(file_pathname.c_str());
			stream << text_editor.GetText();
			stream.close();
			filename = file_pathname.filename().string();
		}
		catch (std::exception& e)
		{
			showError(e.what());
		}

		return true;
	}

	//void openFile(const std::string& path)
	bool load_file(std::filesystem::path import_file_pathname)
	{
//printf("vwfw_glsl_editor_class::load_file 000\n");
		if (import_file_pathname.empty() || !import_file_pathname.has_filename()) {
			return false;
		}

		try
		{
//printf("vwfw_glsl_editor_class::load_file 111\n");
			std::ifstream stream(import_file_pathname.c_str());
			std::string text;
			stream.seekg(0, std::ios::end);
			text.reserve(stream.tellg());
			stream.seekg(0, std::ios::beg);
			text.assign((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>());
			stream.close();

			originalText = text;
			syncedText = text; // 3-way merge base = last reconciled content
			text_editor.SetText(text);
			text_editor.SetLanguage(TextEditor::Language::Glsl());
			version = text_editor.GetUndoIndex();
			filename = import_file_pathname.filename().string();
//printf("vwfw_glsl_editor_class::load_file 111DDDD |%s|%s|\n", filename.c_str(), import_file_pathname.string().c_str());
			file_pathname = import_file_pathname;
			wantFocus = true;

//printf("vwfw_glsl_editor_class::load_file 222\n");
			buildAutocompleteTrie();
//printf("vwfw_glsl_editor_class::load_file 333\n");
		}
		catch (std::exception& e)
		{
//printf("vwfw_glsl_editor_class::load_file 444\n");
			showError(e.what());
			return false;
		}

//printf("vwfw_glsl_editor_class::load_file 555\n");
		return true;
	}

	bool load_text_to_edit(std::string text) {
		if (text.empty()) {
			return false;
		}

		originalText = text;
		syncedText = text; // 3-way merge base = last reconciled content
		text_editor.SetText(text);
		text_editor.SetLanguage(TextEditor::Language::Glsl());
		version = text_editor.GetUndoIndex();
		wantFocus = true;

		buildAutocompleteTrie();

		return true;
	}

	void  new_file() {
		if(!text_editor.IsEmpty()){
			text_editor.ClearText();
			file_pathname = "./unnamed.txt";
			filename = "unnamed";
		} else {
			load_text_to_edit("");
			file_pathname = "./unnamed.txt";
			filename = "unnamed";
		}
	}

private:

	TextEditor text_editor;
//private:
	// per-document state — each doc is its own dockable window
	//struct TabDocument {
	//	TextEditor editor;
		//TextDiff   diff;
		std::string filename = "untitled";
		std::string originalText;
		size_t      version = 0;
		size_t      id = 0;       // stable id for window labels
		bool        open = true;    // window open flag
		bool        wantFocus = false;   // request focus next frame
		bool        wantSplit = false;   // dock as a split next to the active doc
		bool        dockedOnce = false;   // have we forced this doc into the central node yet?
		TextEditor::Trie trie;
		// External-change watch (safe co-editing with Claude / other tools):
		//   diskMtime    = last on-disk write time we've reconciled with
		//   externalChange = disk changed under a DIRTY buffer (unresolved conflict)
		std::filesystem::file_time_type diskMtime{};
		bool        externalChange = false;
		bool        externallyTouched = false;   // edited on disk since you last viewed this tab (badge)
		bool        externalMarkers = false;   // gutter markers on externally-changed lines are live
		std::string syncedText;  // last persisted content (load/save/reload) = 3-way merge base
	//};




	void showError(const std::string& message)
	{
		printf("ERROR MESSAGE %S\n", message.c_str());

		// Need to facilitate sending message to a log widget !!!!!

		//if (auto* vp = ImGui::GetWindowViewport())
		//	dialogViewportId = vp->ID;
		//else
		//	dialogViewportId = ImGui::GetMainViewport()->ID;
		//dialogNeedsPlacement = true;
		//errorMessage = message;
		//state = State::confirmError;
	}
};