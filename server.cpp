
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

vector<string> services = {
    "Electrician",
    "Plumber",
    "Tutor",
    "Cleaner"
};

string toLower(string text) {
    transform(text.begin(), text.end(), text.begin(), ::tolower);
    return text;
}

string getResponse(string search) {
    string result = "[";
    bool first = true;

    for (string service : services) {
        if (search.empty() ||
            toLower(service).find(toLower(search)) != string::npos) {

            if (!first) result += ",";
            result += "\"" + service + "\"";
            first = false;
        }
    }

    result += "]";
    return result;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    bind(serverSocket, (sockaddr*)&serverAddress,
         sizeof(serverAddress));

    listen(serverSocket, 5);

    cout << "LocalConnect backend running at port 8080\n";

    while (true) {
        SOCKET client = accept(serverSocket, NULL, NULL);

        char buffer[4096] = {0};
        recv(client, buffer, sizeof(buffer) - 1, 0);

        string request(buffer);
        string body = "[]";

        if (request.find("OPTIONS ") == 0) {
            body = "";
        }
        else {
            size_t start = request.find("GET ");
            size_t end = request.find(" HTTP/");

            if (start != string::npos && end != string::npos) {
                string path = request.substr(start + 4, end - start - 4);

                if (path.find("/api/services") == 0) {
                    string search = "";
                    size_t q = path.find("?q=");

                    if (q != string::npos) {
                        search = path.substr(q + 3);
                    }

                    body = getResponse(search);
                }
            }
        }

        string response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: application/json\r\n"
            "Access-Control-Allow-Origin: *\r\n"
            "Access-Control-Allow-Methods: GET, OPTIONS\r\n"
            "Access-Control-Allow-Headers: Content-Type\r\n"
            "Content-Length: " + to_string(body.size()) +
            "\r\nConnection: close\r\n\r\n" + body;

        send(client, response.c_str(), response.size(), 0);
        closesocket(client);
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}



