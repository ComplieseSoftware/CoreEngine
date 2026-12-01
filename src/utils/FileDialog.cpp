#define NOMINMAX

#include <windows.h>
#include <commdlg.h>

#include "FileDialog.h"

std::string openFileDialog(const char* filter) {
	char fileSize[256] = { 0 };

	OPENFILENAMEA ofn = { 0 };

	ofn.lStructSize = sizeof(ofn);
	ofn.lpstrFile = fileSize;
	ofn.nMaxFile = sizeof(fileSize);
	ofn.lpstrFilter = filter;
	ofn.nFilterIndex = 1;
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

	if (GetOpenFileNameA(&ofn) == TRUE) {
		return std::string(fileSize);
	}
	else {
		return "";
	}
}