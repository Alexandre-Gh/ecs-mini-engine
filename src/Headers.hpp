/*
** EPITECH PROJECT, 2024
** Cpp-Project-Template
** File description:
Rtype
*/

#ifndef HEADERS_H_
    #define HEADERS_H_

    #ifdef _WIN32
        #include <winsock2.h>
        #include <ws2tcpip.h>
    #else
        #include <arpa/inet.h>
    #endif
    #include <fstream>
    #include <iomanip>
    #include <iostream>
    #include <memory>
    #include <stdlib.h>
    #include <sstream>
    #include <string>
    #include <vector>
    #include <exception>
    #include <map>
    #include <queue>
    #include <functional>
    #include <sys/types.h>
    #include <unistd.h>
    #include <regex>
    #include <unordered_map>
    #include <math.h>
    #include <random>
    #include <filesystem>
    #include <cstdlib>

    #include "ErrorException.hpp"

#endif
