#include "json_tests.h"
#include "json_parser.h"
#include "json_serializer.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--file" && argc > 2) {
        std::ifstream f(argv[2]);
        if (!f) {
            std::cout << "Cannot open file: " << argv[2] << "\n";
            return 1;
        }
        std::ostringstream oss;
        oss << f.rdbuf();
        try {
            JsonValue root = parse_json(oss.str());
            std::cout << to_json_pretty(root, 2) << "\n";
        } catch (const std::exception& e) {
            std::cout << "Parse error: " << e.what() << "\n";
            return 1;
        }
        return 0;
    }

    run_all_tests();
    return 0;
}
