#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <winsock2.h>
#include <iostream>
#include <string>
#include <filesystem>
#include <algorithm>
#undef min
#pragma comment(lib, "ws2_32.lib")
using namespace std;

class Receiver {
private:
	SOCKET s;
	string buffer;
public:
	Receiver(SOCKET s);

	int GET(string& a, const char* end);

	int GET(string& a, int len);
};