#ifndef LOG_H
#define LOG_H

#include <stdio.h>
#include <string.h>

#define __FILENAME__ (strchr(__FILE__, '\\') ? strchr(__FILE__, '\\') + 1 : __FILE__)
#define PRINT_LOG(...) ::LOG::Log(__FILENAME__, __LINE__, __VA_ARGS__)
#define ERROR_LOG(...) ::LOG::Error(__FILENAME__, __LINE__, __VA_ARGS__)

namespace LOG {
	inline void Log(const char* FILE, const int LINE, const char* MESSAGE) {
		printf("%s [%s:%d]\n", MESSAGE, FILE, LINE);
	}

	inline void Error(const char* FILE, const int LINE, const char* MESSAGE) {
		printf("// ERROR: %s [%s:%d]\n", MESSAGE, FILE, LINE);
	}
}

#endif