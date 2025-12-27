#include "parser.hpp"
#include "scanner.hpp"
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#define LEXCIAL_ERROR 65
#define PARSING_ERROR 65
#define RUNTIME_ERROR 70


std::string read_file_contents(const std::string& filename);

int main(int argc, char *argv[]) {
    // Disable output buffering
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    // You can use print statements as follows for debugging, they'll be visible when running tests.
    std::cerr << "Logs from your program will appear here!" << std::endl;

    if (argc < 3) {
        std::cerr << "Usage: ./your_program tokenize <filename>" << std::endl;
        return 1;
    }

    const std::string command = argv[1];

    if (command == "tokenize") {
        std::string file_contents = read_file_contents(argv[2]);
        
        // TODO: Uncomment the code below to pass the first stage
        
        Scanner scanner;
        bool scan_error = scan(scanner, file_contents);
        dump_scanner(scanner);


        if(scan_error) {
            return LEXCIAL_ERROR;
        }
    } 
    else if(command == "parse") {
        std::string file_contents = read_file_contents(argv[2]);
        
        // TODO: Uncomment the code below to pass the first stage
        
        Scanner scanner;
        bool scan_error = scan(scanner, file_contents);

        if(scan_error) {
            return LEXCIAL_ERROR;
        }

        Parser parser;
        bool parse_error = parse(parser, scanner.tokens);
        if(parse_error) {
            return PARSING_ERROR;
        }
        else {
            dump_parser(parser);
        }
    }

    else if(command == "evaluate") {
        std::string file_contents = read_file_contents(argv[2]);
        
        // TODO: Uncomment the code below to pass the first stage
        
        Scanner scanner;
        bool scan_error = scan(scanner, file_contents);

        if(scan_error) {
            return LEXCIAL_ERROR;
        }

        Parser parser;
        bool parse_error = parse(parser, scanner.tokens);
        if(parse_error) {
            return PARSING_ERROR;
        }

        auto result = parser.expr[0].evaluate();

        if(result.is_error) {
            return RUNTIME_ERROR;
        }

        std::cout << result << std::endl;
    }
    else {
        std::cerr << "Unknown command: " << command << std::endl;
        return 1;
    }

    return 0;
}

std::string read_file_contents(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error reading file: " << filename << std::endl;
        std::exit(1);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    return buffer.str();
}
