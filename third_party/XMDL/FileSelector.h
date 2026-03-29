#pragma once
#ifndef FILESELECTOR_H
#define FILESELECTOR_H

#include <filesystem>
#include <windows.h>
#include <shobjidl.h>
#include <string>
#include <vector>

#include "log.h"


class FileSelector {
public:
	static void Init();
	static PWSTR SelectDir();
	static PWSTR SelectFile(COMDLG_FILTERSPEC filters[], const int filter_count);
	static std::vector<PWSTR> SelectFiles(COMDLG_FILTERSPEC filters[], const int filter_count);

	static void Quit();
private:
	static IFileOpenDialog* fodg;
};

#endif