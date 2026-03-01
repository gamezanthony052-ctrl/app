#ifdef _WIN32
    #ifndef WINVER
        #define WINVER 0x0A00
    #endif
    #ifndef _WIN32_WINNT
        #define _WIN32_WINNT 0x0A00
    #endif
#endif

#include <cstdlib>
#include <iostream>
#include "httplib.h"

int main() {

    // Obtener el puerto desde variable de entorno (Render usa PORT)
    const char* port_env = std::getenv("PORT");
    int port = port_env ? std::stoi(port_env) : 8080;

    httplib::Server svr;

    // Ruta principal
    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("Hola, soy Anthony desde C++ en Render", "text/plain");
    });

    // Ruta de health check
    svr.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("Ok", "text/plain");
    });

    std::cout << "Escuchando en 0.0.0.0:" << port << std::endl;

    svr.listen("0.0.0.0", port);

    return 0;
}