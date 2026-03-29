#pragma once
#ifndef BINRW_H
#define BINRW_H

#include <sstream>
#include <fstream>

#include "log.h"
#include "sysutil.h"

struct BinaryStream {
	BinaryStream(const std::string& OUT_NAME) {

	}

	void Write(const void* data, const int packet) {
		if (data == nullptr) {
			printf("Trying to write NULL Data !");
		}

		out_stream.write((char*)&data, packet);
	}

	std::string out_name;
	std::ofstream out_stream;
};

struct ReadStream {
	ReadStream(const std::string& IN_NAME) {
		in_name = IN_NAME;
		in_stream = std::ifstream(in_name);
	}

	template <typename F>
	void ReadByLine(const F* line_handle) {
		std::string line;

		while (std::getline(in_stream, line)) {
			(*line_handle)(line);
		}
	}

	void Close() {

	}

	std::string in_name;
	std::ifstream in_stream;
};

#endif