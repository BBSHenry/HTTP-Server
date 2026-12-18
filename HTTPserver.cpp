// TCP 粘包/拆包演示 - 服务端
#define _CRT_SECURE_NO_WARNINGS
#include "receiver.h"
#include <winsock2.h>
#include <iostream>
#include <string>
#include <filesystem>
#include <algorithm>
#undef min
#pragma comment(lib, "ws2_32.lib")
using namespace std;

string GETpath(string s) {

    size_t firstSpace = s.find(' ');
    size_t secondSpace = s.find(' ', firstSpace + 1);

    return s.substr(firstSpace + 2, secondSpace - firstSpace - 2);
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);


    SOCKET listener = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(5000);
    bind(listener, (sockaddr*)&addr, sizeof(addr));
    listen(listener, 1);


    std::cout << "Waiting for client...\n";
    SOCKET c = accept(listener, nullptr, nullptr);


    // 故意等 1 秒再收: 客户端发来的几条消息会在缓冲区里"粘"在一起
    Sleep(1000);


    char buf[256];   // 故意用很小的缓冲区: 一条长消息会被"拆"成多次收到
    string buffer;
    int n= 0;
    size_t headerEnd;
    bool finish = false;
    int requestCounts = 0;
    Receiver receiver(c);
    while(true){
        string theLine = "";
        n = receiver.GET(theLine, "\r\n");
        if(n == 0)
            break;
        string path = GETpath(theLine);
        if (path.length() == 0) {
            path = "index.html";
        }
        FILE* fp = fopen(path.c_str(), "rb");
        if (fp == NULL) {
            const char* notFound = "HTTP/1.1 404 Not Found\r\n"
                "Content-Length: 9\r\n\r\n"
                "Not found";
            send(c, notFound, strlen(notFound), 0);
        }
        else {
            unsigned int bufferSize = std::filesystem::file_size(path);
            char* fileBuffer = (char*)malloc(bufferSize);
            fread(fileBuffer, 1, bufferSize, fp);
            send(c, "HTTP/1.1 200 OK\r\n", strlen("HTTP/1.1 200 OK\r\n"), 0);
            char contentLenBuffer[30];
            sprintf(contentLenBuffer, "Content-Length: %d\r\n\r\n", bufferSize);
            send(c, contentLenBuffer, strlen(contentLenBuffer), 0);
            send(c, fileBuffer, bufferSize, 0);
            free(fileBuffer);
            fclose(fp);
        }

        int contentLength = 0;
        
        while(true){

            receiver.GET(theLine, "\r\n");

            if(theLine.length() == 0)
                break;

            size_t colonPos = theLine.find(':');

            if (colonPos != string::npos) {

                string key = theLine.substr(0, colonPos);

                string value = theLine.substr(colonPos + 1);

                if (key == "Content-Length") {
                    contentLength = stoi(value);
                }
            }
        }
        receiver.GET(theLine, contentLength);
    }

    #if 0
        while (true) {
            
            

            n = recv(c, buf, sizeof(buf), 0);

            if (n <= 0) {
                finish = true;
                break;
            }

            buffer.append(buf, n);

            headerEnd = buffer.find("\r\n\r\n");

            if (headerEnd != string::npos) {
                cout << "HTTP request header received completely!\n";
                break;
            }
        }

        if(finish == true)
            break;

        if (buffer.find("\r\n\r\n") != string::npos) {

            size_t lineEnd = buffer.find("\r\n");

            string requestLine = buffer.substr(0, lineEnd);

            cout << "Request Line: " << requestLine << endl;

            size_t firstSpace = requestLine.find(' ');
            size_t secondSpace = requestLine.find(' ', firstSpace + 1);

            if (firstSpace != string::npos && secondSpace != string::npos) {

                string path = requestLine.substr(firstSpace + 2, secondSpace - firstSpace - 2);
                if (path.length() == 0) {
                    path = "index.html";
                }
                FILE* fp = fopen(path.c_str(), "rb");
                if (fp == NULL) {
                    const char* notFound = "HTTP/1.1 404 Not Found\r\n"
                    "Content-Length: 9\r\n\r\n"
                    "Not found";
                    send(c, notFound, strlen(notFound), 0);
                }
                else{
                    const char* pPath = path.c_str();
                    unsigned int bufferSize = std::filesystem::file_size(pPath);
                    char* fileBuffer = (char*)malloc(bufferSize);
                    fread(fileBuffer, 1, bufferSize, fp);
                    send(c, "HTTP/1.1 200 OK\r\n", strlen("HTTP/1.1 200 OK\r\n"), 0);
                    char contentLenBuffer[30];
                    sprintf(contentLenBuffer, "Content-Length: %d\r\n\r\n", bufferSize);
                    send(c, contentLenBuffer, strlen(contentLenBuffer), 0);
                    send(c, fileBuffer, bufferSize, 0);
                    free(fileBuffer);
                    fclose(fp);
                }
            }
        }
        size_t start = 0;
        int contentLength = 0;

        if (headerEnd != string::npos) {

            size_t start = 0;


            while (true) {

                size_t lineEnd = buffer.find("\r\n", start);

                if (lineEnd == string::npos) {
                    break;
                }

                string line = buffer.substr(start, lineEnd - start);

                size_t colonPos = line.find(':');

                if (colonPos != string::npos) {

                    string key = line.substr(0, colonPos);

                    string value = line.substr(colonPos + 1);

                    if (key == "Content-Length") {
                        contentLength = stoi(value);
                        break;
                    }
                }

                start = lineEnd + 2;
            }

            int received = 0;

            while(received < contentLength){
                n = recv(c, buf, int(std::min(contentLength - received, (int)sizeof(buf))), 0);

                if (n <= 0) {
                    break;
                }
                received += n;
            }
        }
        if(headerEnd != string::npos){
            int requestLength = headerEnd + 4 + contentLength;
            buffer.erase(0, requestLength);
            requestCounts++;
            std::cout<<requestCounts << "requestCounts \n";
        }
    }
    #endif
    closesocket(c);
    closesocket(listener);
    WSACleanup();
}