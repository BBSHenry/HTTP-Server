#include "receiver.h"
using namespace std;

Receiver::Receiver(SOCKET s) :s(s) {
}
int Receiver::GET(string& a, const char* end) {
	int pos;
	while (true) {
		pos = buffer.find(end);
		if (pos != string::npos) {
			a = buffer.substr(0, pos);
			break;
		}
		char buf[256];
		int n = recv(s, buf, sizeof(buf), 0);
		buffer.append(buf, n);
		if(n <= 0)
			return 0;
	}
	buffer.erase(0, pos + strlen(end));
	return 1;
}

int Receiver::GET(string& a, int len){
	int received = buffer.length();
	int n = 0;
	while (received < len) {
		char buf[256];
		n = recv(s, buf, int(std::min(len - received, (int)sizeof(buf))), 0);
		if(n <= 0)
			return 0;
		received += n;
		buffer.append(buf, n);
	}
	a = buffer;
	return 1;
}