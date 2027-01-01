#include <iostream>
#include <string>

#include "Session.hpp"

int main(){
    session Session;
    std::string error;

     if (!Session.load(std::cin, error)) {
        std::cerr << "error: " << error << '\n';
        return 1;
    }

    std::string line, output;

     while (std::getline(std::cin, line)) {

        const session::Status status = Session.execute(line, output, error);
        if (status == session::Status::Exit) break;
        if (status == session::Status::Error) {
            std::cerr << "error: " << error << '\n';
        } else if (output == "\n") {
             std::cout << '\n';
        } else if (!output.empty()) {
             std::cout << output << '\n';
        }
    }
    return 0;
    
}